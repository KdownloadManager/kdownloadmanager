// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

export interface ExtensionSettings {
    enabled: boolean;
    excludedDomains: string[];
    excludedExtensions: string[];
    minSizeMB: number;
}

export const DEFAULT_SETTINGS: ExtensionSettings = {
    enabled: true,
    excludedDomains: [],
    excludedExtensions: [],
    minSizeMB: 0
};

export interface NativePingRequest {
    type: "ping";
}

export interface PendingRefreshInfo {
    downloadId: number;
    filename: string;
}

export interface NativeAddRequest {
    type: "add";
    reqId: string;
    url: string;
    finalUrl: string;
    referrer: string;
    userAgent: string;
    cookies: string;
    filename: string;
    mime: string;
    fileSize: number;
    refreshFor?: number;
}

export type NativeRequest = NativePingRequest | NativeAddRequest;

export interface NativePongResponse {
    type: "pong";
    version: string;
    appRunning: boolean;
    pendingRefresh?: PendingRefreshInfo | null;
}

export interface NativeAddedResponse {
    type: "added";
    reqId: string;
    downloadId: string;
}

export interface NativeErrorResponse {
    type: "error";
    reqId: string;
    code: string;
    message: string;
}

export type NativeResponse = NativePongResponse | NativeAddedResponse | NativeErrorResponse;

export interface HostStatus {
    reachable: boolean;
    appRunning: boolean;
    version: string;
    pendingRefresh?: PendingRefreshInfo | null;
    error?: string;
}
