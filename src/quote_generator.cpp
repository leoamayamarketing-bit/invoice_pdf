/**
 * @file    quote_generator.cpp
 * @brief   Implementación del generador de PDF para Presupuestos
 *
 * Renderiza un presupuesto profesional con libharu:
 *   - Logo de la empresa + datos del emisor
 *   - Título "PRESUPUESTO" + número y fechas
 *   - Datos del cliente
 *   - Tabla de items con precios
 *   - Totales (subtotal, IVA si aplica, total)
 *   - Términos y condiciones
 *   - Footer con contacto
 */

#include <iostream>
#include <iomanip>
#include <sstream>
#include <hpdf.h>
#include "quote_generator.h"

static std::string fmtCurrency(double v) {
    std::ostringstream oss;
    oss << "$ " << std::fixed << std::setprecision(2) << v;
    return oss.str();
}

bool generateQuotePDF(const QuoteData& quote) {
    HPDF_Doc pdf = HPDF_New(NULL, NULL);
    if (!pdf) return false;

    HPDF_Page page = HPDF_AddPage(pdf);
    if (!page) { HPDF_Free(pdf); return false; }

    HPDF_Page_SetWidth(page, 612);
    HPDF_Page_SetHeight(page, 792);

    double m = 40;
    double y = 792 - m;

    HPDF_Font fb = HPDF_GetFont(pdf, "Helvetica-Bold", NULL);
    HPDF_Font fn = HPDF_GetFont(pdf, "Helvetica", NULL);
    if (!fb || !fn) { HPDF_Free(pdf); return false; }

    // ── Logo ──
    if (!quote.company.logoPath.empty()) {
        HPDF_Image logo = HPDF_LoadPngImageFromFile(pdf, quote.company.logoPath.c_str());
        if (logo) HPDF_Page_DrawImage(page, logo, m, y - 55, 55, 55);
    }

    // ── Datos del emisor ──
    HPDF_Page_SetFontAndSize(page, fb, 14);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m + 70, y - 5);
    HPDF_Page_ShowText(page, quote.company.name.c_str());

    HPDF_Page_SetFontAndSize(page, fn, 8);
    HPDF_Page_MoveTextPos(page, 0, -12);
    HPDF_Page_ShowText(page, ("CUIT: " + quote.company.cuit).c_str());
    HPDF_Page_MoveTextPos(page, 0, -10);
    HPDF_Page_ShowText(page, quote.company.address.c_str());
    HPDF_Page_MoveTextPos(page, 0, -10);
    HPDF_Page_ShowText(page, (quote.company.city + ", " + quote.company.province).c_str());
    HPDF_Page_MoveTextPos(page, 0, -10);
    HPDF_Page_ShowText(page, ("Tel: " + quote.company.phone).c_str());
    HPDF_Page_MoveTextPos(page, 0, -10);
    HPDF_Page_ShowText(page, ("Email: " + quote.company.email).c_str());
    HPDF_Page_EndText(page);

    // ═══════════════════════════════════════════════════════════
    //  TÍTULO: PRESUPUESTO / COTIZACIÓN
    // ═══════════════════════════════════════════════════════════
    y -= 85;
    HPDF_Page_SetFontAndSize(page, fb, 20);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    HPDF_Page_ShowText(page, quote.title.c_str());

    HPDF_Page_SetFontAndSize(page, fn, 10);
    HPDF_Page_MoveTextPos(page, 0, -16);
    HPDF_Page_ShowText(page, ("Nro: " + quote.quoteNumber).c_str());
    HPDF_Page_EndText(page);

    // Fechas (columna derecha)
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, 612 - m - 130, y + 5);
    HPDF_Page_ShowText(page, ("Emision: " + quote.issueDate).c_str());
    HPDF_Page_MoveTextPos(page, 0, -14);
    HPDF_Page_ShowText(page, ("Valido hasta: " + quote.validityDate).c_str());
    HPDF_Page_EndText(page);

    // ── Línea ──
    y -= 5;
    HPDF_Page_SetLineWidth(page, 1.5);
    HPDF_Page_SetRGBStroke(page, 0.2, 0.2, 0.2);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, 612 - m, y);
    HPDF_Page_Stroke(page);

    // ═══════════════════════════════════════════════════════════
    //  DATOS DEL CLIENTE
    // ═══════════════════════════════════════════════════════════
    y -= 18;
    HPDF_Page_SetFontAndSize(page, fb, 10);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    HPDF_Page_ShowText(page, "DATOS DEL CLIENTE");
    HPDF_Page_EndText(page);

    y -= 15;
    HPDF_Page_SetFontAndSize(page, fn, 9);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    HPDF_Page_ShowText(page, ("Cliente: " + quote.client.name).c_str());
    HPDF_Page_MoveTextPos(page, 0, -12);
    if (!quote.client.cuit.empty())
        HPDF_Page_ShowText(page, ("CUIT/DNI: " + quote.client.cuit).c_str());
    else
        HPDF_Page_ShowText(page, "CUIT/DNI: -");
    HPDF_Page_MoveTextPos(page, 0, -12);
    HPDF_Page_ShowText(page, quote.client.address.c_str());
    HPDF_Page_MoveTextPos(page, 0, -12);
    HPDF_Page_ShowText(page, (quote.client.city + ", " + quote.client.province).c_str());
    HPDF_Page_EndText(page);

    // ═══════════════════════════════════════════════════════════
    //  TABLA DE ITEMS
    // ═══════════════════════════════════════════════════════════
    y -= 65;
    HPDF_Page_SetLineWidth(page, 0.5);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, 612 - m, y);
    HPDF_Page_Stroke(page);

    double cDesc  = m;
    double cQty   = cDesc + 240;
    double cPrice = cQty + 50;
    double cIva   = cPrice + 65;
    double cTotal = cIva + 50;

    y -= 15;
    HPDF_Page_SetRGBFill(page, 0.2, 0.2, 0.2);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, 612 - m, y);
    HPDF_Page_LineTo(page, 612 - m, y - 14);
    HPDF_Page_LineTo(page, m, y - 14);
    HPDF_Page_ClosePathFillStroke(page);

    HPDF_Page_SetFontAndSize(page, fb, 9);
    HPDF_Page_SetRGBFill(page, 1, 1, 1);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, cDesc + 3, y - 10);
    HPDF_Page_ShowText(page, "Descripcion");
    HPDF_Page_MoveTextPos(page, cQty - cDesc, 0);
    HPDF_Page_ShowText(page, "Cant.");
    HPDF_Page_MoveTextPos(page, cPrice - cQty, 0);
    HPDF_Page_ShowText(page, "P. Unit.");
    HPDF_Page_MoveTextPos(page, cIva - cPrice, 0);
    HPDF_Page_ShowText(page, "IVA %");
    HPDF_Page_MoveTextPos(page, cTotal - cIva, 0);
    HPDF_Page_ShowText(page, "Total");
    HPDF_Page_EndText(page);

    y -= 16;
    HPDF_Page_SetRGBFill(page, 0, 0, 0);
    HPDF_Page_SetFontAndSize(page, fn, 8);

    for (size_t i = 0; i < quote.items.size(); ++i) {
        const auto& item = quote.items[i];
        y -= 20;

        if (i % 2 == 0) {
            HPDF_Page_SetRGBFill(page, 0.95, 0.95, 0.95);
            HPDF_Page_MoveTo(page, m, y + 2);
            HPDF_Page_LineTo(page, 612 - m, y + 2);
            HPDF_Page_LineTo(page, 612 - m, y - 18);
            HPDF_Page_LineTo(page, m, y - 18);
            HPDF_Page_ClosePathFillStroke(page);
        }

        HPDF_Page_SetRGBFill(page, 0, 0, 0);
        HPDF_Page_BeginText(page);
        HPDF_Page_MoveTextPos(page, cDesc + 3, y - 12);
        HPDF_Page_ShowText(page, item.description.c_str());
        HPDF_Page_MoveTextPos(page, cQty - cDesc, 0);
        HPDF_Page_ShowText(page, std::to_string(item.quantity).c_str());
        HPDF_Page_MoveTextPos(page, cPrice - cQty, 0);
        HPDF_Page_ShowText(page, fmtCurrency(item.unitPrice).c_str());
        HPDF_Page_MoveTextPos(page, cIva - cPrice, 0);
        std::ostringstream ivs;
        ivs << std::fixed << std::setprecision(1) << item.ivaPercent << "%";
        HPDF_Page_ShowText(page, ivs.str().c_str());
        HPDF_Page_MoveTextPos(page, cTotal - cIva, 0);
        HPDF_Page_ShowText(page, fmtCurrency(item.subtotal).c_str());
        HPDF_Page_EndText(page);
    }

    // ═══════════════════════════════════════════════════════════
    //  LÍNEA SEPARADORA
    // ═══════════════════════════════════════════════════════════
    y -= 22;
    HPDF_Page_SetLineWidth(page, 0.5);
    HPDF_Page_MoveTo(page, m, y);
    HPDF_Page_LineTo(page, 612 - m, y);
    HPDF_Page_Stroke(page);

    // ═══════════════════════════════════════════════════════════
    //  TOTALES
    // ═══════════════════════════════════════════════════════════
    y -= 28;
    double tx = 612 - m - 145;
    HPDF_Page_SetFontAndSize(page, fn, 9);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, tx, y);

    auto totalLine = [&](const std::string& label, double value) {
        HPDF_Page_ShowText(page, label.c_str());
        HPDF_Page_MoveTextPos(page, 110, 0);
        HPDF_Page_ShowText(page, fmtCurrency(value).c_str());
        HPDF_Page_MoveTextPos(page, -110, -15);
    };

    totalLine("Subtotal:", quote.subtotal);

    if (quote.ivaTotal > 0.01) totalLine("IVA:", quote.ivaTotal);

    HPDF_Page_SetFontAndSize(page, fb, 11);
    HPDF_Page_MoveTextPos(page, 0, -4);
    HPDF_Page_ShowText(page, "─────────────────────");
    HPDF_Page_MoveTextPos(page, 0, -6);
    HPDF_Page_ShowText(page, "TOTAL:");
    HPDF_Page_MoveTextPos(page, 110, 0);
    HPDF_Page_ShowText(page, fmtCurrency(quote.total).c_str());
    HPDF_Page_EndText(page);

    // ═══════════════════════════════════════════════════════════
    //  TÉRMINOS Y CONDICIONES
    // ═══════════════════════════════════════════════════════════
    y -= 75;
    HPDF_Page_SetFontAndSize(page, fb, 9);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    HPDF_Page_ShowText(page, "Terminos y Condiciones");
    HPDF_Page_EndText(page);

    y -= 14;
    HPDF_Page_SetFontAndSize(page, fn, 8);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);

    if (!quote.paymentTerms.empty()) {
        HPDF_Page_ShowText(page, ("Forma de pago: " + quote.paymentTerms).c_str());
        HPDF_Page_MoveTextPos(page, 0, -10);
    }
    if (!quote.deliveryTime.empty()) {
        HPDF_Page_ShowText(page, ("Plazo de entrega: " + quote.deliveryTime).c_str());
        HPDF_Page_MoveTextPos(page, 0, -10);
    }
    if (!quote.observations.empty()) {
        HPDF_Page_ShowText(page, quote.observations.c_str());
        HPDF_Page_MoveTextPos(page, 0, -10);
    }

    // Leyenda legal
    HPDF_Page_MoveTextPos(page, 0, -10);
    HPDF_Page_SetFontAndSize(page, fn, 7);
    HPDF_Page_SetRGBFill(page, 0.5, 0.5, 0.5);
    HPDF_Page_ShowText(page, "Este documento es un presupuesto sin validez fiscal.");
    HPDF_Page_EndText(page);

    // ═══════════════════════════════════════════════════════════
    //  FOOTER
    // ═══════════════════════════════════════════════════════════
    y = 30;
    HPDF_Page_SetRGBFill(page, 0.4, 0.4, 0.4);
    HPDF_Page_SetLineWidth(page, 0.3);
    HPDF_Page_MoveTo(page, m, y + 10);
    HPDF_Page_LineTo(page, 612 - m, y + 10);
    HPDF_Page_Stroke(page);

    HPDF_Page_SetFontAndSize(page, fn, 7);
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, m, y);
    std::string f = quote.company.name + " | CUIT: " + quote.company.cuit;
    f += " | " + quote.company.address + " | Tel: " + quote.company.phone;
    HPDF_Page_ShowText(page, f.c_str());
    HPDF_Page_MoveTextPos(page, 0, -9);
    HPDF_Page_ShowText(page, ("Email: " + quote.company.email).c_str());
    HPDF_Page_EndText(page);

    // ── Guardar ─────────────────────────────────────────────
    std::string qn = quote.quoteNumber;
    if (qn.empty()) qn = "P-0001";
    if (qn.find("P-") != 0) qn = "P-" + qn;
    std::string out = "outputs/" + qn + ".pdf";
    if (HPDF_SaveToFile(pdf, out.c_str()) != HPDF_OK) {
        std::cerr << "ERROR: No se pudo guardar " << out << "\n";
        HPDF_Free(pdf);
        return false;
    }

    HPDF_Free(pdf);
    std::cout << "Presupuesto generado: " << out << "\n";
    return true;
}
