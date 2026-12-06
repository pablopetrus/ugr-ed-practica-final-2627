# Práctica Final ED - Compilación completa y pruebas de la parte de Pablo
# Se mantiene el contrato de include/, src/ y build/ acordado por el equipo.
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -g
CPPFLAGS := -Iinclude -MMD -MP
LDFLAGS  :=

SRC_DIR   := src
BUILD_DIR := build
OBJ_DIR   := $(BUILD_DIR)/obj
BIN_DIR   := $(BUILD_DIR)/bin
DOC_DIR   := $(BUILD_DIR)/doc

TARGET := $(BIN_DIR)/matriculas
SRCS   := $(wildcard $(SRC_DIR)/*.cpp)
OBJS   := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS   := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR) $(BIN_DIR) $(DOC_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

# Pruebas aisladas: no dependen de SistemaMatriculas ni del menú sin terminar.
test-modelos: $(BIN_DIR)/test_modelos
	./$(BIN_DIR)/test_modelos

$(BIN_DIR)/test_modelos: tests/test_modelos.cpp src/Estudiante.cpp src/Asignatura.cpp include/Estudiante.h include/Asignatura.h | $(BIN_DIR)
	$(CXX) -Iinclude $(CXXFLAGS) tests/test_modelos.cpp src/Estudiante.cpp src/Asignatura.cpp -o $@

test-datos:
	python3 tests/validar_datos.py

test: test-modelos test-datos

# Ejecutar solo al estar implementado SistemaMatriculas.cpp por Lucas.
test-integracion: $(BIN_DIR)/test_integracion
	./$(BIN_DIR)/test_integracion

$(BIN_DIR)/test_integracion: tests/test_integracion.cpp src/SistemaMatriculas.cpp src/Estudiante.cpp src/Asignatura.cpp include/SistemaMatriculas.h | $(BIN_DIR)
	$(CXX) -Iinclude $(CXXFLAGS) tests/test_integracion.cpp src/SistemaMatriculas.cpp src/Estudiante.cpp src/Asignatura.cpp -o $@

release: CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -DNDEBUG
# `clean` debe terminar antes de iniciar la compilación, también con `make -j`.
release: clean
	$(MAKE) all

doc: | $(DOC_DIR)
	doxygen Doxyfile

clean:
	rm -rf $(BUILD_DIR)

# Crear el TGZ de TODO el grupo solo cuando se hayan unido los otros módulos.
tgz: clean
	cd .. && tar --exclude='practica_final/.git' --exclude='practica_final/.github' --exclude='practica_final/.gitignore' --exclude='practica_final/.DS_Store' -zcvf practicafinal.tgz practica_final

.PHONY: all run test test-modelos test-datos test-integracion release doc clean tgz
-include $(DEPS)
