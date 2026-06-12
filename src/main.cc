#include <iostream>
#include <hpdf.h>

int main() {
    HPDF_Doc pdf;
    HPDF_Page page;
    const char *filename = "factura.pdf";
    HPDF_Font font;
    HPDF_Image image_logo;
    HPDF_Image image_background;

    /* Creamos el documento PDF */
    pdf = HPDF_New(NULL, NULL);
    if (!pdf) {
        std::cerr << "ERROR: No se pudo crear el objeto PDF\n";
        return 1;
    }

    /* Añadimos una nueva página */
    page = HPDF_AddPage(pdf);
    if (!page) {
        std::cerr << "ERROR: No se pudo crear una nueva página\n";
        HPDF_Free(pdf);
        return 1;
    }

    /* Cargamos la fuente */
    font = HPDF_GetFont(pdf, "Helvetica", NULL);
    if (!font) {
        std::cerr << "ERROR: No se pudo obtener la fuente\n";
        HPDF_Free(pdf);
        return 1;
    }

    /* Cargamos la imagen del logo */
    image_logo = HPDF_LoadPngImageFromFile(pdf, "logo.png");
    if (!image_logo) {
        std::cerr << "ERROR: No se pudo cargar la imagen del logo\n";
        HPDF_Free(pdf);
        return 1;
    }

    /* Cargamos la imagen de fondo */
    image_background = HPDF_LoadPngImageFromFile(pdf, "fondo.png");
    if (!image_background) {
        std::cerr << "ERROR: No se pudo cargar la imagen de fondo\n";
        HPDF_Free(pdf);
        return 1;
    }

    /* Establecemos la fuente y el tamaño */
    HPDF_Page_SetFontAndSize(page, font, 12);

    /* Dibujamos el fondo */
    HPDF_REAL background_width = HPDF_Image_GetWidth(image_background);
    HPDF_REAL background_height = HPDF_Image_GetHeight(image_background);
    HPDF_Page_DrawImage(page, image_background, 0, 0, background_width, background_height);

    /* Dibujamos la imagen del logo con tamaño ajustado */
    HPDF_REAL logo_width = 64;
    HPDF_REAL logo_height = 64;
    HPDF_Page_DrawImage(page, image_logo, 50, 700, logo_width, logo_height);

    /* Mostramos los detalles de la factura */
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, 200, 700);
    HPDF_Page_ShowText(page, "Datos de la empresa:");
    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Dirección de la empresa");
    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Fecha de factura: 01/05/2024");
    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Número de factura: 001");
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
    HPDF_Page_MoveTextPos(page, 0, -20);
    HPDF_Page_ShowText(page, "Total: $775");
    HPDF_Page_EndText(page);

    /* Guardamos el documento en un archivo */
    if (HPDF_SaveToFile(pdf, filename) != HPDF_OK) {
        std::cerr << "ERROR: No se pudo guardar el archivo PDF\n";
        HPDF_Free(pdf);
        return 1;
    }

    /* Liberamos los recursos */
    HPDF_Free(pdf);

    std::cout << "La factura se ha generado correctamente en '" << filename << "'\n";

    return 0;
}
