// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  Pila.h
//  Descripcion: Pila (estructura LIFO) implementada a mano con
//               nodos enlazados. Guarda las pistas que el detective
//               va recogiendo. Solo se puede usar la ultima pista
//               recogida (la que esta en la cima).
// ============================================================
#ifndef PILA_H
#define PILA_H

#include <iostream>
#include "Entidades.h"
using namespace std;

// Nodo de la pila: guarda una pista y apunta al siguiente.
class NodoPila {
public:
    Pista dato;
    NodoPila* siguiente;
    NodoPila(Pista p) { dato = p; siguiente = NULL; }
};

class PilaPistas {
private:
    NodoPila* cima;   // apunta al ultimo elemento agregado
    int cantidad;
public:
    PilaPistas() { cima = NULL; cantidad = 0; }

    ~PilaPistas() {
        while (!vacia()) desapilar();
    }

    bool vacia() const { return cima == NULL; }
    int  tamano() const { return cantidad; }

    // Agrega una pista en la cima de la pila.
    void apilar(Pista p) {
        NodoPila* nuevo = new NodoPila(p);
        nuevo->siguiente = cima;
        cima = nuevo;
        cantidad++;
    }

    // Quita y devuelve la pista de la cima.
    // (Se debe llamar solo si la pila NO esta vacia.)
    Pista desapilar() {
        NodoPila* tmp = cima;
        Pista p = tmp->dato;
        cima = cima->siguiente;
        delete tmp;
        cantidad--;
        return p;
    }

    // Devuelve (sin quitar) la pista de la cima.
    Pista tope() const { return cima->dato; }

    // Muestra las pistas de la cima (ultima) hacia el fondo (primera),
    // tal como pide el enunciado al digitar la tecla "T".
    void imprimir() const {
        if (vacia()) {
            cout << "   (Aun no has recogido pistas)\n";
            return;
        }
        NodoPila* actual = cima;
        int i = 0;
        while (actual != NULL) {
            cout << "   ['# " << actual->dato.tipo << " #']";
            if (i == 0)      cout << "   <- ultima (la que se usaria con X)";
            else if (i == 1) cout << "   <- penultima";
            cout << "\n";
            actual = actual->siguiente;
            i++;
        }
    }
};

#endif
