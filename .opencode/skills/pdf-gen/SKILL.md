---
name: pdf-gen
description: Use for the professional PDF invoice generator in pdf_src/. Build, run, test, or modify the Argentine invoice system (Factura A/B/C/E). Trigger on files like main.cpp, pdf_generator.cpp, invoice.h, taxes.cpp, config.cpp, company.json, Makefile, or keywords "factura", "invoice", "libharu", "hpdf", "CUIT", "IVA", "IIBB".
---

# PDF Invoice Generator — Factura Profesional Argentina

Sistema completo de facturación electrónica argentina en C++.

## Algoritmo / Flujo

```
main.cpp
  ├─► Cargar company.json (config.h / config.cpp)
  ├─► Formulario CLI: datos del cliente
  │     nombre, CUIT, condición IVA, domicilio, etc.
  ├─► Formulario: datos de factura
  │     tipo (A/B/C/E), punto de venta, número, CAE, fechas
  ├─► Formulario: items (cantidad variable)
  │     descripción, cantidad, precio unitario, % IVA
  ├─► Formulario: impuestos adicionales
  │     percepción IIBB, otros tributos
  ├─► Cálculo de totales (taxes.cpp)
  │     subtotal → IVA desglosado (21/10.5/27/0)
  │     → percepciones → total final
  ├─► Resumen en pantalla
  └─► generateInvoicePDF() (pdf_generator.cpp)
        ├─► Crear documento HPDF_New
        ├─► Fondo + Logo desde assets/
        ├─► Encabezado: empresa, CUIT, condición IVA
        ├─► Título: FACTURA A/B/C/E + número + CAE
        ├─► Datos del cliente + fechas
        ├─► Tabla de items (zebra striping)
        ├─► Totales: IVA desglosado, IIBB, total
        ├─► Footer con contacto
        └─► Guardar en outputs/{ptoVta}-{numero}.pdf
```

## Estructura

```
pdf_src/
├── data/company.json            # Config empresa (CUIT, IVA, logo)
├── include/
│   ├── config.h                 # Interfaz de carga JSON
│   ├── invoice.h                # Estructura InvoiceData + ClientData
│   ├── item.h                   # Struct Item + ItemList
│   ├── taxes.h                  # TaxBreakdown + TaxConfig + calculateTaxes()
│   └── pdf_generator.h          # generateInvoicePDF() + PageLayout
├── src/
│   ├── main.cpp                 # Entry point + formulario CLI
│   ├── config.cpp               # Parser JSON a CompanyConfig
│   ├── taxes.cpp                # Cálculo de IVA, IIBB, totales
│   └── pdf_generator.cpp        # Render PDF con libharu
└── assets/                      # logo.png, fondo.png
```

## Compilación

```bash
make
```

## Ejecución

```bash
./bin/app
```
o con ruta custom:
```bash
./bin/app data/company.json
```

## Pruebas

```bash
# Probar con archivo de entrada (no interactivo)
./bin/app < tests/test_basic.txt
```

## Dependencias

| Paquete    | macOS                    | Linux (Debian)            |
|-----------|--------------------------|---------------------------|
| libharu   | `brew install libharu`   | `apt install libhpdf-dev` |
| Compilador| `xcode-select --install` | `apt install build-essential` |

## Make targets

- `make` — compilar
- `make clean` — limpiar objetos, binario y PDFs
