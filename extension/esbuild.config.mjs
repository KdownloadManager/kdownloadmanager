// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import esbuild from "esbuild";
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const targetArg = process.argv.find((arg) => arg.startsWith("--target="));
const requestedTarget = targetArg ? targetArg.slice("--target=".length) : "all";
const targets = requestedTarget === "all" ? ["firefox", "chromium"] : [requestedTarget];

const staticAssets = [
    ["src/popup.html", "popup.html"],
    ["src/options.html", "options.html"],
    ["src/styles.css", "styles.css"]
];

function copyDirRecursive(src, dst) {
    fs.mkdirSync(dst, { recursive: true });
    for (const entry of fs.readdirSync(src, { withFileTypes: true })) {
        const srcPath = path.join(src, entry.name);
        const dstPath = path.join(dst, entry.name);
        if (entry.isDirectory()) {
            copyDirRecursive(srcPath, dstPath);
        } else {
            fs.copyFileSync(srcPath, dstPath);
        }
    }
}

for (const target of targets) {
    if (target !== "firefox" && target !== "chromium") {
        throw new Error(`Unknown build target: ${target}`);
    }

    const outDir = path.join(__dirname, "dist", target);
    fs.rmSync(outDir, { recursive: true, force: true });
    fs.mkdirSync(outDir, { recursive: true });

    await esbuild.build({
        absWorkingDir: __dirname,
        entryPoints: {
            background: path.join(__dirname, "src", "background.ts"),
            popup: path.join(__dirname, "src", "popup.ts"),
            options: path.join(__dirname, "src", "options.ts")
        },
        outdir: outDir,
        bundle: true,
        format: "iife",
        platform: "browser",
        target: target === "firefox" ? ["firefox140"] : ["chrome116"],
        sourcemap: false,
        logLevel: "info"
    });

    const manifestSrc = path.join(__dirname, `manifest.${target}.json`);
    fs.copyFileSync(manifestSrc, path.join(outDir, "manifest.json"));

    for (const [srcRel, dstRel] of staticAssets) {
        fs.copyFileSync(path.join(__dirname, srcRel), path.join(outDir, dstRel));
    }

    copyDirRecursive(path.join(__dirname, "icons"), path.join(outDir, "icons"));
}
