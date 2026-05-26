// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  Mapa.cpp
//  Descripcion: Implementacion de la lista multiplemente enlazada
//               que representa el mapa de la ciudad.
// ============================================================
#include "Mapa.h"
#include <iostream>
using namespace std;

Mapa::Mapa(int f, int c) {
    filas = f;
    columnas = c;
    inicio = NULL;
}

// Destructor: recorre fila por fila liberando cada nodo.
Mapa::~Mapa() {
    Ubicacion* filaActual = inicio;
    while (filaActual != NULL) {
        Ubicacion* siguienteFila = filaActual->abajo;
        Ubicacion* actual = filaActual;
        while (actual != NULL) {
            Ubicacion* derecha = actual->derecha;
            delete actual;
            actual = derecha;
        }
        filaActual = siguienteFila;
    }
    inicio = NULL;
}

// Crea los 81 nodos y los enlaza en las 4 direcciones.
void Mapa::construir() {
    Ubicacion* inicioFilaAnterior = NULL;
    Ubicacion* inicioFilaActual = NULL;

    for (int f = 0; f < filas; f++) {
        Ubicacion* anterior = NULL;

        // 1) Crear los nodos de la fila y enlazarlos a izquierda/derecha.
        for (int c = 0; c < columnas; c++) {
            Ubicacion* nuevo = new Ubicacion(f, c);
            if (c == 0) {
                inicioFilaActual = nuevo;
            } else {
                anterior->derecha = nuevo;
                nuevo->izquierda = anterior;
            }
            anterior = nuevo;
        }

        // 2) Enlazar verticalmente (arriba/abajo) con la fila anterior.
        if (inicioFilaAnterior != NULL) {
            Ubicacion* a = inicioFilaAnterior;
            Ubicacion* b = inicioFilaActual;
            while (a != NULL && b != NULL) {
                a->abajo = b;
                b->arriba = a;
                a = a->derecha;
                b = b->derecha;
            }
        }

        if (f == 0) inicio = inicioFilaActual;
        inicioFilaAnterior = inicioFilaActual;
    }
}

// Navega desde el inicio hasta la ubicacion (f,c) usando los enlaces.
Ubicacion* Mapa::getNodo(int f, int c) {
    if (f < 0 || f >= filas || c < 0 || c >= columnas) return NULL;
    Ubicacion* actual = inicio;
    for (int i = 0; i < f; i++) actual = actual->abajo;
    for (int j = 0; j < c; j++) actual = actual->derecha;
    return actual;
}

// Marca todas las ubicaciones como NO descubiertas (vuelven a "o"),
// excepto donde esta parado el detective. Se usa al usar una pista (X).
void Mapa::taparTodo(Ubicacion* posDetective) {
    Ubicacion* filaActual = inicio;
    while (filaActual != NULL) {
        Ubicacion* actual = filaActual;
        while (actual != NULL) {
            if (actual != posDetective) actual->descubierto = false;
            actual = actual->derecha;
        }
        filaActual = filaActual->abajo;
    }
}

// Dibuja el tablero en modo texto, con el borde de edificios "#".
void Mapa::imprimir(Ubicacion* detective, const string& nombreDet, int puntaje) {
    cout << "\n" << nombreDet << ", tu puntaje actual es: " << puntaje << "\n";

    // Borde superior: columnas+2 edificios.
    cout << "#";
    for (int c = 0; c < columnas + 1; c++) cout << " #";
    cout << "\n";

    Ubicacion* filaActual = inicio;
    while (filaActual != NULL) {
        cout << "#";   // borde izquierdo
        Ubicacion* actual = filaActual;
        while (actual != NULL) {
            char ch;
            if (actual == detective) {
                ch = 'D';                         // el detective
            } else if (!actual->descubierto) {
                ch = 'o';                         // sin visitar
            } else {
                if (actual->contenido == CALLEJON)      ch = '|';
                else if (actual->contenido == TESTIGO)  ch = 'W';
                else                                    ch = ' '; // calle abierta
            }
            cout << " " << ch;
            actual = actual->derecha;
        }
        cout << " #\n";  // borde derecho
        filaActual = filaActual->abajo;
    }

    // Borde inferior.
    cout << "#";
    for (int c = 0; c < columnas + 1; c++) cout << " #";
    cout << "\n";
}
