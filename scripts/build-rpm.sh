#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
SPEC_FILE="${REPO_ROOT}/packaging/rpm/kdownloadmanager.spec"
RPM_TOPDIR="${REPO_ROOT}/packaging/rpm/rpmbuild"

if ! command -v rpmbuild >/dev/null 2>&1; then
    echo "Error: rpmbuild no está instalado." >&2
    echo "Instala las herramientas RPM con:" >&2
    echo "  sudo dnf install rpm-build cmake-rpm-macros rpmdevtools rpmlint" >&2
    exit 1
fi

VERSION="$(awk '/^Version:/ {print $2; exit}' "${SPEC_FILE}")"
TARBALL_NAME="kdownloadmanager-${VERSION}"
TARBALL_PATH="${RPM_TOPDIR}/SOURCES/${TARBALL_NAME}.tar.gz"

mkdir -p "${RPM_TOPDIR}"/{BUILD,BUILDROOT,RPMS,SOURCES,SPECS,SRPMS,TMP}

tar -C "${REPO_ROOT}" \
    --exclude=".git" \
    --exclude="app/build" \
    --exclude="extension/node_modules" \
    --exclude="extension/dist" \
    --exclude="packaging/rpm/rpmbuild" \
    --exclude="kdownloadmanager-assets.zip" \
    --transform="s,^\.,${TARBALL_NAME}," \
    -czf "${TARBALL_PATH}" .

cp -f "${SPEC_FILE}" "${RPM_TOPDIR}/SPECS/kdownloadmanager.spec"

rpmbuild --define "_topdir ${RPM_TOPDIR}" --define "_tmppath ${RPM_TOPDIR}/TMP" -ba "${RPM_TOPDIR}/SPECS/kdownloadmanager.spec"

echo ""
echo "Paquetes RPM generados:"
find "${RPM_TOPDIR}/RPMS" "${RPM_TOPDIR}/SRPMS" -type f -name '*.rpm' | sort
