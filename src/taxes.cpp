#include <cmath>
#include "taxes.h"

TaxBreakdown calculateTaxes(const ItemList& items, const TaxConfig& config) {
    TaxBreakdown tb = {};

    for (const auto& item : items) {
        double neto = item.subtotal;  // quantity * unitPrice
        tb.subtotalNeto += neto;

        if (std::abs(item.ivaPercent - 21.0) < 0.01)
            tb.iva21 += neto * 0.21;
        else if (std::abs(item.ivaPercent - 10.5) < 0.01)
            tb.iva105 += neto * 0.105;
        else if (std::abs(item.ivaPercent - 27.0) < 0.01)
            tb.iva27 += neto * 0.27;
        // ivaPercent == 0: exento
    }

    tb.totalIva = tb.iva21 + tb.iva105 + tb.iva27 + tb.iva0;

    if (config.applyIIBB) {
        tb.percepcionIIBB = tb.subtotalNeto * (config.iibbPercent / 100.0);
    }

    tb.otrosTributos = config.otrosTributos;

    tb.total = tb.subtotalNeto + tb.totalIva
             + tb.percepcionIIBB + tb.otrosTributos;

    return tb;
}
