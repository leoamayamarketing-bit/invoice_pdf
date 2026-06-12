#include <fstream>
#include <iostream>
#include <sstream>
#include "json.hpp"
#include "config.h"

bool CompanyConfig::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "ERROR: No se pudo abrir " << filePath << "\n";
        return false;
    }

    try {
        std::stringstream buffer;
        buffer << file.rdbuf();
        nlohmann::json j = nlohmann::json::parse(buffer.str());

        auto& c = j["company"];
        name          = c["name"];
        cuit          = c["cuit"];
        ivaCondition  = c["iva_condition"];
        address       = c["address"];
        city          = c["city"];
        province      = c["province"];
        postalCode    = c["postal_code"];
        phone         = c["phone"];
        email         = c["email"];
        website       = c["website"];
        pointOfSale   = c["point_of_sale"];
        invoiceType   = c["invoice_type"];
        logoPath      = c["logo"];
        bgPath        = c["background"];
    } catch (const std::exception& e) {
        std::cerr << "ERROR: parseando company.json: " << e.what() << "\n";
        return false;
    }

    return true;
}
