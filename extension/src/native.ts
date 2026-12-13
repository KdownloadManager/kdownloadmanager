// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import { sendNativeMessage } from "./browser-api";
import { HostStatus, NativeAddRequest, NativeResponse } from "./types";

export const NATIVE_HOST_NAME = "io.github.kdownloadmanager.host";
export const PING_TIMEOUT_MS = 1500;
export const ADD_TIMEOUT_MS = 5000;

function withTimeout<T>(promise: Promise<T>, timeoutMs: number, timeoutMessage: string): Promise<T> {
    return new Promise<T>((resolve, reject) => {
        const timer = setTimeout(() => {
            reject(new Error(timeoutMessage));
        }, timeoutMs);

        promise.then(
            (val) => {
                clearTimeout(timer);
                resolve(val);
            },
            (err) => {
                clearTimeout(timer);
                reject(err);
            }
        );
    });
}

export async function pingHost(timeoutMs = PING_TIMEOUT_MS): Promise<HostStatus> {
    try {
        const response = await withTimeout(
            sendNativeMessage<NativeResponse>(NATIVE_HOST_NAME, { type: "ping" }),
            timeoutMs,
            "Tiempo de espera agotado al conectar con KDownloadManager"
        );
        if (response && response.type === "pong") {
            return {
                reachable: true,
                appRunning: Boolean(response.appRunning),
                version: response.version ?? "",
                pendingRefresh: response.pendingRefresh ?? null
            };
        }
        return {
            reachable: false,
            appRunning: false,
            version: "",
            error: "Respuesta inesperada del host nativo"
        };
    } catch (err) {
        return {
            reachable: false,
            appRunning: false,
            version: "",
            error: err instanceof Error ? err.message : String(err)
        };
    }
}

export async function sendAddDownload(payload: Omit<NativeAddRequest, "type" | "reqId">): Promise<string> {
    const reqId = crypto.randomUUID();
    const request: NativeAddRequest = {
        type: "add",
        reqId,
        ...payload
    };

    const response = await withTimeout(
        sendNativeMessage<NativeResponse>(NATIVE_HOST_NAME, request),
        ADD_TIMEOUT_MS,
        "Tiempo de espera agotado al añadir la descarga en KDownloadManager"
    );

    if (response && response.type === "added") {
        return response.downloadId;
    }

    if (response && response.type === "error") {
        throw new Error(`${response.code}: ${response.message}`);
    }

    throw new Error("Respuesta inesperada al añadir la descarga");
}
