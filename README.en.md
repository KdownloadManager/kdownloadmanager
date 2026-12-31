<div align="center">

<img src="app/data/icons/128-apps-io.github.kdownloadmanager.KDownloadManager.png" alt="KDownloadManager logo" width="112" />

# KDownloadManager

**Native download manager for KDE Plasma powered by `aria2c`**

<p>
  <a href="README.md"><img src="https://img.shields.io/badge/Idioma-Espa%C3%B1ol-555555?style=flat-square" alt="Español" /></a>
  <a href="README.en.md"><img src="https://img.shields.io/badge/Language-English-1d99f3?style=flat-square" alt="English" /></a>
</p>

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/KDE%20Plasma-6%20%7C%20Qt%206.10%2B-1d99f3.svg)](https://kde.org/)
[![Engine](https://img.shields.io/badge/Engine-aria2c-2ea44f.svg)](https://aria2.github.io/)
[![Extension](https://img.shields.io/badge/WebExtension-Manifest%20V3-ff7139.svg)](extension/)

</div>

---

## Description

**KDownloadManager** is a native download manager built specifically for **KDE Plasma** (C++20, Qt 6, KDE Frameworks 6, and Kirigami), paired with a **Manifest V3 WebExtension** for **Firefox** and **Chromium-based browsers** (Chrome, Brave, Edge, etc.).

It safely intercepts browser downloads via *Native Messaging*, forwarding URLs, session cookies, referrers, and metadata to the `aria2c` engine so you get multi-connection downloads, persistent pause/resume, and full desktop integration.

---

## Key Features

- **Native KDE Plasma / Kirigami UI**: clean sidebar filters (*All, Active, Queued, Paused, Completed, Error*), instant search, and drag-and-drop URL dialog.
- **Managed `aria2c` backend**: multi-connection per server, configurable concurrent downloads, global speed limit, and session resume across restarts.
- **Persistent SQLite history**: keeps download progress and history across app restarts.
- **Desktop integration**: System Tray icon, native Plasma notifications, and D-Bus activation (`io.github.kdownloadmanager.KDownloadManager`).
- **Manifest V3 Browser Extension (Firefox & Chromium)**:
  - Automatic download capture with safe fallback (if the desktop app is unavailable, the browser continues the download normally so nothing is ever lost).
  - Context menu **"Descargar con KDownloadManager"** on links.
  - Configurable filters by excluded domain, excluded file extension, and minimum file size (MB).

---

## Screenshots

### Desktop Application (KDE Plasma)

<div align="center">

<img src="docs/screenshots/app-main.png" alt="KDownloadManager main window" width="820" />
<br />
<sub><i>Main window showing active downloads, progress, speed, and sidebar filters</i></sub>

<br /><br />

<table>
  <tr>
    <td align="center" width="50%">
      <img src="docs/screenshots/app-add-download.png" alt="Add download dialog" width="100%" />
      <br />
      <sub><i>Dialog to add download URLs manually</i></sub>
    </td>
    <td align="center" width="50%">
      <img src="docs/screenshots/app-settings.png" alt="KDownloadManager settings" width="100%" />
      <br />
      <sub><i>aria2c, download folder, and system tray settings</i></sub>
    </td>
  </tr>
</table>

</div>

### Browser Extension
https://addons.mozilla.org/en-US/firefox/addon/kdownloadmanager/

<div align="center">

<img src="docs/screenshots/extension-popup.png" alt="KDownloadManager extension popup" width="260" />
<br />
<sub><i>Compact connection status and quick toggle popup in Firefox / Chromium</i></sub>

</div>

---

## Project Structure

```text
KDownloadManager/
├── app/         # Native C++20 / Qt6 / KF6 / Kirigami app + unit tests
├── extension/   # TypeScript Manifest V3 WebExtension (esbuild)
├── packaging/   # RPM spec file for Fedora
└── scripts/     # Development helpers, native host test, and RPM build script
```

---

## Quick installation

Download precompiled packages from [**Releases**](https://github.com/KdownloadManager/kdownloadmanager/releases):

| Distribution | File | Notes |
|--------------|------|-------|
| Fedora | `kdownloadmanager-*.x86_64.rpm` | `sudo dnf install ./kdownloadmanager-*.rpm` |
| Debian / Ubuntu | `kdownloadmanager_*_amd64.deb` | `sudo apt install ./kdownloadmanager_*.deb` |
| Arch / any Linux | `kdownloadmanager-*-linux-x86_64.tar.gz` | Extract and run `./usr/bin/kdownloadmanager` |

Then install the browser extension from the same Releases (`kdownloadmanager-firefox-*.zip` or `kdownloadmanager-chromium-*.zip`).

With the `tar.gz`, open the app once and use **Settings → Repair connection** (“Reparar conexión”).

---

## Requirements & Building

### 1. Desktop Application (Fedora / KDE Plasma 6)

Core dependencies: `cmake`, `ninja-build`, `gcc-c++`, `extra-cmake-modules`, `qt6` (>= 6.10), `kf6` (>= 6.10, including `Kirigami`, `KirigamiAddons`, `KIO`, `Notifications`, `StatusNotifierItem`), `aria2`.

```bash
cmake -B app/build -S app -G Ninja
cmake --build app/build
ctest --test-dir app/build --output-on-failure
```

To register the native messaging host, D-Bus service, and notifications in your user directory during development:

```bash
./scripts/install-dev.sh
```

### 2. Browser Extension (MV3)

```bash
cd extension
npm install
npm run typecheck
npm run build
```

- **Firefox**: open `about:debugging#/runtime/this-firefox` and load `extension/dist/firefox/manifest.json`.
- **Chromium / Chrome / Brave**: open `chrome://extensions` (Developer mode), load `extension/dist/chromium`, and register its ID via `./scripts/install-dev.sh <32_CHAR_ID>`.

### 3. RPM Packaging (Fedora)

```bash
./scripts/build-rpm.sh
```

Generates binary RPMs in `packaging/rpm/rpmbuild/RPMS/` and SRPMs in `packaging/rpm/rpmbuild/SRPMS/`. The RPM automatically installs the Firefox native messaging host manifest system-wide.

---

## Acknowledgements & Credits

- **Developer**: [TheMrAleX](https://github.com/TheMrAleX)
- **Download Engine**: thanks to [**aria2 (`aria2c`)**](https://aria2.github.io/), the open-source multi-protocol and multi-connection download utility powering all downloads.
- **Ecosystem**: built with **Qt 6**, **KDE Frameworks 6**, and **Kirigami**.

---

## Support the Project (Donations)

If you find **KDownloadManager** useful and would like to support its development, you can donate via cryptocurrency.  
*(Always double-check the **network** before sending any transaction).*

| Cryptocurrency | Network | Address | QR Code |
| :--- | :--- | :--- | :---: |
| **Bitcoin (BTC)** | **Bitcoin (Native SegWit / BIP84)** | `bc1q8wm7tlklupceadhc9uvdrghd0jyzc997087jg2` | <img src="https://api.qrserver.com/v1/create-qr-code/?size=140x140&data=bitcoin:bc1q8wm7tlklupceadhc9uvdrghd0jyzc997087jg2" alt="QR Bitcoin" width="140" /> |
| **Ethereum (ETH)** | **Ethereum Mainnet (ERC-20)** | `0x8915A381d86Da9eB532344434A0e19d50E61Fb4A` | <img src="https://api.qrserver.com/v1/create-qr-code/?size=140x140&data=ethereum:0x8915A381d86Da9eB532344434A0e19d50E61Fb4A" alt="QR Ethereum" width="140" /> |

---

## License

Licensed under the [GNU General Public License v3.0 or later (GPL-3.0-or-later)](LICENSE).
