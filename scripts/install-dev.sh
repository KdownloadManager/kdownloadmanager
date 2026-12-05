#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
BUILD_BIN_DIR="${REPO_ROOT}/app/build/bin"
APP_BIN="${BUILD_BIN_DIR}/kdownloadmanager"
WRAPPER_BIN="${BUILD_BIN_DIR}/kdownloadmanager-native-host"

if [[ ! -x "${APP_BIN}" ]]; then
    echo "Error: no se encontró el ejecutable compilado en ${APP_BIN}" >&2
    echo "Compila primero con: cmake -B app/build -S app -G Ninja && cmake --build app/build" >&2
    exit 1
fi

CHROMIUM_ID="${1:-${CHROMIUM_EXTENSION_ID:-aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa}}"

cat > "${WRAPPER_BIN}" <<EOF
#!/bin/sh
exec "${APP_BIN}" --native-host "\$@"
EOF
chmod 0755 "${WRAPPER_BIN}"

DBUS_SERVICE_DIR="${XDG_DATA_HOME:-${HOME}/.local/share}/dbus-1/services"
mkdir -p "${DBUS_SERVICE_DIR}"
cat > "${DBUS_SERVICE_DIR}/io.github.kdownloadmanager.KDownloadManager.service" <<EOF
[D-BUS Service]
Name=io.github.kdownloadmanager.KDownloadManager
Exec=${APP_BIN} --background
EOF

NOTIFY_DIR="${XDG_DATA_HOME:-${HOME}/.local/share}/knotifications6"
mkdir -p "${NOTIFY_DIR}"
install -m 0644 "${REPO_ROOT}/app/data/kdownloadmanager.notifyrc" "${NOTIFY_DIR}/kdownloadmanager.notifyrc"

HOST_NAME="io.github.kdownloadmanager.host"
FIREFOX_DIR="${HOME}/.mozilla/native-messaging-hosts"
mkdir -p "${FIREFOX_DIR}"
cat > "${FIREFOX_DIR}/${HOST_NAME}.json" <<EOF
{
  "name": "${HOST_NAME}",
  "description": "KDownloadManager Native Messaging Host",
  "path": "${WRAPPER_BIN}",
  "type": "stdio",
  "allowed_extensions": [
    "kdownloadmanager@kdownloadmanager.github.io"
  ]
}
EOF

CHROMIUM_DIRS=(
    "${HOME}/.config/google-chrome/NativeMessagingHosts"
    "${HOME}/.config/chromium/NativeMessagingHosts"
    "${HOME}/.config/BraveSoftware/Brave-Browser/NativeMessagingHosts"
)

for dir in "${CHROMIUM_DIRS[@]}"; do
    mkdir -p "${dir}"
    cat > "${dir}/${HOST_NAME}.json" <<EOF
{
  "name": "${HOST_NAME}",
  "description": "KDownloadManager Native Messaging Host",
  "path": "${WRAPPER_BIN}",
  "type": "stdio",
  "allowed_origins": [
    "chrome-extension://${CHROMIUM_ID}/"
  ]
}
EOF
done

echo "Instalación de desarrollo completada:"
echo "  Wrapper: ${WRAPPER_BIN}"
echo "  D-Bus .service: ${DBUS_SERVICE_DIR}/io.github.kdownloadmanager.KDownloadManager.service"
echo "  Firefox host: ${FIREFOX_DIR}/${HOST_NAME}.json"
echo "  Chromium/Chrome/Brave hosts (ID=${CHROMIUM_ID}):"
for dir in "${CHROMIUM_DIRS[@]}"; do
    echo "    ${dir}/${HOST_NAME}.json"
done
