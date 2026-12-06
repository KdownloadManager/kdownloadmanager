// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

export interface BrowserDownloadItem {
    id: number;
    url: string;
    finalUrl?: string;
    referrer?: string;
    filename?: string;
    mime?: string;
    fileSize?: number;
    totalBytes?: number;
}

export interface BrowserCookie {
    name: string;
    value: string;
}

export interface ContextMenuClickInfo {
    menuItemId: string | number;
    linkUrl?: string;
    pageUrl?: string;
}

interface RawBrowserNamespace {
    runtime?: {
        lastError?: { message?: string };
        sendNativeMessage?: (
            application: string,
            message: unknown,
            callback?: (response: unknown) => void
        ) => Promise<unknown> | void;
        sendMessage?: (message: unknown, callback?: (response: unknown) => void) => Promise<unknown> | void;
        onMessage?: {
            addListener: (cb: (message: unknown, sender: unknown, sendResponse: (resp?: unknown) => void) => boolean | void) => void;
        };
        onInstalled?: {
            addListener: (cb: () => void) => void;
        };
        onStartup?: {
            addListener: (cb: () => void) => void;
        };
        openOptionsPage?: (callback?: () => void) => Promise<void> | void;
    };
    storage?: {
        local: {
            get: (keys: string | string[] | Record<string, unknown>, cb?: (items: Record<string, unknown>) => void) => Promise<Record<string, unknown>> | void;
            set: (items: Record<string, unknown>, cb?: () => void) => Promise<void> | void;
        };
        onChanged?: {
            addListener: (cb: (changes: Record<string, { newValue?: unknown }>, areaName: string) => void) => void;
        };
    };
    downloads?: {
        onCreated: {
            addListener: (cb: (item: BrowserDownloadItem) => void) => void;
        };
        cancel: (downloadId: number, cb?: () => void) => Promise<void> | void;
        erase: (query: { id: number }, cb?: (erasedIds: number[]) => void) => Promise<number[]> | void;
    };
    cookies?: {
        getAll: (details: { url: string }, cb?: (cookies: BrowserCookie[]) => void) => Promise<BrowserCookie[]> | void;
    };
    contextMenus?: {
        create: (createProperties: Record<string, unknown>, cb?: () => void) => void;
        removeAll: (cb?: () => void) => Promise<void> | void;
        onClicked: {
            addListener: (cb: (info: ContextMenuClickInfo) => void) => void;
        };
    };
    notifications?: {
        create: (id: string, options: Record<string, unknown>, cb?: (notificationId: string) => void) => Promise<string> | void;
    };
    permissions?: {
        contains: (permissions: { origins?: string[]; permissions?: string[] }, cb?: (result: boolean) => void) => Promise<boolean> | void;
        request: (permissions: { origins?: string[]; permissions?: string[] }, cb?: (granted: boolean) => void) => Promise<boolean> | void;
        getAll?: (cb?: (permissions: { origins?: string[]; permissions?: string[]; data_collection?: string[] }) => void) => Promise<{ origins?: string[]; permissions?: string[]; data_collection?: string[] }> | void;
    };
}

const g = globalThis as unknown as {
    browser?: RawBrowserNamespace;
    chrome?: RawBrowserNamespace;
};

const isFirefox = typeof g.browser !== "undefined";
export const ext: RawBrowserNamespace = g.browser ?? g.chrome ?? {};

function callApi<T>(
    promiseInvoke: () => Promise<T> | void,
    callbackInvoke: (cb: (result: T) => void) => void
): Promise<T> {
    if (isFirefox) {
        return Promise.resolve(promiseInvoke() as Promise<T>);
    }
    return new Promise<T>((resolve, reject) => {
        try {
            callbackInvoke((result: T) => {
                const err = g.chrome?.runtime?.lastError;
                if (err) {
                    reject(new Error(err.message ?? "Chrome API error"));
                } else {
                    resolve(result);
                }
            });
        } catch (err) {
            reject(err instanceof Error ? err : new Error(String(err)));
        }
    });
}

