# KDownloadManager WebExtension - Build Instructions (AMO Review)

This package contains the full TypeScript source code and build configuration for the **KDownloadManager** Firefox extension.

## Build Environment Used

- **Operating System**: Linux (`x86_64`, Fedora)
- **Node.js**: `v22.23.1`
- **npm**: `10.9.8`
- **Bundler / Compiler**: `esbuild` (`^0.25.0`, pinned in `package-lock.json`) and `typescript` (`^5.8.0`)

All dependencies are downloaded directly from the official npm registry (`package-lock.json` is included). No code obfuscation or minification is used (`esbuild` bundles TypeScript sources into readable IIFE files).

## Steps to Reproduce the Firefox Build

Run the following commands from the root directory of this source package:

```bash
npm ci
npm run typecheck
npm run build:firefox
```

## Output Location

The generated Firefox extension files will be placed in:

```text
dist/firefox/
```

Comparing `dist/firefox/` against the contents of `kdownloadmanager-firefox-0.1.0.zip` should yield zero differences.
