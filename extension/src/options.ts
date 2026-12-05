// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import { hasAllUrlsPermission, requestAllUrlsPermission } from "./browser-api";
import { loadSettings, saveSettings } from "./settings";

const formEl = document.getElementById("options-form") as HTMLFormElement;
const enabledInput = document.getElementById("enabled-input") as HTMLInputElement;
const domainsInput = document.getElementById("domains-input") as HTMLTextAreaElement;
const extensionsInput = document.getElementById("extensions-input") as HTMLTextAreaElement;
const minSizeInput = document.getElementById("minsize-input") as HTMLInputElement;
const feedbackEl = document.getElementById("save-feedback") as HTMLElement;
const permissionBannerEl = document.getElementById("permission-banner") as HTMLElement;
const grantPermissionBtn = document.getElementById("grant-permission-btn") as HTMLButtonElement;

function parseLinesOrCommas(raw: string): string[] {
    return raw
        .split(/[\r\n,]+/)
        .map((entry) => entry.trim().toLowerCase())
        .filter((entry) => entry.length > 0);
}

async function init(): Promise<void> {
    grantPermissionBtn.addEventListener("click", () => {
        void requestAllUrlsPermission().then((granted) => {
            if (granted) {
                permissionBannerEl.classList.add("hidden");
            }
        });
    });

    formEl.addEventListener("submit", (event) => {
        event.preventDefault();
        const minSize = Number(minSizeInput.value);
        void saveSettings({
            enabled: enabledInput.checked,
            excludedDomains: parseLinesOrCommas(domainsInput.value),
            excludedExtensions: parseLinesOrCommas(extensionsInput.value),
            minSizeMB: Number.isFinite(minSize) && minSize >= 0 ? minSize : 0
        }).then((saved) => {
            domainsInput.value = saved.excludedDomains.join("\n");
            extensionsInput.value = saved.excludedExtensions.join("\n");
            minSizeInput.value = String(saved.minSizeMB);
            feedbackEl.textContent = "Opciones guardadas.";
            feedbackEl.classList.remove("hidden");
            setTimeout(() => feedbackEl.classList.add("hidden"), 2500);
        });
    });

    try {
        const settings = await loadSettings();
        enabledInput.checked = settings.enabled;
        domainsInput.value = settings.excludedDomains.join("\n");
        extensionsInput.value = settings.excludedExtensions.join("\n");
        minSizeInput.value = String(settings.minSizeMB);
    } catch {
        enabledInput.checked = true;
    }

    const hasPerm = await hasAllUrlsPermission().catch(() => true);
    permissionBannerEl.classList.toggle("hidden", hasPerm);
}

void init();
