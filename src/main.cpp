#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include "config.h"
#include "invoice.h"
#include "item.h"
#include "taxes.h"
#include "pdf_generator.h"
#include "quote.h"
#include "quote_generator.h"

static std::string input(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

static int inputInt(const std::string& prompt) {
    std::string s = input(prompt);
    try { return std::stoi(s); }
    catch (...) { return 0; }
}

static double inputDouble(const std::string& prompt) {
    std::string s = input(prompt);
    try { return std::stod(s); }
    catch (...) { return 0.0; }
}

static std::string todayDate() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << now->tm_mday << "/"
        << std::setw(2) << std::setfill('0') << (now->tm_mon + 1) << "/"
        << (now->tm_year + 1900);
    return oss.str();
}

static std::string todayPlusDays(int days) {
    std::time_t t = std::time(nullptr) + days * 86400;
    std::tm* now = std::localtime(&t);
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << now->tm_mday << "/"
        << std::setw(2) << std::setfill('0') << (now->tm_mon + 1) << "/"
        << (now->tm_year + 1900);
    return oss.str();
}

static int selectOption(const std::string& title,
                        const std::vector<std::string>& opts,
                        int defaultIdx = 0,
                        bool allowCustom = false)
{
    std::cout << "  " << title << "\n\n";
    for (size_t i = 0; i < opts.size(); ++i) {
        std::cout << "    " << (i + 1) << " - " << opts[i] << "\n";
    }
    if (allowCustom)
        std::cout << "    " << (opts.size() + 1) << " - Otro (escribir)\n";
    std::cout << "\n";
    int sel = inputInt("  Opcion [" + std::to_string(defaultIdx + 1) + "]: ");
    if (sel < 1 || sel > (int)opts.size()) sel = defaultIdx + 1;
    return sel - 1;
}

static double inputIVA(const std::string& prompt) {
    std::string s = input(prompt);
    if (s == "21" || s.empty()) return 21.0;
    if (s == "10.5") return 10.5;
    if (s == "27") return 27.0;
    if (s == "0") return 0.0;
    try { return std::stod(s); }
    catch (...) { return 21.0; }
}

