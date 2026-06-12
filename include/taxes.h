/**
 * @file    taxes.h
 * @brief   Cálculos de impuestos para factura argentina
 *
 * Implementa el cálculo de:
 *   - IVA (21%, 10.5%, 27%, 0%)
 *   - Percepciones de IIBB (Ingresos Brutos) según provincia
 *   - Otras percepciones opcionales
 *
 * Todos los valores monetarios se manejan en pesos argentinos (ARS)
 * con precisión de 2 decimales usando double.
 */

#ifndef TAXES_H
#define TAXES_H

#include <string>
#include <map>
#include "item.h"

struct TaxBreakdown {
    double iva21;            // Total IVA 21%
    double iva105;           // Total IVA 10.5%
    double iva27;            // Total IVA 27%
    double iva0;             // Total IVA 0%
    double totalIva;         // Suma de todos los IVAs
    double percepcionIIBB;   // Percepción de Ingresos Brutos
    double otrosTributos;    // Otros impuestos
    double subtotalNeto;     // Suma de subtotales sin IVA
    double total;            // Subtotal + IVA + percepciones
};

struct TaxConfig {
    double iibbPercent;      // Porcentaje de percepción IIBB (ej: 3.0)
    bool   applyIIBB;        // Aplicar percepción de IIBB
    double otrosTributos;    // Otros tributos fijos

    TaxConfig() : iibbPercent(3.0), applyIIBB(true), otrosTributos(0.0) {}
};

TaxBreakdown calculateTaxes(const ItemList& items, const TaxConfig& config = TaxConfig());

#endif
