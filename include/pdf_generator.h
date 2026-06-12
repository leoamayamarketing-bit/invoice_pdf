/**
 * @file    pdf_generator.h
 * @brief   Interfaz pública del generador de facturas PDF
 * @author  Proyecto Factura PDF
 * @date    2024
 *
 * Este módulo encapsula toda la lógica de generación de documentos PDF
 * utilizando la biblioteca libharu (libhpdf). Proporciona una función
 * única que orquesta la creación completa de una factura profesional
 * con imágenes de fondo, logo y datos de productos.
 */

#ifndef PDF_GENERATOR_H
#define PDF_GENERATOR_H

#include <string>

/**
 * @brief   Genera un archivo PDF de factura profesional
 *
 * Crea un documento PDF con las siguientes características:
 *   - Página tamaño carta con imagen de fondo
 *   - Logo de la empresa en la esquina superior izquierda
 *   - Datos del encabezado (empresa, dirección, fecha, número)
 *   - Lista de productos con precios, cantidades y subtotales
 *   - Total general de la factura
 *
 * @param filename  Ruta y nombre del archivo PDF de salida
 *                  (ej: "factura.pdf")
 * @param logoPath  Ruta al archivo PNG del logo de la empresa
 *                  (ej: "logo.png")
 * @param bgPath    Ruta al archivo PNG de la imagen de fondo
 *                  (ej: "fondo.png")
 *
 * @return true si el PDF se generó correctamente,
 *         false si ocurrió algún error durante el proceso
 *
 * @note Las imágenes deben estar en formato PNG. El fondo debe
 *       tener dimensiones acordes al tamaño de página deseado.
 * @warning Este función depende de la biblioteca libharu (libhpdf).
 *          Asegúrese de tenerla instalada antes de compilar.
 */
bool generateInvoice(const std::string& filename,
                     const std::string& logoPath,
                     const std::string& bgPath);

#endif /* PDF_GENERATOR_H */
