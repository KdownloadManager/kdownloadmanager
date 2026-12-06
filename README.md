# KDownloadManager

Native download manager for Fedora KDE Plasma built with C++20, Qt6, KDE Frameworks 6, Kirigami, aria2c, and a Manifest V3 WebExtension.

## Compilación en desarrollo

```bash
cmake -B app/build -S app -G Ninja
cmake --build app/build
ctest --test-dir app/build --output-on-failure
```

Para registrar el host nativo, D-Bus y notificaciones en tu usuario durante desarrollo:

```bash
./scripts/install-dev.sh
```

## Extensión del navegador (MV3)

```bash
cd extension
npm install
npm run typecheck
npm run build
```

- **Firefox**: `about:debugging#/runtime/this-firefox` → cargar `extension/dist/firefox/manifest.json`.
- **Chromium / Chrome / Brave**: `chrome://extensions` (Modo de desarrollador) → cargar `extension/dist/chromium` y ejecutar `./scripts/install-dev.sh <ID_32_LETRAS>`.

## Empaquetado RPM (Fedora)

```bash
./scripts/build-rpm.sh
```

Genera los RPM en `packaging/rpm/rpmbuild/RPMS/` y el SRPM en `packaging/rpm/rpmbuild/SRPMS/`.
Note: the RPM installs the native messaging host manifest for Firefox automatically; unpacked Chromium/Chrome/Brave extensions still require `./scripts/install-dev.sh <ID>` until a fixed extension ID is published.
