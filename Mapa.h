// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  Mapa.h
//  Descripcion: Mapa de la ciudad. Es una LISTA MULTIPLEMENTE
//               ENLAZADA: cada ubicacion (nodo) conoce a sus
//               vecinos de arriba, abajo, izquierda y derecha.
//               El area de juego es de 9x9 (81 nodos) y por fuera
//               queda rodeada de "edificios" (#) que se dibujan
//               como borde y que el detective no puede atravesar.
// ============================================================
#ifndef MAPA_H
#define MAPA_H

#include <string>
#include "Entidades.h"
using namespace std;

// Nodo de la lista multiplemente enlazada: una ubicacion de la ciudad.
class Ubicacion {
public:
    int fila, columna;       // coordenada del nodo
    Contenido contenido;     // que hay aqui (vacio, callejon, pista, testigo)
    char tipoPista;          // si contenido==PISTA: 'H','C','T','P'
    bool descubierto;        // true si el detective ya visito esta ubicacion
    bool procesado;          // para testigos: true si ya entro a la cola

    // Punteros a los 4 vecinos (la "multiple" liga).
    Ubicacion* arriba;
    Ubicacion* abajo;
    Ubicacion* izquierda;
    Ubicacion* derecha;

    Ubicacion(int f, int c) {
        fila = f; columna = c;
        contenido = VACIO;
        tipoPista = ' ';
        descubierto = false;
        procesado = false;
        arriba = abajo = izquierda = derecha = NULL;
    }
};

class Mapa {
private:
    Ubicacion* inicio;   // nodo (0,0): esquina superior izquierda
    int filas, columnas;
public:
    Mapa(int f = 9, int c = 9);
    ~Mapa();

    void construir();                       // crea y enlaza los 81 nodos
    Ubicacion* getNodo(int f, int c);       // navega hasta la ubicacion (f,c)
    void taparTodo(Ubicacion* posDetective);// vuelve todo a "o" (menos el detective)
    void imprimir(Ubicacion* detective, const string& nombreDet, int puntaje);

    int getFilas() const { return filas; }
    int getColumnas() const { return columnas; }
    Ubicacion* getInicio() { return inicio; }
};

#endif
