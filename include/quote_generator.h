/**
 * @file    quote_generator.h
 * @brief   Interfaz del generador de PDF para Presupuestos / Cotizaciones
 *
 * Genera un documento PDF con formato profesional de presupuesto,
 * incluyendo logo, datos de empresa, cliente, items y términos.
 * No tiene validez fiscal (no es factura).
 */

#ifndef QUOTE_GENERATOR_H
#define QUOTE_GENERATOR_H

#include "quote.h"

bool generateQuotePDF(const QuoteData& quote);

#endif
