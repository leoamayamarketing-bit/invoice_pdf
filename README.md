# PDF Invoice Generator — Generador Profesional de Facturas en PDF

**Versión:** 1.0.0
**Biblioteca:** libharu (libhpdf) + zlib
**Lenguaje:** C++11

---

## Descripción

Este proyecto genera facturas en formato PDF con diseño profesional
utilizando la biblioteca **libharu (libhpdf)**. Incluye imagen de fondo,
logo corporativo, datos de la empresa, detalle de productos y cálculo
de totales.

El código está completamente documentado línea por línea en español.

---

## Estructura del Proyecto

```
pdf_src/
│
├── Makefile
├── README.md
├── .gitignore
├── .opencode/skills/pdf-gen/SKILL.md
├── prompt.txt
│
├── assets/               # Imágenes y recursos estáticos
│   ├── logo.png
│   ├── fondo.png
│   └── factura1.png
│
├── bin/                  # Ejecutable compilado
│   └── app
│
├── include/
│   └── pdf_generator.h
│
├── obj/                  # Archivos objeto (compilación)
│
├── outputs/              # PDFs generados
│   └── factura.pdf
│
├── scripts/
│   └── compile.sh
│
└── src/
    ├── main.cc           # [Legacy]
    ├── main.cpp
    └── pdf_generator.cpp
```

---

## Requisitos del Sistema

| Biblioteca   | Propósito                    | Instalación                      |
|-------------|------------------------------|----------------------------------|
| libharu     | Generación de documentos PDF | `brew install libharu` (macOS)   |
| zlib        | Compresión de datos PDF      | Incluida con libharu             |
| g++/clang++ | Compilador C++11             | `xcode-select --install` (macOS) |

---

## Compilación y Ejecución

```bash
make
./bin/app
```

El PDF generado estará en `outputs/factura.pdf`.

### Limpiar

```bash
make clean
```

---

## Flujo de Trabajo

```
Inicio
  ├─► Crear documento PDF (HPDF_New)
  ├─► Agregar página (HPDF_AddPage)
  ├─► Cargar fuente Helvetica (HPDF_GetFont)
  ├─► Cargar imágenes PNG (logo + fondo)
  ├─► Dibujar fondo en página completa
  ├─► Dibujar logo en posición superior izquierda
  ├─► Escribir datos de factura
  │     ├─► Encabezado (empresa, dirección, fecha, número)
  │     ├─► Detalle de productos
  │     └─► Total general
  ├─► Guardar PDF (HPDF_SaveToFile)
  └─► Liberar recursos (HPDF_Free)
```

---

## Personalización

- **Fondo**: reemplace `assets/fondo.png`
- **Logo**: reemplace `assets/logo.png`
- **Datos y productos**: modifique `src/pdf_generator.cpp`
- **Fuente**: cambie "Helvetica" por Times-Roman, Courier, etc.
