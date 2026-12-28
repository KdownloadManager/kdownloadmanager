// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import {
    hasAllUrlsPermission,
    openOptionsPage,
    requestAllUrlsPermission,
    sendRuntimeMessage
} from "./browser-api";
import { diagnose } from "./diagnose";
import { loadSettings, saveSettings } from "./settings";
import { HostStatus } from "./types";

interface StatusReply {
    hostStatus: HostStatus;
    hasHostPermission: boolean;
}

const toggleEl = document.getElementById("capture-toggle") as HTMLInputElement;
const statusDotEl = document.getElementById("status-dot") as HTMLElement;
const statusTitleEl = document.getElementById("status-title") as HTMLElement;
const statusDetailEl = document.getElementById("status-detail") as HTMLElement;
const permissionBannerEl = document.getElementById("permission-banner") as HTMLElement;
const refreshBannerEl = document.getElementById("refresh-banner") as HTMLElement;
const refreshBannerTextEl = document.getElementById("refresh-banner-text") as HTMLElement;
const grantPermissionBtn = document.getElementById("grant-permission-btn") as HTMLButtonElement;
const refreshBtn = document.getElementById("refresh-btn") as HTMLButtonElement;
const optionsBtn = document.getElementById("options-btn") as HTMLButtonElement;

const helpBannerEl = document.getElementById("help-banner") as HTMLElement;
const helpTextEl = document.getElementById("help-text") as HTMLElement;
const helpDetailEl = document.getElementById("help-detail") as HTMLElement;
const copyDetailBtn = document.getElementById("copy-detail-btn") as HTMLButtonElement;

function renderStatus(hostStatus: HostStatus, hasPermission: boolean): void {
    statusDotEl.className = "dot";

    if (!hostStatus.reachable) {
        statusDotEl.classList.add("err");
        const help = diagnose(hostStatus.error ?? "");
        statusTitleEl.textContent = help.title;
        statusDetailEl.textContent = "Mientras tanto, el navegador descarga normalmente";
        helpTextEl.textContent = help.fix;
        const id = (globalThis as { chrome?: { runtime?: { id?: string } } }).chrome?.runtime?.id ?? "";
        helpDetailEl.textContent = `${hostStatus.error ?? "Sin detalle"} · ID: ${id}`;
    } else if (hostStatus.appRunning) {
        statusDotEl.classList.add("ok");
        statusTitleEl.textContent = "Conectado";
        statusDetailEl.textContent = hostStatus.version
            ? `KDownloadManager ${hostStatus.version} en ejecución`
            : "Aplicación en ejecución";
    } else {
        statusDotEl.classList.add("warn");
        statusTitleEl.textContent = "Listo (app en reposo)";
        statusDetailEl.textContent = "Se iniciará automáticamente en segundo plano";
    }

    helpBannerEl.classList.toggle("hidden", hostStatus.reachable);

    if (hostStatus.pendingRefresh && hostStatus.pendingRefresh.filename) {
        refreshBannerTextEl.textContent = `La app espera un enlace nuevo para: ${hostStatus.pendingRefresh.filename}`;
        refreshBannerEl.classList.remove("hidden");
    } else {
        refreshBannerEl.classList.add("hidden");
    }

    permissionBannerEl.classList.toggle("hidden", hasPermission);
}

async function refreshStatus(): Promise<void> {
    statusDotEl.className = "dot";
    statusTitleEl.textContent = "Comprobando conexión…";
    statusDetailEl.textContent = "";

    try {
        const reply = await sendRuntimeMessage<StatusReply>({ type: "getStatus" });
        if (!reply || !reply.hostStatus) {
            throw new Error("Sin respuesta del proceso en segundo plano");
        }
        renderStatus(reply.hostStatus, Boolean(reply.hasHostPermission));
    } catch (err) {
        const hasPerm = await hasAllUrlsPermission().catch(() => false);
        renderStatus(
            {
                reachable: false,
                appRunning: false,
                version: "",
                error: err instanceof Error ? err.message : String(err)
            },
            hasPerm
        );
    }
}

async function init(): Promise<void> {
    toggleEl.addEventListener("change", () => {
        void saveSettings({ enabled: toggleEl.checked });
    });

    grantPermissionBtn.addEventListener("click", () => {
        void requestAllUrlsPermission().then((granted) => {
            if (granted) {
                permissionBannerEl.classList.add("hidden");
            }
        });
    });

    copyDetailBtn.addEventListener("click", () => {
        void navigator.clipboard.writeText(helpDetailEl.textContent ?? "").then(() => {
            copyDetailBtn.textContent = "Copiado";
        });
    });

    refreshBtn.addEventListener("click", () => {
        void refreshStatus();
    });

    optionsBtn.addEventListener("click", () => {
        void openOptionsPage().then(() => window.close());
    });

    try {
        const settings = await loadSettings();
        toggleEl.checked = settings.enabled;
    } catch {
        toggleEl.checked = true;
    }

    await refreshStatus();
}

void init();
