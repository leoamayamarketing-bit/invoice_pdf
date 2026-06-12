/**
 * @file    invoice.h
 * @brief   Estructura completa de una factura Argentina
 *
 * Contiene todos los datos necesarios para generar una factura
 * profesional: datos del cliente, items, fechas, impuestos y
 * números de comprobante.
 */

#ifndef INVOICE_H
#define INVOICE_H

#include <string>
#include "item.h"
#include "taxes.h"
#include "config.h"

struct ClientData {
    std::string name;              // Razón social / Nombre
    std::string cuit;              // CUIT / DNI
    std::string ivaCondition;      // Condición frente al IVA
    std::string address;           // Domicilio
    std::string city;              // Localidad
    std::string province;          // Provincia
    std::string postalCode;        // Código postal
    std::string phone;             // Teléfono
    std::string email;             // Correo electrónico

    ClientData() : ivaCondition("Consumidor Final") {}
};

struct InvoiceData {
    // Datos del comprobante
    std::string  type;             // A, B, C, E
    std::string  pointOfSale;      // Punto de venta (0001)
    std::string  invoiceNumber;    // Número de factura
    std::string  cae;              // CAE (código electrónico)
    std::string  caeDueDate;       // Vencimiento del CAE

    // Fechas
    std::string  issueDate;        // Fecha de emisión (DD/MM/AAAA)
    std::string  dueDate;          // Fecha de vencimiento

    // Partes
    CompanyConfig company;         // Datos de la empresa emisora
    ClientData    client;          // Datos del cliente

    // Detalle
    ItemList      items;           // Lista de productos/servicios

    // Impuestos (calculados)
    TaxBreakdown  taxes;           // Desglose de IVA y percepciones
    TaxConfig     taxConfig;       // Configuración de impuestos

    // Totales
    double        subtotal;        // Neto gravado
    double        totalIva;        // Total IVA
    double        percepciones;    // Percepciones
    double        total;           // Total final

    // Observaciones
    std::string  observations;     // Observaciones / leyendas

    InvoiceData() : subtotal(0.0), totalIva(0.0),
                    percepciones(0.0), total(0.0) {}
};

#endif
