// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

export interface Diagnosis {
    title: string;
    fix: string;
}

const REPAIR = "Abre KDownloadManager → Configuración → «Reparar conexión» y reinicia el navegador.";

// Traduce los errores de Native Messaging de Chromium y Firefox a una solución.
export function diagnose(error: string): Diagnosis {
    if (/host not found|no such native application/i.test(error)) {
        return { title: "La app no está registrada en este navegador", fix: `${REPAIR} Si no la tienes, instálala primero.` };
    }
    if (/forbidden/i.test(error)) {
        return {
            title: "La app no reconoce esta extensión",
            fix: `${REPAIR} Usa la extensión de la misma versión publicada en Releases.`
        };
    }
    if (/has exited|failed to start|communicating|unexpected error/i.test(error)) {
        return { title: "El conector se cerró al arrancar", fix: `${REPAIR} Si persiste, reinstala la app.` };
    }
    if (/tiempo de espera|timeout/i.test(error)) {
        return { title: "La app no responde", fix: "Cierra KDownloadManager desde la bandeja, vuelve a abrirlo y pulsa «Comprobar»." };
    }
    return { title: "No se pudo conectar con la app", fix: REPAIR };
}
