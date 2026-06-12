/**
 * @file    item.h
 * @brief   Estructura de datos para un item / línea de factura
 *
 * Cada item representa una línea en el detalle de la factura:
 * producto/servicio, cantidad, precio unitario, IVA y subtotal.
 */

#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>

struct Item {
    std::string  description;     // Descripción del producto o servicio
    int          quantity;        // Cantidad
    double       unitPrice;       // Precio unitario sin IVA
    double       ivaPercent;      // Porcentaje de IVA (21.0, 10.5, 27.0, 0.0)
    double       subtotal;        // quantity * unitPrice (calculado)

    Item()
        : quantity(0), unitPrice(0.0), ivaPercent(21.0), subtotal(0.0) {}

    Item(const std::string& desc, int qty, double price, double iva = 21.0)
        : description(desc), quantity(qty), unitPrice(price),
          ivaPercent(iva), subtotal(qty * price) {}
};

using ItemList = std::vector<Item>;

#endif
