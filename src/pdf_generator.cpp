#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cmath>
#include <hpdf.h>
#include "pdf_generator.h"
#include "invoice.h"

static std::string formatCurrency(double value) {
    std::ostringstream oss;
    oss << "$ " << std::fixed << std::setprecision(2) << value;
    return oss.str();
}

static std::string generateInvoiceNumber(const InvoiceData& inv) {
    return inv.pointOfSale + "-" + inv.invoiceNumber;
}

bool generateInvoicePDF(const InvoiceData& invoice, const PageLayout& layout) {
    // ── Crear documento ──────────────────────────────────────────
    HPDF_Doc pdf = HPDF_New(NULL, NULL);
    if (!pdf) {
        std::cerr << "ERROR: No se pudo crear el documento PDF\n";
        return false;
    }

    // ── Página ──────────────────────────────────────────────────
    HPDF_Page page = HPDF_AddPage(pdf);
    if (!page) {
        std::cerr << "ERROR: No se pudo crear la pagina\n";
        HPDF_Free(pdf);
        return false;
    }

    HPDF_Page_SetWidth(page, layout.pageW);
    HPDF_Page_SetHeight(page, layout.pageH);

    double m = layout.margin;
    double y = layout.pageH - m;

    // ── Fuentes ─────────────────────────────────────────────────
    HPDF_Font fontNorm = HPDF_GetFont(pdf, "Helvetica", NULL);
    HPDF_Font fontBold = HPDF_GetFont(pdf, "Helvetica-Bold", NULL);
    HPDF_Font fontSmall = HPDF_GetFont(pdf, "Helvetica", NULL);

    if (!fontNorm || !fontBold) {
        std::cerr << "ERROR: No se pudo cargar la fuente\n";
        HPDF_Free(pdf);
        return false;
    }

    // ── Fondo (si existe) ───────────────────────────────────────
    if (!invoice.company.bgPath.empty()) {
        HPDF_Image bg = HPDF_LoadPngImageFromFile(pdf, invoice.company.bgPath.c_str());
        if (bg) {
            HPDF_Page_DrawImage(page, bg, 0, 0,
                                HPDF_Image_GetWidth(bg),
                                HPDF_Image_GetHeight(bg));
        }
    }

    // ═════════════════════════════════════════════════════════════
    //  ENCABEZADO: Logo + Datos del emisor
    // ═════════════════════════════════════════════════════════════

    // Logo
    if (!invoice.company.logoPath.empty()) {
        HPDF_Image logo = HPDF_LoadPngImageFromFile(pdf, invoice.company.logoPath.c_str());
        if (logo) {
            HPDF_Page_DrawImage(page, logo, m, y - 55, 55, 55);
        }
    }

    // Datos de la empresa (columna derecha del encabezado)
    HPDF_Page_SetFontAndSize(page, fontBold, 14);
    HPDF_Page_BeginText(page);

    double infoX = m + 70;
    HPDF_Page_MoveTextPos(page, infoX, y - 5);
    HPDF_Page_ShowText(page, invoice.company.name.c_str());

    HPDF_Page_SetFontAndSize(page, fontSmall, 8);
    HPDF_Page_MoveTextPos(page, 0, -12);
    std::string cuitStr = "CUIT: " + invoice.company.cuit;
    HPDF_Page_ShowText(page, cuitStr.c_str());

    HPDF_Page_MoveTextPos(page, 0, -10);
    std::string ivaStr = "IVA: " + invoice.company.ivaCondition;
    HPDF_Page_ShowText(page, ivaStr.c_str());

    HPDF_Page_MoveTextPos(page, 0, -10);
    HPDF_Page_ShowText(page, invoice.company.address.c_str());

    HPDF_Page_MoveTextPos(page, 0, -10);
    std::string locStr = invoice.company.city + ", " + invoice.company.province;
    HPDF_Page_ShowText(page, locStr.c_str());

    HPDF_Page_MoveTextPos(page, 0, -10);
    std::string telStr = "Tel: " + invoice.company.phone;
    HPDF_Page_ShowText(page, telStr.c_str());

    HPDF_Page_MoveTextPos(page, 0, -10);
    std::string emailStr = "Email: " + invoice.company.email;
    HPDF_Page_ShowText(page, emailStr.c_str());

    HPDF_Page_EndText(page);

    // ═════════════════════════════════════════════════════════════
    //  TÍTULO: FACTURA
    // ═════════════════════════════════════════════════════════════
    y -= 85;
    HPDF_Page_SetFontAndSize(page, fontBold, 18);
    HPDF_Page_BeginText(page);
    std::string title = "FACTURA " + invoice.type;
    HPDF_Page_MoveTextPos(page, m, y);
    HPDF_Page_ShowText(page, title.c_str());

    HPDF_Page_SetFontAndSize(page, fontSmall, 9);
    HPDF_Page_MoveTextPos(page, 0, -14);
    std::string nroStr = "Nro: " + generateInvoiceNumber(invoice);
    HPDF_Page_ShowText(page, nroStr.c_str());
    HPDF_Page_EndText(page);

    // CAE (columna derecha)
    HPDF_Page_SetFontAndSize(page, fontSmall, 8);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, layout.pageW - m - 120, y + 5);
    if (!invoice.cae.empty()) {
        std::string caeStr = "CAE: " + invoice.cae;
        HPDF_Page_ShowText(page, caeStr.c_str());
        HPDF_Page_MoveTextPos(page, 0, -10);
        std::string caeDue = "Vto. CAE: " + invoice.caeDueDate;
        HPDF_Page_ShowText(page, caeDue.c_str());
    }
    HPDF_Page_EndText(page);

    // ═════════════════════════════════════════════════════════════
    //  LÍNEA SEPARADORA
    // ═════════════════════════════════════════════════════════════
    y -= 5;
    HPDF_Page_SetLineWidth(page, 0.5);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, layout.pageW - m, y);
    HPDF_Page_Stroke(page);

    // ═════════════════════════════════════════════════════════════
    //  DATOS DEL CLIENTE
    // ═════════════════════════════════════════════════════════════
    y -= 18;
    HPDF_Page_SetFontAndSize(page, fontBold, 10);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    HPDF_Page_ShowText(page, "DATOS DEL CLIENTE");
    HPDF_Page_EndText(page);

    y -= 15;
    HPDF_Page_SetFontAndSize(page, fontSmall, 9);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    std::string cliName = "Cliente: " + invoice.client.name;
    HPDF_Page_ShowText(page, cliName.c_str());

    HPDF_Page_MoveTextPos(page, 0, -12);
    std::string cliCuit = "CUIT/DNI: " + invoice.client.cuit;
    HPDF_Page_ShowText(page, cliCuit.c_str());

    HPDF_Page_MoveTextPos(page, 0, -12);
    std::string cliIva = "IVA: " + invoice.client.ivaCondition;
    HPDF_Page_ShowText(page, cliIva.c_str());

    HPDF_Page_MoveTextPos(page, 0, -12);
    HPDF_Page_ShowText(page, invoice.client.address.c_str());

    HPDF_Page_MoveTextPos(page, 0, -12);
    std::string cliLoc = invoice.client.city + ", " + invoice.client.province;
    HPDF_Page_ShowText(page, cliLoc.c_str());
    HPDF_Page_EndText(page);

    // Fechas (columna derecha)
    HPDF_Page_SetFontAndSize(page, fontSmall, 9);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, layout.pageW - m - 100, y);
    std::string fecEmision = "Emision: " + invoice.issueDate;
    HPDF_Page_ShowText(page, fecEmision.c_str());
    HPDF_Page_MoveTextPos(page, 0, -12);
    std::string fecVto = "Vencimiento: " + invoice.dueDate;
    HPDF_Page_ShowText(page, fecVto.c_str());
    HPDF_Page_MoveTextPos(page, 0, -12);
    std::string CBU = "CBU: 0000000000000000000000";
    HPDF_Page_ShowText(page, CBU.c_str());
    HPDF_Page_MoveTextPos(page, 0, -12);
    std::string alias = "Alias: MI.EMPRESA.SRL";
    HPDF_Page_ShowText(page, alias.c_str());
    HPDF_Page_EndText(page);

    // ── Cliente y fechas ──
    // (Posición ajustada dinámicamente según cantidad de líneas)

    // ═════════════════════════════════════════════════════════════
    //  LÍNEA SEPARADORA
    // ═════════════════════════════════════════════════════════════
    y -= 72;
    HPDF_Page_SetLineWidth(page, 0.5);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, layout.pageW - m, y);
    HPDF_Page_Stroke(page);

    // ═════════════════════════════════════════════════════════════
    //  TABLA: ENCABEZADO DE COLUMNAS
    // ═════════════════════════════════════════════════════════════
    double colDesc   = m;
    double colQty    = colDesc + 230;
    double colPrice  = colQty + 50;
    double colIva    = colPrice + 65;
    double colSubtot = colIva + 50;


    y -= 15;
    HPDF_Page_SetFontAndSize(page, fontBold, 9);

    // Fondo del encabezado de tabla
    HPDF_Page_SetRGBFill(page, 0.2, 0.2, 0.2);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, layout.pageW - m, y);
    HPDF_Page_LineTo(page, layout.pageW - m, y - 14);
    HPDF_Page_LineTo(page, m, y - 14);
    HPDF_Page_ClosePathFillStroke(page);

    HPDF_Page_SetFontAndSize(page, fontBold, 9);
    HPDF_Page_BeginText(page);
    HPDF_Page_SetRGBFill(page, 1, 1, 1);
    HPDF_Page_MoveTextPos(page, colDesc + 3, y - 10);
    HPDF_Page_ShowText(page, "Descripcion");
    HPDF_Page_MoveTextPos(page, colQty - colDesc, 0);
    HPDF_Page_ShowText(page, "Cant.");
    HPDF_Page_MoveTextPos(page, colPrice - colQty, 0);
    HPDF_Page_ShowText(page, "P. Unit.");
    HPDF_Page_MoveTextPos(page, colIva - colPrice, 0);
    HPDF_Page_ShowText(page, "IVA %");
    HPDF_Page_MoveTextPos(page, colSubtot - colIva, 0);
    HPDF_Page_ShowText(page, "Subtotal");
    HPDF_Page_EndText(page);

    y -= 14;

    // ── Filas de items ─────────────────────────────────────────
    HPDF_Page_SetFontAndSize(page, fontSmall, 8);
    HPDF_Page_SetRGBFill(page, 0, 0, 0);

    for (size_t i = 0; i < invoice.items.size(); ++i) {
        const auto& item = invoice.items[i];
        y -= 13;

        // Fondo alternado (zebra striping)
        if (i % 2 == 0) {
            HPDF_Page_SetRGBFill(page, 0.95, 0.95, 0.95);
            HPDF_Page_MoveTo(page, m, y + 2);
            HPDF_Page_LineTo(page, layout.pageW - m, y + 2);
            HPDF_Page_LineTo(page, layout.pageW - m, y - 11);
            HPDF_Page_LineTo(page, m, y - 11);
            HPDF_Page_ClosePathFillStroke(page);
            HPDF_Page_SetRGBFill(page, 0, 0, 0);
        }

        HPDF_Page_BeginText(page);
        HPDF_Page_SetRGBFill(page, 0, 0, 0);
        HPDF_Page_MoveTextPos(page, colDesc + 3, y - 10);

        // Truncar descripción si es muy larga
        std::string desc = item.description;
        HPDF_Page_ShowText(page, desc.c_str());

        HPDF_Page_MoveTextPos(page, colQty - colDesc, 0);
        std::string qtyStr = std::to_string(item.quantity);
        HPDF_Page_ShowText(page, qtyStr.c_str());

        HPDF_Page_MoveTextPos(page, colPrice - colQty, 0);
        HPDF_Page_ShowText(page, formatCurrency(item.unitPrice).c_str());

        HPDF_Page_MoveTextPos(page, colIva - colPrice, 0);
        std::ostringstream ivaSs;
        ivaSs << std::fixed << std::setprecision(1) << item.ivaPercent << "%";
        HPDF_Page_ShowText(page, ivaSs.str().c_str());

        HPDF_Page_MoveTextPos(page, colSubtot - colIva, 0);
        HPDF_Page_ShowText(page, formatCurrency(item.subtotal).c_str());

        HPDF_Page_EndText(page);
    }

    // ═════════════════════════════════════════════════════════════
    //  LÍNEA SEPARADORA FINAL TABLA
    // ═════════════════════════════════════════════════════════════
    y -= 5;
    HPDF_Page_SetLineWidth(page, 0.5);
    HPDF_Page_SetRGBFill(page, 0, 0, 0);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, layout.pageW - m, y);
    HPDF_Page_Stroke(page);

    // ═════════════════════════════════════════════════════════════
    //  TOTALES (columna derecha)
    // ═════════════════════════════════════════════════════════════
    double totalX = layout.pageW - m - 140;
    y -= 18;

    HPDF_Page_SetFontAndSize(page, fontSmall, 9);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, totalX, y);

    HPDF_Page_ShowText(page, "Subtotal Neto:");
    HPDF_Page_MoveTextPos(page, 100, 0);
    HPDF_Page_ShowText(page, formatCurrency(invoice.taxes.subtotalNeto).c_str());
    HPDF_Page_MoveTextPos(page, -100, -14);

    if (invoice.taxes.iva21 > 0.01) {
        HPDF_Page_ShowText(page, "IVA 21%:");
        HPDF_Page_MoveTextPos(page, 100, 0);
        HPDF_Page_ShowText(page, formatCurrency(invoice.taxes.iva21).c_str());
        HPDF_Page_MoveTextPos(page, -100, -14);
    }
    if (invoice.taxes.iva105 > 0.01) {
        HPDF_Page_ShowText(page, "IVA 10.5%:");
        HPDF_Page_MoveTextPos(page, 100, 0);
        HPDF_Page_ShowText(page, formatCurrency(invoice.taxes.iva105).c_str());
        HPDF_Page_MoveTextPos(page, -100, -14);
    }
    if (invoice.taxes.iva27 > 0.01) {
        HPDF_Page_ShowText(page, "IVA 27%:");
        HPDF_Page_MoveTextPos(page, 100, 0);
        HPDF_Page_ShowText(page, formatCurrency(invoice.taxes.iva27).c_str());
        HPDF_Page_MoveTextPos(page, -100, -14);
    }

    if (invoice.taxes.percepcionIIBB > 0.01) {
        HPDF_Page_ShowText(page, "Percepcion IIBB:");
        HPDF_Page_MoveTextPos(page, 100, 0);
        HPDF_Page_ShowText(page, formatCurrency(invoice.taxes.percepcionIIBB).c_str());
        HPDF_Page_MoveTextPos(page, -100, -14);
    }

    if (invoice.taxes.otrosTributos > 0.01) {
        HPDF_Page_ShowText(page, "Otros Tributos:");
        HPDF_Page_MoveTextPos(page, 100, 0);
        HPDF_Page_ShowText(page, formatCurrency(invoice.taxes.otrosTributos).c_str());
        HPDF_Page_MoveTextPos(page, -100, -14);
    }

    // Línea separadora antes del total
    HPDF_Page_SetRGBFill(page, 0.5, 0.5, 0.5);
    HPDF_Page_MoveTextPos(page, 0, -3);
    HPDF_Page_ShowText(page, "─────────────────────");
    HPDF_Page_MoveTextPos(page, 0, -5);

    // Total final en negrita
    HPDF_Page_SetFontAndSize(page, fontBold, 11);
    HPDF_Page_SetRGBFill(page, 0, 0, 0);
    HPDF_Page_ShowText(page, "TOTAL:");
    HPDF_Page_MoveTextPos(page, 100, 0);
    HPDF_Page_ShowText(page, formatCurrency(invoice.taxes.total).c_str());
    HPDF_Page_EndText(page);

    // ═════════════════════════════════════════════════════════════
    //  OBSERVACIONES
    // ═════════════════════════════════════════════════════════════
    y -= 90;
    if (!invoice.observations.empty()) {
        HPDF_Page_SetFontAndSize(page, fontSmall, 8);
        HPDF_Page_BeginText(page);
        HPDF_Page_MoveTextPos(page, m, y);
        HPDF_Page_ShowText(page, "Observaciones:");
        HPDF_Page_MoveTextPos(page, 0, -10);
        HPDF_Page_ShowText(page, invoice.observations.c_str());
        HPDF_Page_EndText(page);
        y -= 20;
    }

    // ═════════════════════════════════════════════════════════════
    //  FOOTER: Datos de contacto
    // ═════════════════════════════════════════════════════════════
    y = 30;
    HPDF_Page_SetLineWidth(page, 0.3);
    HPDF_Page_MoveTo(page, m, y + 10);
    HPDF_Page_LineTo(page, layout.pageW - m, y + 10);
    HPDF_Page_Stroke(page);

    HPDF_Page_SetFontAndSize(page, fontSmall, 7);
    HPDF_Page_SetRGBFill(page, 0.4, 0.4, 0.4);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    std::string footer = invoice.company.name + " | CUIT: " + invoice.company.cuit;
    footer += " | " + invoice.company.address;
    footer += " | Tel: " + invoice.company.phone;
    HPDF_Page_ShowText(page, footer.c_str());

    HPDF_Page_MoveTextPos(page, 0, -9);
    std::string footer2 = "Email: " + invoice.company.email + " | Web: " + invoice.company.website;
    HPDF_Page_ShowText(page, footer2.c_str());
    HPDF_Page_EndText(page);

    // ═════════════════════════════════════════════════════════════
    //  GUARDAR
    // ═════════════════════════════════════════════════════════════
    std::string outputPath = "outputs/" + generateInvoiceNumber(invoice) + ".pdf";
    if (HPDF_SaveToFile(pdf, outputPath.c_str()) != HPDF_OK) {
        std::cerr << "ERROR: No se pudo guardar " << outputPath << "\n";
        HPDF_Free(pdf);
        return false;
    }

    HPDF_Free(pdf);
    std::cout << "Factura generada: " << outputPath << "\n";
    return true;
}
