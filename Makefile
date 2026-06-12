# ============================================================================
#  Makefile — Generador de Facturas PDF
#  Compatible con: Linux, macOS, Windows (MSYS2/MinGW)
# ============================================================================
#  Este Makefile compila el proyecto de generación de facturas PDF
#  utilizando la biblioteca libharu (libhpdf) y zlib.
#
#  Objetivos disponibles:
#    make        — Compila el proyecto y genera el binario 'app'
#    make clean  — Elimina archivos objeto, binario y PDF generado
# ============================================================================

# ────────────────────────────────────────────────────────────────────────────
#  Compilador y flags comunes
# ────────────────────────────────────────────────────────────────────────────
# CXX      : Compilador de C++ (g++ por defecto, usar clang++ en macOS)
# CXXFLAGS : Flags de compilación:
#            -std=c++11    : Estándar C++11
#            -Wall -Wextra : Advertencias completas
#            -Iinclude     : Directorio de headers del proyecto
# LDFLAGS  : Flags para el linker (rutas de bibliotecas)
# LDLIBS   : Bibliotecas a enlazar (-lflag)
CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -Iinclude
LDFLAGS  :=
LDLIBS   :=

# ────────────────────────────────────────────────────────────────────────────
#  Directorios del proyecto
# ────────────────────────────────────────────────────────────────────────────
# SRC_DIR  : Código fuente (.cpp)
# OBJ_DIR  : Archivos objeto intermedios (.o)
# INC_DIR  : Archivos de cabecera (.h)
# SRCS     : Lista automática de todos los .cpp en src/
# OBJS     : Lista derivada de .o en obj/ (uno por cada .cpp)
# TARGET   : Nombre del binario de salida
SRC_DIR  := src
OBJ_DIR  := obj
BIN_DIR  := bin
INC_DIR  := include
OUT_DIR  := outputs

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))
TARGET := $(BIN_DIR)/app

# ────────────────────────────────────────────────────────────────────────────
#  Detección del sistema operativo
# ────────────────────────────────────────────────────────────────────────────
# UNAME_S captura la salida de 'uname -s' para identificar la plataforma.
# Las rutas de libharu varían según el SO y el método de instalación.
UNAME_S := $(shell uname -s)

# ─── Linux ──────────────────────────────────────────────────────────────────
# En distribuciones Debian/Ubuntu: sudo apt install libhpdf-dev zlib1g-dev
# Los headers quedan en /usr/local/include, las libs en /usr/local/lib
ifeq ($(UNAME_S),Linux)
	LDFLAGS := -L/usr/local/lib
	LDLIBS  := -lhpdf -lz
	CXXFLAGS += -I/usr/local/include
endif

# ─── macOS (Darwin) ─────────────────────────────────────────────────────────
# Instalación con Homebrew: brew install libharu
# Los headers quedan en /usr/local/opt/libharu/include
# Las libs quedan en /usr/local/opt/libharu/lib
ifeq ($(UNAME_S),Darwin)
	LDFLAGS := -L/usr/local/opt/libharu/lib
	LDLIBS  := -lhpdf -lz
	CXXFLAGS += -I/usr/local/opt/libharu/include
endif

# ─── Windows (MSYS2 / MinGW) ────────────────────────────────────────────────
# MSYS2: pacman -S mingw-w64-x86_64-libharu mingw-w64-x86_64-zlib
# Las rutas dependen del entorno MSYS2/MINGW64 específico.
ifeq ($(UNAME_S),MINGW32_NT-6.1)
	LDLIBS := -lhpdf -lz
endif

ifeq ($(UNAME_S),MINGW64_NT-6.1)
	LDLIBS := -lhpdf -lz
endif

ifeq ($(UNAME_S),MSYS_NT-6.1)
	LDLIBS := -lhpdf -lz
endif

# ────────────────────────────────────────────────────────────────────────────
#  Objetivo por defecto
# ────────────────────────────────────────────────────────────────────────────
# 'all' es el primer objetivo (el que se ejecuta con 'make' sin argumentos).
all: $(TARGET)

# ────────────────────────────────────────────────────────────────────────────
#  Regla de compilación: .cpp -> .o
# ────────────────────────────────────────────────────────────────────────────
# Compila cada archivo fuente en su correspondiente objeto.
#   $< : nombre del archivo .cpp (prerrequisito)
#   $@ : nombre del archivo .o (objetivo)
# La dependencia | $(OBJ_DIR) asegura que el directorio obj/ exista.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(INC_DIR)/*.h | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ────────────────────────────────────────────────────────────────────────────
#  Regla de enlazado: .o -> binario
# ────────────────────────────────────────────────────────────────────────────
# Enlaza todos los objetos en un único binario ejecutable.
#   $^ : todos los archivos .o (prerrequisitos)
#   $@ : nombre del binario de salida
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

# ────────────────────────────────────────────────────────────────────────────
#  Creación del directorio de objetos
# ────────────────────────────────────────────────────────────────────────────
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# ────────────────────────────────────────────────────────────────────────────
#  Limpieza del proyecto
# ────────────────────────────────────────────────────────────────────────────
# Elimina todos los archivos generados durante la compilación:
#   - Objetos en obj/
#   - Binario 'app'
#   - PDF generado en ejecuciones anteriores
clean:
	rm -f $(OBJ_DIR)/*.o $(TARGET) $(BIN_DIR)/app $(OUT_DIR)/*.pdf
	rmdir $(OBJ_DIR) 2>/dev/null || true

# ────────────────────────────────────────────────────────────────────────────
#  Declaración de objetivos phony
# ────────────────────────────────────────────────────────────────────────────
# 'all' y 'clean' no representan archivos reales, sino acciones.
.PHONY: all clean
