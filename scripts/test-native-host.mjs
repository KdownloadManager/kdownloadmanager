#!/usr/bin/env node
// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import { spawn } from "node:child_process";
import { randomUUID } from "node:crypto";
import os from "node:os";
import path from "node:path";
import { fileURLToPath } from "node:url";

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const repoRoot = path.resolve(__dirname, "..");
const defaultWrapper = path.join(repoRoot, "app", "build", "bin", "kdownloadmanager-native-host");
const hostPath = process.argv[2] || defaultWrapper;
const testUrl = process.argv[3] || "";

function encodeMessage(obj) {
    const json = Buffer.from(JSON.stringify(obj), "utf8");
    const header = Buffer.alloc(4);
    if (os.endianness() === "BE") {
        header.writeUInt32BE(json.length, 0);
    } else {
        header.writeUInt32LE(json.length, 0);
    }
    return Buffer.concat([header, json]);
}

function createFrameReader(onMessage) {
    let buffer = Buffer.alloc(0);
    return (chunk) => {
        buffer = Buffer.concat([buffer, chunk]);
        while (buffer.length >= 4) {
            const len = os.endianness() === "BE" ? buffer.readUInt32BE(0) : buffer.readUInt32LE(0);
            if (buffer.length < 4 + len) {
                return;
            }
            const payload = buffer.subarray(4, 4 + len).toString("utf8");
            buffer = buffer.subarray(4 + len);
            onMessage(JSON.parse(payload));
        }
    };
}

function runSession(messages) {
    return new Promise((resolve, reject) => {
        const child = spawn(hostPath, [], { stdio: ["pipe", "pipe", "pipe"] });
        const responses = [];
        let stderr = "";

        child.stdout.on("data", createFrameReader((msg) => {
            responses.push(msg);
        }));
        child.stderr.on("data", (chunk) => {
            stderr += chunk.toString("utf8");
        });
        child.on("error", reject);
        child.on("close", (code) => {
            resolve({ code, responses, stderr });
        });

        for (const msg of messages) {
            child.stdin.write(encodeMessage(msg));
        }
        child.stdin.end();
    });
}

const reqUnsupported = randomUUID();
const reqInvalid = randomUUID();
const reqValid = randomUUID();

const requests = [
    { type: "ping" },
    {
        type: "add",
        reqId: reqUnsupported,
        url: "blob:https://example.org/1234",
        finalUrl: "",
        referrer: "",
        userAgent: "TestAgent/1.0",
        cookies: "",
        filename: "test.bin",
        mime: "application/octet-stream",
        fileSize: -1
    },
    {
        type: "add",
        reqId: reqInvalid,
        url: "not-a-valid-url",
        finalUrl: "",
        referrer: "",
        userAgent: "TestAgent/1.0",
        cookies: "",
        filename: "",
        mime: "",
        fileSize: -1
    }
];

if (testUrl) {
    requests.push({
        type: "add",
        reqId: reqValid,
        url: testUrl,
        finalUrl: testUrl,
        referrer: "https://example.org/",
        userAgent: "TestAgent/1.0",
        cookies: "",
        filename: "",
        mime: "application/octet-stream",
        fileSize: -1
    });
}

const result = await runSession(requests);
console.log("Host exit code:", result.code);
if (result.stderr.trim()) {
    console.log("Host stderr:", result.stderr.trim());
}
console.log("Responses:", JSON.stringify(result.responses, null, 2));

if (result.code !== 0) {
    process.exit(1);
}
if (result.responses.length !== requests.length) {
    console.error(`Expected ${requests.length} responses, got ${result.responses.length}`);
    process.exit(1);
}

const pong = result.responses.find((r) => r.type === "pong");
if (!pong) {
    console.error("Missing pong response");
    process.exit(1);
}

const unsupportedResp = result.responses.find((r) => r.reqId === reqUnsupported);
if (!unsupportedResp || unsupportedResp.type !== "error" || unsupportedResp.code !== "UNSUPPORTED_SCHEME") {
    console.error("Expected UNSUPPORTED_SCHEME error for blob: URL");
    process.exit(1);
}

const invalidResp = result.responses.find((r) => r.reqId === reqInvalid);
if (!invalidResp || invalidResp.type !== "error" || invalidResp.code !== "INVALID_URL") {
    console.error("Expected INVALID_URL error for malformed URL");
    process.exit(1);
}

if (testUrl) {
    const validResp = result.responses.find((r) => r.reqId === reqValid);
    if (!validResp || validResp.type !== "added") {
        console.error("Expected added response for valid URL");
        process.exit(1);
    }
}
