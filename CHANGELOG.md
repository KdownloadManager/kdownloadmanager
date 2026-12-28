# Changelog

Todos los cambios notables de este proyecto se documentarán en este archivo.

El formato está basado en [Keep a Changelog](https://keepachangelog.com/es/1.0.0/),
y este proyecto adhiere a [Semantic Versioning](https://semver.org/lang/es/).

## [0.1.2] - 2026-12-28

### Added
- Browser connection check and one-click repair in the app; actionable errors in the extension popup.

### Fixed
- The app failed to start on Ubuntu 26.04 (`onValueModified` in the settings page).
- The DEB now depends on the KDE Qt Quick Controls style.
- Native host wrapper no longer depends on `PATH`.
- Chromium, Chrome and Edge host manifests are installed by the RPM and DEB, with a stable extension ID.
- Cookies are reused on retry and link probes while the app is running.
- A mismatched refresh link no longer cancels the browser download.
- The aria2 RPC secret is no longer visible in the process list.
- Queues larger than 100 entries are no longer truncated.

## [0.1.1] - 2026-12-13

### Añadido
- Detección automática de enlaces caducados (`LINK_EXPIRED` en HTTP 401/403/404/410) y reanudación con enlace nuevo mediante `UpdateLinkDialog`, arrastrar y soltar o modo espera desde el navegador.
- Validación previa de nombre, tamaño y soporte `Range`, notificación `linkExpired` y soporte en la extensión MV3 (popup y menú contextual).

### Corregido
- Advertencias de Kirigami `PageRow` al navegar entre Configuración, Acerca de y filtros, y restauración del `GlobalDrawer` al redimensionar la ventana.
- Advertencia de `QObject::startTimer` al salir desde el icono de la bandeja del sistema.

## [0.1.0] - 2026-12-07

### Añadido
- Versión inicial pública de KDownloadManager.
- Aplicación nativa para KDE Plasma 6 (C++20, Qt 6, KDE Frameworks 6, Kirigami).
- Motor de descargas `aria2c` gestionado internamente con pausa/reanudación persistente.
- Historial persistente en SQLite.
- Integración con bandeja del sistema, notificaciones nativas de Plasma y D-Bus.
- Extensión WebExtension Manifest V3 para Firefox y Chromium/Chrome/Brave/Edge.
- Empaquetado: `.rpm` (Fedora), `.deb` (Debian/Ubuntu), `.tar.gz` binario compilado (Arch Linux).

### Cambiado
- Ninguno

### Eliminado
- Ninguno

### Corregido
- `QQmlEngine` incomplete type al generar `Settings::create()` en compilaciones con KF 6.24+.
