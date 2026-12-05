// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import { storageGet, storageSet } from "./browser-api";
import { DEFAULT_SETTINGS, ExtensionSettings } from "./types";

function normalizeList(items: unknown): string[] {
    if (!Array.isArray(items)) {
        return [];
    }
    return items
        .map((entry) => String(entry).trim().toLowerCase())
        .filter((entry) => entry.length > 0);
}

export function sanitizeSettings(raw: Partial<ExtensionSettings>): ExtensionSettings {
    const minSize = Number(raw.minSizeMB ?? DEFAULT_SETTINGS.minSizeMB);
    return {
        enabled: raw.enabled !== undefined ? Boolean(raw.enabled) : DEFAULT_SETTINGS.enabled,
        excludedDomains: normalizeList(raw.excludedDomains),
        excludedExtensions: normalizeList(raw.excludedExtensions).map((ext) => ext.replace(/^\.+/, "")),
        minSizeMB: Number.isFinite(minSize) && minSize >= 0 ? minSize : 0
    };
}

export async function loadSettings(): Promise<ExtensionSettings> {
    const stored = await storageGet({
        enabled: DEFAULT_SETTINGS.enabled,
        excludedDomains: DEFAULT_SETTINGS.excludedDomains,
        excludedExtensions: DEFAULT_SETTINGS.excludedExtensions,
        minSizeMB: DEFAULT_SETTINGS.minSizeMB
    });
    return sanitizeSettings(stored as Partial<ExtensionSettings>);
}

export async function saveSettings(partial: Partial<ExtensionSettings>): Promise<ExtensionSettings> {
    const current = await loadSettings();
    const merged = sanitizeSettings({ ...current, ...partial });
    await storageSet({ ...merged });
    return merged;
}

export function extractDomain(urlStr: string): string {
    try {
        return new URL(urlStr).hostname.toLowerCase();
    } catch {
        return "";
    }
}

export function extractExtension(urlStr: string, filename?: string): string {
    const cleanFilename = (filename ?? "").trim();
    if (cleanFilename) {
        const dotIdx = cleanFilename.lastIndexOf(".");
        if (dotIdx > 0 && dotIdx < cleanFilename.length - 1) {
            return cleanFilename.slice(dotIdx + 1).toLowerCase();
        }
    }
    try {
        const pathname = new URL(urlStr).pathname;
        const lastSegment = pathname.split("/").pop() ?? "";
        const dotIdx = lastSegment.lastIndexOf(".");
        if (dotIdx > 0 && dotIdx < lastSegment.length - 1) {
            return lastSegment.slice(dotIdx + 1).toLowerCase();
        }
    } catch {
        return "";
    }
    return "";
}

export function isDomainExcluded(hostname: string, excludedDomains: string[]): boolean {
    if (!hostname) {
        return false;
    }
    return excludedDomains.some((domain) => hostname === domain || hostname.endsWith(`.${domain}`));
}

export function isExtensionExcluded(ext: string, excludedExtensions: string[]): boolean {
    if (!ext) {
        return false;
    }
    return excludedExtensions.includes(ext.toLowerCase());
}
