# ============================================================
#  Proyecto: El Caso del Detective
#  Curso:    Estructuras de Datos
#  Autor:    Alan Mendez
#  Archivo:  Makefile
#  Uso:
#     make        -> compila el proyecto y genera el ejecutable
#     make run    -> compila (si hace falta) y ejecuta el juego
#     make clean  -> borra el ejecutable y los archivos .o
# ============================================================

# Compilador y opciones
CXX      = g++
CXXFLAGS = -std=c++11 -Wall

# Nombre del ejecutable
EJECUTABLE = detective

# Archivos fuente (.cpp) y objetos (.o)
FUENTES = main.cpp Mapa.cpp Juego.cpp
OBJETOS = $(FUENTES:.cpp=.o)

# Regla principal: construir el ejecutable a partir de los .o
$(EJECUTABLE): $(OBJETOS)
	$(CXX) $(CXXFLAGS) $(OBJETOS) -o $(EJECUTABLE)

# Cómo crear cada .o a partir de su .cpp
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compilar y ejecutar el juego
run: $(EJECUTABLE)
	./$(EJECUTABLE)

# Limpiar archivos generados
clean:
	rm -f $(OBJETOS) $(EJECUTABLE)

# Estas reglas no representan archivos
.PHONY: run clean
