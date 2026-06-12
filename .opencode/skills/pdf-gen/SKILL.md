---
name: pdf-gen
description: Use for the PDF invoice generation C++ project in pdf_src/. Build, run, or modify this project. Trigger on filenames like main.cpp, pdf_generator.h, Makefile, or keywords "pdf", "factura", "invoice", "libharu", "hpdf".
---

# PDF Invoice Generator Project

C++ project that generates invoice PDFs using libharu (libhpdf).

## Structure

- `src/main.cpp` — entry point
- `src/pdf_generator.cpp` — PDF generation logic with libharu
- `include/pdf_generator.h` — PDF generator interface
- `Makefile` — cross-platform (Linux/macOS/Windows)
- `obj/` — build artifacts

## Build

```bash
make
```

## Run

```bash
./app
```

## Dependencies

- libharu (`brew install libharu` on macOS, `libhpdf-dev` on Debian)
- zlib
- C++11 compiler

## Platform notes

| Platform | Setup |
|----------|-------|
| macOS    | `brew install libharu` |
| Linux    | `sudo apt install build-essential libhpdf-dev zlib1g-dev` |
| Windows  | MSYS2/MinGW with libhpdf |

## Make targets

- `make` — build the binary
- `make clean` — remove objects, binary, and generated PDF
