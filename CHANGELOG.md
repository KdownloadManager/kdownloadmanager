# Changelog

Todos los cambios notables de este proyecto se documentarán en este archivo.

El formato está basado en [Keep a Changelog](https://keepachangelog.com/es/1.0.0/),
y este proyecto adhiere a [Semantic Versioning](https://semver.org/lang/es/).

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
