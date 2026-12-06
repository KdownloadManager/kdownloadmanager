<div align="center">

<img src="app/data/icons/128-apps-io.github.kdownloadmanager.KDownloadManager.png" alt="KDownloadManager logo" width="112" />

# KDownloadManager

**Gestor de descargas nativo para KDE Plasma impulsado por `aria2c`**

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/KDE%20Plasma-6%20%7C%20Qt%206.10%2B-1d99f3.svg)](https://kde.org/)
[![Engine](https://img.shields.io/badge/Engine-aria2c-2ea44f.svg)](https://aria2.github.io/)
[![Extension](https://img.shields.io/badge/WebExtension-Manifest%20V3-ff7139.svg)](extension/)

</div>

---

## Descripción

**KDownloadManager** es un gestor de descargas nativo diseñado específicamente para integrarse en **KDE Plasma** (C++20, Qt 6, KDE Frameworks 6 y Kirigami), acompañado de una **WebExtension Manifest V3** para **Firefox** y navegadores basados en **Chromium** (Chrome, Brave, Edge, etc.).

Intercepta las descargas del navegador de forma segura mediante *Native Messaging*, transfiriendo URLs, *cookies* de sesión, *referrer* y metadatos al motor `aria2c` para aprovechar descargas multiconexión, pausa/reanudación persistente y control total desde el escritorio.

---

## Características principales

- **Interfaz nativa KDE Plasma / Kirigami**: diseño limpio con barra lateral de filtros (*Todas, Activas, En cola, Pausadas, Completadas, Con error*), búsqueda instantánea y diálogo para añadir URLs (incluso arrastrando enlaces).
- **Motor `aria2c` gestionado automáticamente**: múltiples conexiones por servidor, límite de descargas simultáneas, límite de velocidad global y reanudación tras reinicios.
- **Historial persistente con SQLite**: conserva el progreso y estado de las descargas entre sesiones.
- **Integración con el escritorio**: icono en la bandeja del sistema (*System Tray*), notificaciones nativas de Plasma y servicio D-Bus (`io.github.kdownloadmanager.KDownloadManager`).
- **Extensión WebExtension MV3 (Firefox y Chromium)**:
  - Captura automática de descargas con respaldo seguro (si la app no responde, la descarga continúa en el navegador sin perderse).
  - Menú contextual **"Descargar con KDownloadManager"** sobre enlaces.
  - Filtros configurables por dominio excluido, extensión excluida y tamaño mínimo en MB.

---

## Estructura del proyecto

```text
KDownloadManager/
├── app/         # Aplicación nativa C++20 / Qt6 / KF6 / Kirigami + tests
├── extension/   # WebExtension Manifest V3 en TypeScript (esbuild)
├── packaging/   # Spec file para empaquetado RPM en Fedora
└── scripts/     # Utilidades de desarrollo, test del host nativo y build RPM
```

---

## Requisitos y compilación

### 1. Aplicación de escritorio (Fedora / KDE Plasma 6)

Dependencias principales: `cmake`, `ninja-build`, `gcc-c++`, `extra-cmake-modules`, `qt6` (>= 6.10), `kf6` (>= 6.10, incluyendo `Kirigami`, `KirigamiAddons`, `KIO`, `Notifications`, `StatusNotifierItem`), `aria2`.

```bash
cmake -B app/build -S app -G Ninja
cmake --build app/build
ctest --test-dir app/build --output-on-failure
```

Para registrar el host nativo, D-Bus y notificaciones en tu usuario durante desarrollo:

```bash
./scripts/install-dev.sh
```

### 2. Extensión del navegador (MV3)

```bash
cd extension
npm install
npm run typecheck
npm run build
```

- **Firefox**: abre `about:debugging#/runtime/this-firefox` y carga `extension/dist/firefox/manifest.json`.
- **Chromium / Chrome / Brave**: abre `chrome://extensions` (Modo de desarrollador), carga `extension/dist/chromium` y registra el ID ejecutando `./scripts/install-dev.sh <ID_32_LETRAS>`.

### 3. Empaquetado RPM (Fedora)

```bash
./scripts/build-rpm.sh
```

Genera los paquetes binarios en `packaging/rpm/rpmbuild/RPMS/` y el SRPM en `packaging/rpm/rpmbuild/SRPMS/`. El RPM instala automáticamente el manifiesto de *Native Messaging* para Firefox.

---

## Agradecimientos y Créditos

- **Desarrollador**: [TheMrAleX](https://github.com/TheMrAleX)
- **Motor de descargas**: gracias a [**aria2 (`aria2c`)**](https://aria2.github.io/), el motor multiprotocolo y multiconexión de código abierto que impulsa todas las descargas.
- **Ecosistema**: construido con **Qt 6**, **KDE Frameworks 6** y **Kirigami**.

---

## Apoya el proyecto (Donaciones)

Si **KDownloadManager** te resulta útil y quieres apoyar su desarrollo, puedes hacerlo mediante criptomonedas.  
*(Verifica siempre la **red** antes de enviar cualquier transacción).*

| Criptomoneda | Red | Dirección | Código QR |
| :--- | :--- | :--- | :---: |
| **Bitcoin (BTC)** | **Bitcoin (BTC)** | `PON_AQUI_TU_DIRECCION_BTC` | <img src="https://api.qrserver.com/v1/create-qr-code/?size=140x140&data=bitcoin:PON_AQUI_TU_DIRECCION_BTC" alt="QR Bitcoin" width="140" /> |
| **Ethereum (ETH)** | **Ethereum Mainnet (ERC-20)** | `PON_AQUI_TU_DIRECCION_ETH` | <img src="https://api.qrserver.com/v1/create-qr-code/?size=140x140&data=ethereum:PON_AQUI_TU_DIRECCION_ETH" alt="QR Ethereum" width="140" /> |

> **Nota al editar:** reemplaza `PON_AQUI_TU_DIRECCION_BTC` y `PON_AQUI_TU_DIRECCION_ETH` por tus direcciones reales (tanto en la columna de **Dirección** como dentro de `data=...` en la URL de la imagen QR) y ajusta la **Red** si prefieres recibir por otra red (por ejemplo Arbitrum, Optimism, Base, Lightning, etc.). GitHub generará y mostrará los códigos QR automáticamente.

---

## Licencia

Distribuido bajo la licencia [GNU General Public License v3.0 or later (GPL-3.0-or-later)](LICENSE).
