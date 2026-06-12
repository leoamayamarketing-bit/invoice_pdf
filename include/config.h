/**
 * @file    config.h
 * @brief   Configuración de la empresa desde archivo JSON
 *
 * Carga los datos de la empresa desde un archivo JSON (data/company.json)
 * para usarlos en la generación de facturas.
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <string>

struct CompanyConfig {
    std::string name;              // Razón social
    std::string cuit;              // CUIT (XX-XXXXXXXX-X)
    std::string ivaCondition;      // Condición frente al IVA
    std::string address;           // Domicilio comercial
    std::string city;              // Localidad
    std::string province;          // Provincia
    std::string postalCode;        // Código postal
    std::string phone;             // Teléfono
    std::string email;             // Correo electrónico
    std::string website;           // Sitio web
    std::string pointOfSale;       // Punto de venta (0001-9999)
    std::string invoiceType;       // Tipo: A, B, C, E
    std::string logoPath;          // Ruta al logo PNG
    std::string bgPath;            // Ruta al fondo PNG

    bool loadFromFile(const std::string& filePath);
};

#endif
