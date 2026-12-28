// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import {
    BrowserDownloadItem,
    cancelDownload,
    createNotification,
    eraseDownload,
    ext,
    getAllCookies,
    hasAllUrlsPermission,
    isTechnicalDataCollectionAllowed,
    removeAllContextMenus,
    storageGet,
    storageSet
} from "./browser-api";
import { pingHost, sendAddDownload } from "./native";
import { PendingRefreshInfo } from "./types";
import {
    extractDomain,
    extractExtension,
    isDomainExcluded,
    isExtensionExcluded,
    loadSettings
} from "./settings";

const REFRESH_MENU_ID = "kdm-refresh-link";
let refreshMenuVisible = false;

const CONTEXT_MENU_ID = "kdownloadmanager-download-link";
const UNAVAILABLE_NOTIFIED_KEY = "unavailableNotified";

function isHttpOrHttps(urlStr: string): boolean {
    try {
        const scheme = new URL(urlStr).protocol.toLowerCase();
        return scheme === "http:" || scheme === "https:";
    } catch {
        return false;
    }
}

function pathBasename(filePath: string | undefined): string {
    if (!filePath) {
        return "";
    }
    const parts = filePath.split(/[\\/]/);
    return parts.pop()?.trim() ?? "";
}

async function buildCookieHeader(url: string): Promise<string> {
    try {
        const cookies = await getAllCookies(url);
        if (!Array.isArray(cookies) || cookies.length === 0) {
            return "";
        }
        return cookies.map((c) => `${c.name}=${c.value}`).join("; ");
    } catch {
        return "";
    }
}

async function notifyHostUnavailableOnce(): Promise<void> {
    const state = await storageGet({ [UNAVAILABLE_NOTIFIED_KEY]: false });
    if (state[UNAVAILABLE_NOTIFIED_KEY]) {
        return;
    }
    await storageSet({ [UNAVAILABLE_NOTIFIED_KEY]: true });
    try {
        await createNotification(
            "kdm-host-unavailable",
            "KDownloadManager",
            "No se pudo conectar. Pulsa el icono de la extensión para ver cómo solucionarlo."
        );
    } catch {
        // Ignore notification errors if disabled by browser/OS
    }
}

async function clearUnavailableNotified(): Promise<void> {
    const state = await storageGet({ [UNAVAILABLE_NOTIFIED_KEY]: false });
    if (state[UNAVAILABLE_NOTIFIED_KEY]) {
        await storageSet({ [UNAVAILABLE_NOTIFIED_KEY]: false });
    }
}

async function handleDownloadCreated(item: BrowserDownloadItem): Promise<void> {
    const effectiveUrl = (item.finalUrl && item.finalUrl.trim()) ? item.finalUrl.trim() : item.url;
    if (!effectiveUrl || !isHttpOrHttps(effectiveUrl)) {
        return;
    }

    const settings = await loadSettings();
    if (!settings.enabled) {
        return;
    }

    const domain = extractDomain(effectiveUrl);
    if (isDomainExcluded(domain, settings.excludedDomains)) {
        return;
    }

    const cleanFilename = pathBasename(item.filename);
    const extension = extractExtension(effectiveUrl, cleanFilename);
    if (isExtensionExcluded(extension, settings.excludedExtensions)) {
        return;
    }

    const fileSize = typeof item.fileSize === "number" && item.fileSize >= 0
        ? item.fileSize
        : (typeof item.totalBytes === "number" && item.totalBytes >= 0 ? item.totalBytes : -1);

    if (settings.minSizeMB > 0 && fileSize >= 0) {
        const minBytes = settings.minSizeMB * 1024 * 1024;
        if (fileSize < minBytes) {
            return;
        }
    }

    const status = await pingHost();
    if (!status.reachable) {
        await notifyHostUnavailableOnce();
        return;
    }
    await clearUnavailableNotified();

    const [cookies, allowTechnicalData] = await Promise.all([
        buildCookieHeader(effectiveUrl),
        isTechnicalDataCollectionAllowed()
    ]);

    try {
        await sendAddDownload({
            url: item.url,
            finalUrl: item.finalUrl ?? "",
            referrer: item.referrer ?? "",
            userAgent: allowTechnicalData ? navigator.userAgent : "",
            cookies,
            filename: cleanFilename,
            mime: item.mime ?? "",
            fileSize
        });
    } catch {
        // Sacred rule: never cancel the browser download if adding failed or timed out.
        return;
    }

    try {
        await cancelDownload(item.id);
    } catch {
        return;
    }

    try {
        await eraseDownload(item.id);
    } catch {
        // Erasing from history is best-effort after canceling.
    }
}