static void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void showHeader() {
    clearScreen();
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════╗\n";
    std::cout << "  ║     GENERADOR PROFESIONAL DE DOCUMENTOS     ║\n";
    std::cout << "  ║       Facturas / Presupuestos / Cotiz.      ║\n";
    std::cout << "  ╚══════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

static CompanyConfig loadConfig(int argc, char* argv[]) {
    CompanyConfig c;
    std::string path = "data/company.json";
    if (argc > 1) path = argv[1];

    if (!c.loadFromFile(path)) {
        c.name         = "Mi Empresa S.R.L.";
        c.cuit         = "30-12345678-9";
        c.ivaCondition = "Responsable Inscripto";
        c.address      = "Av. Corrientes 1234";
        c.city         = "CABA";
        c.province     = "Buenos Aires";
        c.postalCode   = "C1043AAZ";
        c.phone        = "+54 11 1234-5678";
        c.email        = "contacto@miempresa.com";
        c.website      = "www.miempresa.com";
        c.pointOfSale  = "0001";
        c.invoiceType  = "A";
        c.logoPath     = "assets/logo.png";
        c.bgPath       = "assets/fondo.png";
    }
    return c;
}

static const std::vector<std::string> PROVINCIAS = {
    "CABA", "Buenos Aires", "Catamarca", "Chaco", "Chubut",
    "Cordoba", "Corrientes", "Entre Rios", "Formosa", "Jujuy",
    "La Pampa", "La Rioja", "Mendoza", "Misiones", "Neuquen",
    "Rio Negro", "Salta", "San Juan", "San Luis", "Santa Cruz",
    "Santa Fe", "Santiago del Estero", "Tierra del Fuego", "Tucuman"
};

static const std::vector<std::string> IVA_CONDITIONS = {
    "Responsable Inscripto",
    "Monotributista",
    "Consumidor Final",
    "Exento",
    "Sujeto Exento",
};

static const std::vector<std::string> TIPOS_FACTURA = {
    "A", "B", "C", "E", "M"
};

static const std::vector<std::string> OPCIONES_SN = {
    "Si", "No"
};

// ───────────────────────────────────────────────────────────────────────────
//  FORMULARIO COMÚN: DATOS DEL CLIENTE
// ───────────────────────────────────────────────────────────────────────────
static void formCliente(ClientData& cli) {
    std::cout << "  ── DATOS DEL CLIENTE ──\n\n";
    cli.name = input("  Cliente: ");
    cli.cuit = input("  CUIT/DNI: ");

    int ivaIdx = selectOption("Condicion IVA:", IVA_CONDITIONS, 2);
    cli.ivaCondition = IVA_CONDITIONS[ivaIdx];

    cli.address = input("  Domicilio: ");
    cli.city = input("  Ciudad: ");

    int provIdx = selectOption("Provincia:", PROVINCIAS, 1);
    cli.province = PROVINCIAS[provIdx];

    cli.postalCode = input("  Codigo Postal: ");
    cli.phone = input("  Telefono: ");
    cli.email = input("  Email: ");
}

// ───────────────────────────────────────────────────────────────────────────
//  FORMULARIO COMÚN: ITEMS
// ───────────────────────────────────────────────────────────────────────────
static void formItems(ItemList& items) {
    std::cout << "\n  ── PRODUCTOS / SERVICIOS ──\n";
    int n = inputInt("\n  Cantidad de items: ");
    if (n <= 0) n = 1;

    const std::vector<std::string> IVA_OPTS = {"21%", "10.5%", "27%", "0%"};
    const double IVA_VALS[] = {21.0, 10.5, 27.0, 0.0};

    for (int i = 0; i < n; ++i) {
        std::cout << "\n  Item #" << (i + 1) << ":\n";
        std::string desc = input("    Descripcion: ");
        int qty   = inputInt("    Cantidad: ");
        double pr = inputDouble("    Precio Unitario ($): ");

        int ivaIdx = selectOption("IVA:", IVA_OPTS, 0);
        double iva = IVA_VALS[ivaIdx];

        if (qty <= 0) qty = 1;
        items.emplace_back(desc, qty, pr, iva);
    }
}

// ───────────────────────────────────────────────────────────────────────────
//  MÓDULO: FACTURA
// ───────────────────────────────────────────────────────────────────────────
static void moduloFactura(const CompanyConfig& company) {
    ClientData client;
    formCliente(client);

    std::cout << "\n  ── DATOS DE LA FACTURA ──\n\n";
    InvoiceData inv;
    inv.company = company;
    inv.client  = client;

    int tipoIdx = selectOption("Tipo Factura:", TIPOS_FACTURA, 0);
    inv.type = TIPOS_FACTURA[tipoIdx];

    inv.pointOfSale = input("  Punto de Venta [" + company.pointOfSale + "]: ");
    if (inv.pointOfSale.empty()) inv.pointOfSale = company.pointOfSale;

    inv.invoiceNumber = input("  Numero Factura [00001]: ");
    if (inv.invoiceNumber.empty()) inv.invoiceNumber = "00001";

    std::string defToday = todayDate();
    inv.issueDate = input("  Fecha Emision [" + defToday + "]: ");
    if (inv.issueDate.empty()) inv.issueDate = defToday;

    std::string defDue = todayPlusDays(30);
    inv.dueDate = input("  Fecha Vencimiento [" + defDue + "]: ");
    if (inv.dueDate.empty()) inv.dueDate = defDue;

    inv.cae = input("  CAE (opcional): ");
    inv.caeDueDate = input("  Vto. CAE (opcional): ");

    formItems(inv.items);

    std::cout << "\n  ── IMPUESTOS ADICIONALES ──\n\n";
    int iibbIdx = selectOption("Aplicar percepcion IIBB?:", OPCIONES_SN, 1);
    inv.taxConfig.applyIIBB = (iibbIdx == 0);
    if (inv.taxConfig.applyIIBB) {
        inv.taxConfig.iibbPercent = inputDouble("  % IIBB [3.0]: ");
        if (inv.taxConfig.iibbPercent <= 0) inv.taxConfig.iibbPercent = 3.0;
    }
    inv.taxConfig.otrosTributos = inputDouble("  Otros tributos ($) [0]: ");
    inv.observations = input("\n  Observaciones: ");

    inv.taxes = calculateTaxes(inv.items, inv.taxConfig);
    inv.subtotal     = inv.taxes.subtotalNeto;
    inv.totalIva     = inv.taxes.totalIva;
    inv.percepciones = inv.taxes.percepcionIIBB + inv.taxes.otrosTributos;
    inv.total        = inv.taxes.total;

    std::cout << "\n  ╔════════════════════════════════════╗\n";
    std::cout << "  ║        RESUMEN DE FACTURA          ║\n";
    std::cout << "  ╚════════════════════════════════════╝\n";
    std::cout << "  Cliente: " << inv.client.name << "\n";
    std::cout << "  CUIT: "    << inv.client.cuit << "\n";
    std::cout << "  Items: "   << inv.items.size() << "\n";
    std::cout << "  Subtotal: $"  << std::fixed << std::setprecision(2) << inv.subtotal << "\n";
    std::cout << "  IVA: $"       << inv.totalIva << "\n";
    if (inv.taxConfig.applyIIBB)
        std::cout << "  IIBB: $" << inv.taxes.percepcionIIBB << "\n";
    std::cout << "  TOTAL: $"     << inv.total << "\n\n";

    int confIdx = selectOption("Generar factura?:", OPCIONES_SN, 0);
    if (confIdx == 1) { std::cout << "  Cancelado.\n"; return; }

    if (!generateInvoicePDF(inv))
        std::cerr << "ERROR: No se pudo generar la factura\n";
    else
        std::cout << "  Factura generada.\n";
}

// ───────────────────────────────────────────────────────────────────────────
//  MÓDULO: PRESUPUESTO / COTIZACIÓN
// ───────────────────────────────────────────────────────────────────────────
static void moduloPresupuesto(const CompanyConfig& company) {
    QuoteData q;
    q.company = company;

    std::cout << "\n  ── TIPO DE DOCUMENTO ──\n\n";
    std::string t = input("  Titulo [PRESUPUESTO]: ");
    q.title = t.empty() ? "PRESUPUESTO" : t;

    std::cout << "\n  ── DATOS DEL CLIENTE ──\n\n";
    q.client.name = input("  Cliente: ");
    q.client.cuit = input("  CUIT/DNI (opcional): ");
    q.client.address = input("  Domicilio: ");
    q.client.city = input("  Ciudad: ");

    int provIdx = selectOption("Provincia:", PROVINCIAS, 1);
    q.client.province = PROVINCIAS[provIdx];

    q.client.phone = input("  Telefono: ");
    q.client.email = input("  Email: ");

    std::cout << "\n  ── DATOS DEL PRESUPUESTO ──\n\n";
    q.quoteNumber = input("  Numero [P-0001]: ");
    if (q.quoteNumber.empty()) q.quoteNumber = "P-0001";

    std::string defToday = todayDate();
    q.issueDate = input("  Fecha Emision [" + defToday + "]: ");
    if (q.issueDate.empty()) q.issueDate = defToday;

    std::string defVal = todayPlusDays(30);
    q.validityDate = input("  Valido hasta [" + defVal + "]: ");
    if (q.validityDate.empty()) q.validityDate = defVal;

    formItems(q.items);

    q.subtotal = 0;
    q.ivaTotal = 0;
    for (const auto& item : q.items) {
        q.subtotal += item.subtotal;
        q.ivaTotal += item.subtotal * (item.ivaPercent / 100.0);
    }
    q.total = q.subtotal + q.ivaTotal;

    std::cout << "\n  ── TERMINOS Y CONDICIONES ──\n\n";
    q.paymentTerms = input("  Forma de pago: ");
    q.deliveryTime = input("  Plazo de entrega: ");
    q.observations = input("  Observaciones: ");

    std::cout << "\n  ╔════════════════════════════════════╗\n";
    std::cout << "  ║     RESUMEN DE PRESUPUESTO         ║\n";
    std::cout << "  ╚════════════════════════════════════╝\n";
    std::cout << "  Cliente: "  << q.client.name << "\n";
    std::cout << "  Items: "    << q.items.size() << "\n";
    std::cout << "  Subtotal: $" << std::fixed << std::setprecision(2) << q.subtotal << "\n";
    if (q.ivaTotal > 0.01)
        std::cout << "  IVA: $"    << q.ivaTotal << "\n";
    std::cout << "  TOTAL: $"     << q.total << "\n\n";

    int confIdx = selectOption("Generar presupuesto?:", OPCIONES_SN, 0);
    if (confIdx == 1) { std::cout << "  Cancelado.\n"; return; }

    if (!generateQuotePDF(q))
        std::cerr << "ERROR: No se pudo generar el presupuesto\n";
    else
        std::cout << "  Presupuesto generado.\n";
}

// ───────────────────────────────────────────────────────────────────────────
//  MAIN
// ───────────────────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    showHeader();
    CompanyConfig company = loadConfig(argc, argv);

    std::cout << "  Seleccione tipo de documento:\n\n";
    std::cout << "    1 - FACTURA (validez fiscal)\n";
    std::cout << "    2 - PRESUPUESTO / COTIZACION (sin validez fiscal)\n\n";
    int opt = inputInt("  Opcion [1]: ");
    if (opt < 1 || opt > 2) opt = 1;

    if (opt == 2) {
        moduloPresupuesto(company);
    } else {
        moduloFactura(company);
    }

    return 0;
}
