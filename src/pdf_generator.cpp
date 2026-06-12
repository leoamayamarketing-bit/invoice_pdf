/**
 * @file    pdf_generator.cpp
 * @brief   Implementación del generador de facturas PDF
 * @author  Proyecto Factura PDF
 * @date    2024
 *
 * Implementa la función generateInvoice() declarada en pdf_generator.h.
 * Utiliza la API de libharu (libhpdf) para construir un documento PDF
 * profesional con imágenes, texto formateado y layout preciso.
 *
 * Flujo de trabajo:
 *   1. Crear el documento PDF con HPDF_New()
 *   2. Agregar una página con HPDF_AddPage()
 *   3. Cargar la fuente tipográfica Helvetica
 *   4. Cargar las imágenes PNG (logo y fondo)
 *   5. Dibujar el fondo en toda la página
 *   6. Dibujar el logo en la posición deseada
 *   7. Escribir los datos de la factura usando el sistema de texto
 *   8. Guardar el documento en un archivo
 *   9. Liberar los recursos con HPDF_Free()
 */

#include <iostream>
#include <hpdf.h>
#include "pdf_generator.h"

/**
 * @brief   Genera una factura en formato PDF con diseño profesional
 *
 * @param filename  Nombre del archivo PDF de salida
 * @param logoPath  Ruta al archivo PNG del logo
 * @param bgPath    Ruta al archivo PNG del fondo
 * @return true en éxito, false en caso de error
 *
 * La función sigue una secuencia estricta de inicialización:
 * primero el documento, luego la página, la fuente, las imágenes
 * y finalmente el contenido textual. Cada paso valida el resultado
 * antes de continuar, liberando recursos si algo falla.
 */
