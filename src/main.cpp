/**
 * @file    main.cpp
 * @brief   Punto de entrada del generador de facturas PDF
 * @author  Proyecto Factura PDF
 * @date    2024
 *
 * Programa principal que invoca la generación de una factura PDF
 * profesional. Configura los parámetros iniciales (nombres de archivo,
 * rutas de imágenes) y delega la generación al módulo pdf_generator.
 *
 * Uso:
 *   ./app
 *
 * El programa espera encontrar los archivos "logo.png" y "fondo.png"
 * en el mismo directorio desde donde se ejecuta. El PDF generado se
 * llamará "factura.pdf".
 */

#include <iostream>
#include "pdf_generator.h"

/**
 * @brief   Función principal del programa
 *
 * Define las rutas de los archivos de entrada y salida, e invoca
 * al generador de facturas. Reporta el resultado al usuario.
 *
 * @return 0 si la factura se generó correctamente,
 *         1 si ocurrió algún error
 */
int main() {
    // ─────────────────────────────────────────────────────────────
    // Configuración de archivos
    // ─────────────────────────────────────────────────────────────
    // - Las imágenes de entrada (logo y fondo) se obtienen de assets/
    // - El PDF generado se guarda en outputs/
    const char *filename = "outputs/factura.pdf";
    const char *logo    = "assets/logo.png";
    const char *bg      = "assets/fondo.png";

    // ─────────────────────────────────────────────────────────────
    // Generación de la factura
    // ─────────────────────────────────────────────────────────────
    if (generateInvoice(filename, logo, bg)) {
        // Éxito: el PDF se generó sin errores
        std::cout << "Factura generada exitosamente: " << filename << "\n";
    } else {
        // Error: la generación falló (detalles en stderr)
        return 1;
    }

    return 0;
}
