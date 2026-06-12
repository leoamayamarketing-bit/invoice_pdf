#ifndef PDF_GENERATOR_H
#define PDF_GENERATOR_H

#include <string>
#include "invoice.h"

struct PageLayout {
    double pageW;
    double pageH;
    double margin;

    PageLayout() : pageW(612), pageH(792), margin(40) {}
};

bool generateInvoicePDF(const InvoiceData& invoice, const PageLayout& layout = PageLayout());

#endif