bool generateInvoice(const std::string& filename,
                     const std::string& logoPath,
                     const std::string& bgPath) {

    // ─────────────────────────────────────────────────────────────
    // Paso 1: Crear el objeto PDF principal
    // ─────────────────────────────────────────────────────────────
    // HPDF_New() recibe dos punteros:
    //   - Primer parámetro: función de callback para errores (NULL = default)
    //   - Segundo parámetro: dato de usuario para el callback (NULL = ninguno)
    // Devuelve NULL si no hay memoria suficiente o falla la inicialización.
    HPDF_Doc pdf = HPDF_New(NULL, NULL);
    if (!pdf) {
        std::cerr << "ERROR: No se pudo crear el objeto PDF\n";
        return false;
    }

    // ─────────────────────────────────────────────────────────────
    // Paso 2: Agregar una página al documento
    // ─────────────────────────────────────────────────────────────
    // HPDF_AddPage() crea una nueva página con tamaño por defecto (carta).
    // Devuelve NULL si el documento no es válido o no hay memoria.
    HPDF_Page page = HPDF_AddPage(pdf);
    if (!page) {
        std::cerr << "ERROR: No se pudo crear una nueva página\n";
        HPDF_Free(pdf);
        return false;
    }

    // ─────────────────────────────────────────────────────────────
    // Paso 3: Cargar la fuente tipográfica
    // ─────────────────────────────────────────────────────────────
    // HPDF_GetFont() carga una fuente predefinida del PDF.
    //   - "Helvetica": fuente estándar sin serifas (siempre disponible)
    //   - Segundo parámetro: codificación (NULL = ISO Latin-1)
    // Helvetica es una de las 14 fuentes base del PDF que no requieren
    // incrustación, garantizando compatibilidad universal.
    HPDF_Font font = HPDF_GetFont(pdf, "Helvetica", NULL);
    if (!font) {
        std::cerr << "ERROR: No se pudo obtener la fuente\n";
        HPDF_Free(pdf);
        return false;
    }

    // ─────────────────────────────────────────────────────────────
    // Paso 4: Cargar la imagen del logo de la empresa
    // ─────────────────────────────────────────────────────────────
    // HPDF_LoadPngImageFromFile() carga una imagen PNG desde el disco.
    // El archivo debe existir y ser un PNG válido.
    // La imagen se almacena internamente en el documento PDF.
    HPDF_Image image_logo = HPDF_LoadPngImageFromFile(pdf, logoPath.c_str());
    if (!image_logo) {
        std::cerr << "ERROR: No se pudo cargar la imagen del logo\n";
        HPDF_Free(pdf);
        return false;
    }

    // ─────────────────────────────────────────────────────────────
    // Paso 5: Cargar la imagen de fondo de la factura
    // ─────────────────────────────────────────────────────────────
    // Similar al logo, pero esta imagen se usará como fondo de página
    // ocupando todo el espacio disponible.
    HPDF_Image image_background = HPDF_LoadPngImageFromFile(pdf, bgPath.c_str());
    if (!image_background) {
        std::cerr << "ERROR: No se pudo cargar la imagen de fondo\n";
        HPDF_Free(pdf);
        return false;
    }

    // ─────────────────────────────────────────────────────────────
    // Paso 6: Configurar fuente y tamaño del texto
    // ─────────────────────────────────────────────────────────────
    // Establece la fuente activa y el tamaño en puntos para todas las
    // operaciones de texto subsiguientes en esta página.
    // 12 puntos es un tamaño estándar para cuerpo de texto en facturas.
    HPDF_Page_SetFontAndSize(page, font, 12);

    // ─────────────────────────────────────────────────────────────
    // Paso 7: Dibujar la imagen de fondo
    // ─────────────────────────────────────────────────────────────
    // HPDF_Page_DrawImage() dibuja una imagen en las coordenadas (x, y)
    // especificadas, escalándola al ancho y alto indicados.
    // Se coloca en la esquina inferior izquierda (0, 0) con su tamaño
    // original para que cubra toda la página.
    HPDF_REAL background_width = HPDF_Image_GetWidth(image_background);
    HPDF_REAL background_height = HPDF_Image_GetHeight(image_background);
    HPDF_Page_DrawImage(page, image_background, 0, 0,
                        background_width, background_height);

    // ─────────────────────────────────────────────────────────────
    // Paso 8: Dibujar el logo de la empresa
    // ─────────────────────────────────────────────────────────────
    // El logo se coloca en la posición (50, 700) con un tamaño fijo
    // de 64x64 puntos, en la zona superior izquierda de la página.
    // Nota: El sistema de coordenadas de PDF tiene el origen (0, 0)
    // en la esquina inferior izquierda. Y crece hacia arriba.
    HPDF_Page_DrawImage(page, image_logo, 50, 700, 64, 64);

    // ─────────────────────────────────────────────────────────────
    // Paso 9: Iniciar el bloque de texto de la factura
    // ─────────────────────────────────────────────────────────────
    // HPDF_Page_BeginText() inicia un bloque de texto. Todo el texto
    // debe ir entre BeginText() y EndText(). Múltiples llamadas a
    // ShowText() pueden hacerse dentro del mismo bloque.
    HPDF_Page_BeginText(page);

    // ─────────────────────────────────────────────────────────────
    // Paso 10: Escribir los datos del encabezado
    // ─────────────────────────────────────────────────────────────
    // HPDF_Page_MoveTextPos() mueve el cursor de texto a una posición
    // relativa (dx, dy) desde la posición actual.
    // Se usa (200, 700) para posicionar el texto al lado del logo.
    HPDF_Page_MoveTextPos(page, 200, 700);
    HPDF_Page_ShowText(page, "Datos de la empresa:");

    // Se mueve 20 puntos hacia abajo para la siguiente línea
    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Dirección de la empresa");

    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Fecha de factura: 01/05/2024");

    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Numero de factura: 001");

    // ─────────────────────────────────────────────────────────────
    // Paso 11: Escribir los productos de la factura
    // ─────────────────────────────────────────────────────────────
    // Se deja un espacio adicional (40 puntos) antes de la lista de
    // productos para separar visualmente el encabezado del detalle.
    HPDF_Page_MoveTextPos(page, 0, -40);
    HPDF_Page_ShowText(page, "Producto 1 - Precio: $100 - Cantidad: 2 - Subtotal: $200");

    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Producto 2 - Precio: $50 - Cantidad: 1 - Subtotal: $50");

    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Producto 3 - Precio: $75 - Cantidad: 3 - Subtotal: $225");

    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Producto 4 - Precio: $120 - Cantidad: 1 - Subtotal: $120");

    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Producto 5 - Precio: $90 - Cantidad: 2 - Subtotal: $180");

    // ─────────────────────────────────────────────────────────────
    // Paso 12: Escribir el total general
    // ─────────────────────────────────────────────────────────────
    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Total: $775");

    // ─────────────────────────────────────────────────────────────
    // Paso 13: Finalizar el bloque de texto
    // ─────────────────────────────────────────────────────────────
    // Cierra el bloque de texto iniciado con BeginText().
    // Después de esta llamada no se pueden escribir más textos sin
    // iniciar un nuevo bloque.
    HPDF_Page_EndText(page);

    // ─────────────────────────────────────────────────────────────
    // Paso 14: Guardar el documento PDF en un archivo
    // ─────────────────────────────────────────────────────────────
    // HPDF_SaveToFile() escribe el documento completo al archivo
    // especificado. Si el archivo ya existe, lo sobrescribe.
    // Devuelve HPDF_OK (0) si la operación fue exitosa.
    if (HPDF_SaveToFile(pdf, filename.c_str()) != HPDF_OK) {
        std::cerr << "ERROR: No se pudo guardar el archivo PDF\n";
        HPDF_Free(pdf);
        return false;
    }

    // ─────────────────────────────────────────────────────────────
    // Paso 15: Liberar los recursos del documento
    // ─────────────────────────────────────────────────────────────
    // HPDF_Free() libera toda la memoria asociada al documento PDF,
    // incluyendo páginas, fuentes, imágenes y el stream del archivo.
    // Es obligatorio llamarla para evitar fugas de memoria.
    HPDF_Free(pdf);

    return true;
}
