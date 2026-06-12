/**
 * @file    quote.h
 * @brief   Estructura de datos para Presupuesto / Cotización
 *
 * Un presupuesto es un documento comercial NO fiscal que detalla
 * productos/servicios con sus precios. A diferencia de la factura,
 * no tiene validez fiscal (no lleva CAE, punto de venta, ni tipo).
 */

#ifndef QUOTE_H
#define QUOTE_H

#include <string>
#include <vector>
#include "item.h"
#include "config.h"

struct QuoteClient {
    std::string name;
    std::string cuit;            // Opcional en presupuesto
    std::string address;
    std::string city;
    std::string province;
    std::string phone;
    std::string email;
};

struct QuoteData {
    // Encabezado
    std::string  title;          // "PRESUPUESTO" o "COTIZACION"
    std::string  quoteNumber;    // Número de presupuesto
    std::string  issueDate;      // Fecha de emisión
    std::string  validityDate;   // Válido hasta

    // Partes
    CompanyConfig company;
    QuoteClient   client;

    // Detalle
    ItemList      items;

    // Totales (calculados)
    double        subtotal;
    double        ivaTotal;      // Opcional, puede ser 0
    double        total;

    // Términos
    std::string  paymentTerms;   // Forma de pago
    std::string  deliveryTime;   // Plazo de entrega
    std::string  observations;   // Observaciones / términos legales

    QuoteData() : subtotal(0.0), ivaTotal(0.0), total(0.0) {}
};

#endif
