# Cómo contribuir a KDownloadManager

Gracias por interesarte en contribuir a KDownloadManager. Este documento explica cómo puedes ayudar.

## Formas de contribuir

- Reportar bugs usando la plantilla de *Issues*.
- Sugerir mejoras o nuevas características.
- Enviar *pull requests* con correcciones o nuevas funcionalidades.
- Mejorar la documentación o las traducciones.
- Ayudar con el empaquetado para otras distribuciones (Arch, Debian, openSUSE, etc.).

## Antes de empezar

1. Revisa que no exista ya un *issue* o *pull request* abierto sobre lo mismo.
2. Si es una característica nueva, abre un *issue* primero para discutirla antes de escribir código.
3. Lee el [Código de Conducta](CODE_OF_CONDUCT.md).

## Configuración del entorno de desarrollo

### Dependencias (Fedora / KDE Plasma 6)

```bash
sudo dnf install \
  cmake ninja-build gcc-c++ pkg-config \
  extra-cmake-modules appstream desktop-file-utils \
  kf6-rpm-macros kf6-kirigami-addons-devel \
  'cmake(KF6Config)' 'cmake(KF6CoreAddons)' 'cmake(KF6DBusAddons)' \
  'cmake(KF6I18n)' 'cmake(KF6KIO)' 'cmake(KF6Kirigami)' \
  'cmake(KF6Notifications)' 'cmake(KF6StatusNotifierItem)' 'cmake(KF6WindowSystem)' \
  'cmake(Qt6Core)' 'cmake(Qt6DBus)' 'cmake(Qt6Gui)' 'cmake(Qt6Network)' \
  'cmake(Qt6Qml)' 'cmake(Qt6Quick)' 'cmake(Qt6QuickControls2)' \
  'cmake(Qt6Sql)' 'cmake(Qt6Test)' 'cmake(Qt6WebSockets)' 'cmake(Qt6Widgets)' \
  kf6-kirigami kf6-kirigami-addons kf6-qqc2-desktop-style aria2 qt6-qtsvg
```

### Compilar la aplicación

```bash
cmake -B app/build -S app -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build app/build
ctest --test-dir app/build --output-on-failure
```

### Compilar la extensión

```bash
cd extension
npm ci
npm run typecheck
npm run build
```

## Estilo de código

- C++20 con KDE Frameworks 6 y Qt 6.
- Sigue el [KDE Frameworks Coding Style](https://community.kde.org/Policies/Kdelibs_Coding_Style).
- Cabecera SPDX obligatoria en cada archivo nuevo:

```cpp
// SPDX-FileCopyrightText: 2026 Tu Nombre <tu@correo.com>
// SPDX-License-Identifier: GPL-3.0-or-later
```

- Los comentarios y nombres en código están en inglés.
- Los textos visibles al usuario van en español dentro de `i18n()` de KI18n.

## Enviar un pull request

1. Haz un *fork* del repositorio.
2. Crea una rama desde `main`: `git checkout -b mi-mejora`.
3. Realiza tus cambios y commitea con mensajes claros en inglés.
4. Sube tu rama: `git push origin mi-mejora`.
5. Abre un *pull request* contra la rama `main` de este repositorio.
6. Rellena la plantilla de *pull request*.

## Reporte de bugs

Usa la plantilla de *reporte de errores* en la pestaña *Issues*. Incluye:

- Versión de KDownloadManager.
- Distribución y versión de Plasma/Qt6/KF6.
- Pasos para reproducir el problema.
- Comportamiento esperado vs. real.
- Registros o capturas si corresponde.

## Licencia

Al contribuir, aceptas que tus contribuciones se distribuyan bajo la misma licencia del proyecto: **GPL-3.0-or-later**.