async function handleContextMenuLink(linkUrl: string, pageUrl?: string, useRefresh = false): Promise<void> {
    if (!isHttpOrHttps(linkUrl)) {
        return;
    }

    const status = await pingHost();
    syncRefreshMenu(status.pendingRefresh ?? null);
    if (!status.reachable) {
        await createNotification(
            "kdm-context-unavailable",
            "KDownloadManager",
            "KDownloadManager no está disponible"
        );
        return;
    }
    await clearUnavailableNotified();

    const [cookies, allowTechnicalData] = await Promise.all([
        buildCookieHeader(linkUrl),
        isTechnicalDataCollectionAllowed()
    ]);
    const refreshFor = useRefresh && status.pendingRefresh ? status.pendingRefresh.downloadId : undefined;
    try {
        await sendAddDownload({
            url: linkUrl,
            finalUrl: "",
            referrer: pageUrl ?? "",
            userAgent: allowTechnicalData ? navigator.userAgent : "",
            cookies,
            filename: "",
            mime: "",
            fileSize: -1,
            ...(refreshFor !== undefined ? { refreshFor } : {})
        });
        if (refreshFor !== undefined) {
            syncRefreshMenu(null);
        }
    } catch (err) {
        const message = err instanceof Error ? err.message : String(err);
        await createNotification(
            "kdm-context-error",
            "KDownloadManager",
            `No se pudo añadir la descarga: ${message}`
        );
    }
}

function syncRefreshMenu(pending: PendingRefreshInfo | null): void {
    if (!ext.contextMenus) {
        return;
    }
    const shouldShow = Boolean(pending && pending.downloadId > 0);
    if (shouldShow === refreshMenuVisible) {
        return;
    }
    refreshMenuVisible = shouldShow;
    void removeAllContextMenus()
        .catch(() => {})
        .then(() => {
            ext.contextMenus?.create({
                id: CONTEXT_MENU_ID,
                title: "Descargar con KDownloadManager",
                contexts: ["link"]
            });
            if (shouldShow) {
                ext.contextMenus?.create({
                    id: REFRESH_MENU_ID,
                    title: "Usar este enlace para reanudar",
                    contexts: ["link"]
                });
            }
        });
}

async function setupContextMenu(): Promise<void> {
    if (!ext.contextMenus) {
        return;
    }
    try {
        await removeAllContextMenus();
    } catch {
        // Ignore if nothing to remove
    }
    ext.contextMenus.create({
        id: CONTEXT_MENU_ID,
        title: "Descargar con KDownloadManager",
        contexts: ["link"]
    });
}

ext.runtime?.onInstalled?.addListener(() => {
    void setupContextMenu();
});

ext.runtime?.onStartup?.addListener(() => {
    void setupContextMenu();
});

ext.downloads?.onCreated.addListener((item) => {
    void handleDownloadCreated(item);
});

ext.contextMenus?.onClicked.addListener((info) => {
    if (info.menuItemId === CONTEXT_MENU_ID && info.linkUrl) {
        void handleContextMenuLink(info.linkUrl, info.pageUrl, false);
    } else if (info.menuItemId === REFRESH_MENU_ID && info.linkUrl) {
        void handleContextMenuLink(info.linkUrl, info.pageUrl, true);
    }
});

ext.runtime?.onMessage?.addListener((rawMessage, _sender, sendResponse) => {
    const message = rawMessage as { type?: string } | null;
    if (message?.type === "getStatus") {
        void Promise.all([pingHost(), hasAllUrlsPermission()])
            .then(([hostStatus, hasHostPermission]) => {
                syncRefreshMenu(hostStatus.pendingRefresh ?? null);
                sendResponse({ hostStatus, hasHostPermission });
            })
            .catch((err) => {
                sendResponse({
                    hostStatus: {
                        reachable: false,
                        appRunning: false,
                        version: "",
                        error: err instanceof Error ? err.message : String(err)
                    },
                    hasHostPermission: false
                });
            });
        return true;
    }
    return false;
});