export function sendNativeMessage<T>(hostName: string, message: unknown): Promise<T> {
    return callApi<T>(
        () => ext.runtime!.sendNativeMessage!(hostName, message) as Promise<T>,
        (cb) => ext.runtime!.sendNativeMessage!(hostName, message, cb as (r: unknown) => void)
    );
}

export function sendRuntimeMessage<T>(message: unknown): Promise<T> {
    return callApi<T>(
        () => ext.runtime!.sendMessage!(message) as Promise<T>,
        (cb) => ext.runtime!.sendMessage!(message, cb as (r: unknown) => void)
    );
}

export function storageGet(keys: Record<string, unknown>): Promise<Record<string, unknown>> {
    return callApi<Record<string, unknown>>(
        () => ext.storage!.local.get(keys) as Promise<Record<string, unknown>>,
        (cb) => ext.storage!.local.get(keys, cb)
    );
}

export function storageSet(items: Record<string, unknown>): Promise<void> {
    return callApi<void>(
        () => ext.storage!.local.set(items) as Promise<void>,
        (cb) => ext.storage!.local.set(items, cb)
    );
}

export function getAllCookies(url: string): Promise<BrowserCookie[]> {
    return callApi<BrowserCookie[]>(
        () => ext.cookies!.getAll({ url }) as Promise<BrowserCookie[]>,
        (cb) => ext.cookies!.getAll({ url }, cb)
    );
}

export function cancelDownload(id: number): Promise<void> {
    return callApi<void>(
        () => ext.downloads!.cancel(id) as Promise<void>,
        (cb) => ext.downloads!.cancel(id, cb)
    );
}

export function eraseDownload(id: number): Promise<number[]> {
    return callApi<number[]>(
        () => ext.downloads!.erase({ id }) as Promise<number[]>,
        (cb) => ext.downloads!.erase({ id }, cb)
    );
}

export function removeAllContextMenus(): Promise<void> {
    return callApi<void>(
        () => ext.contextMenus!.removeAll() as Promise<void>,
        (cb) => ext.contextMenus!.removeAll(cb)
    );
}

export function createNotification(id: string, title: string, message: string): Promise<string> {
    const options = {
        type: "basic",
        iconUrl: "icons/icon-128.png",
        title,
        message
    };
    return callApi<string>(
        () => ext.notifications!.create(id, options) as Promise<string>,
        (cb) => ext.notifications!.create(id, options, cb)
    );
}

export function hasAllUrlsPermission(): Promise<boolean> {
    if (!ext.permissions) {
        return Promise.resolve(true);
    }
    return callApi<boolean>(
        () => ext.permissions!.contains({ origins: ["<all_urls>"] }) as Promise<boolean>,
        (cb) => ext.permissions!.contains({ origins: ["<all_urls>"] }, cb)
    );
}

export function requestAllUrlsPermission(): Promise<boolean> {
    if (!ext.permissions) {
        return Promise.resolve(true);
    }
    return callApi<boolean>(
        () => ext.permissions!.request({ origins: ["<all_urls>"] }) as Promise<boolean>,
        (cb) => ext.permissions!.request({ origins: ["<all_urls>"] }, cb)
    );
}

export async function isTechnicalDataCollectionAllowed(): Promise<boolean> {
    if (!ext.permissions?.getAll) {
        return true;
    }
    try {
        const perms = await callApi<{ origins?: string[]; permissions?: string[]; data_collection?: string[] }>(
            () => ext.permissions!.getAll!() as Promise<{ origins?: string[]; permissions?: string[]; data_collection?: string[] }>,
            (cb) => ext.permissions!.getAll!(cb)
        );
        if (!Array.isArray(perms?.data_collection)) {
            return true;
        }
        return perms.data_collection.includes("technicalAndInteraction");
    } catch {
        return false;
    }
}

export function openOptionsPage(): Promise<void> {
    if (!ext.runtime?.openOptionsPage) {
        return Promise.resolve();
    }
    return callApi<void>(
        () => ext.runtime!.openOptionsPage!() as Promise<void>,
        (cb) => ext.runtime!.openOptionsPage!(cb)
    );
}
