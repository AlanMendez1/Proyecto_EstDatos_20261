// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  Cola.h
//  Descripcion: Cola (estructura FIFO) implementada a mano con
//               nodos enlazados. Guarda las declaraciones de los
//               testigos por procesar. Se interrogan en el mismo
//               orden en que el detective los fue encontrando.
// ============================================================
#ifndef COLA_H
#define COLA_H

#include <string>
using namespace std;

// Nodo de la cola: guarda la declaracion de un testigo.
class NodoCola {
public:
    string declaracion;
    NodoCola* siguiente;
    NodoCola(string d) { declaracion = d; siguiente = NULL; }
};

class ColaTestigos {
private:
    NodoCola* frente;  // por aqui se sacan (interrogan) los testigos
    NodoCola* fin;     // por aqui entran los nuevos testigos
    int cantidad;
public:
    ColaTestigos() { frente = NULL; fin = NULL; cantidad = 0; }

    ~ColaTestigos() {
        while (!vacia()) desencolar();
    }

    bool vacia() const { return frente == NULL; }
    int  tamano() const { return cantidad; }

    // Agrega una declaracion al final de la cola.
    void encolar(string d) {
        NodoCola* nuevo = new NodoCola(d);
        if (vacia()) {
            frente = nuevo;
            fin = nuevo;
        } else {
            fin->siguiente = nuevo;
            fin = nuevo;
        }
        cantidad++;
    }

    // Quita y devuelve la declaracion del frente de la cola.
    // (Se debe llamar solo si la cola NO esta vacia.)
    string desencolar() {
        NodoCola* tmp = frente;
        string d = tmp->declaracion;
        frente = frente->siguiente;
        if (frente == NULL) fin = NULL;
        delete tmp;
        cantidad--;
        return d;
    }
};

#endif
