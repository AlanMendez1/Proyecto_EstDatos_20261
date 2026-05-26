// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  ArbolBST.h
//  Descripcion: Arbol Binario de Busqueda (ABB) implementado a mano.
//               Guarda el "score historico" de los detectives.
//               - El arbol esta ordenado por el NOMBRE del detective,
//                 lo que permite buscar rapido si alguien ya jugo.
//               - Para cada detective se conserva su MEJOR puntaje
//                 (el menor, porque menos movimientos = mejor).
//               - El ranking del menor al mayor puntaje se arma
//                 recorriendo el arbol y ordenando por puntaje.
// ============================================================
#ifndef ARBOLBST_H
#define ARBOLBST_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Nodo del ABB: nombre del detective y su mejor puntaje.
class NodoABB {
public:
    string nombre;
    int mejorPuntaje;
    NodoABB* izq;
    NodoABB* der;
    NodoABB(string n, int p) {
        nombre = n; mejorPuntaje = p; izq = NULL; der = NULL;
    }
};

class ArbolPuntajes {
private:
    NodoABB* raiz;

    // Insercion recursiva ordenada por nombre.
    NodoABB* insertarRec(NodoABB* nodo, string nombre, int puntaje) {
        if (nodo == NULL) return new NodoABB(nombre, puntaje);

        if (nombre < nodo->nombre) {
            nodo->izq = insertarRec(nodo->izq, nombre, puntaje);
        } else if (nombre > nodo->nombre) {
            nodo->der = insertarRec(nodo->der, nombre, puntaje);
        } else {
            // El detective ya existe: conservamos el MEJOR (menor) puntaje.
            if (puntaje < nodo->mejorPuntaje) nodo->mejorPuntaje = puntaje;
        }
        return nodo;
    }

    // Busqueda recursiva por nombre.
    NodoABB* buscarRec(NodoABB* nodo, const string& nombre) const {
        if (nodo == NULL) return NULL;
        if (nombre == nodo->nombre) return nodo;
        if (nombre < nodo->nombre) return buscarRec(nodo->izq, nombre);
        return buscarRec(nodo->der, nombre);
    }

    // Recorrido en orden: mete todos los nodos en un vector.
    void inordenRec(NodoABB* nodo, vector<NodoABB*>& v) const {
        if (nodo == NULL) return;
        inordenRec(nodo->izq, v);
        v.push_back(nodo);
        inordenRec(nodo->der, v);
    }

    // Libera la memoria del arbol (recorrido en post-orden).
    void liberar(NodoABB* nodo) {
        if (nodo == NULL) return;
        liberar(nodo->izq);
        liberar(nodo->der);
        delete nodo;
    }
public:
    ArbolPuntajes() { raiz = NULL; }
    ~ArbolPuntajes() { liberar(raiz); }

    bool vacio() const { return raiz == NULL; }

    // Guarda (o actualiza) el puntaje de un detective.
    void insertar(string nombre, int puntaje) {
        raiz = insertarRec(raiz, nombre, puntaje);
    }

    // Busca un detective. Si existe, deja su mejor puntaje en
    // "puntajeSalida" y devuelve true.
    bool buscar(const string& nombre, int& puntajeSalida) const {
        NodoABB* n = buscarRec(raiz, nombre);
        if (n == NULL) return false;
        puntajeSalida = n->mejorPuntaje;
        return true;
    }

    // Muestra el ranking de detectives del menor al mayor puntaje.
    void mostrarRanking() const {
        vector<NodoABB*> v;
        inordenRec(raiz, v);

        if (v.empty()) {
            cout << "   (Aun no hay detectives con puntaje registrado)\n";
            return;
        }

        // Ordenamos por puntaje ascendente (menor puntaje = mejor).
        // Se usa un ordenamiento sencillo por seleccion.
        for (size_t i = 0; i < v.size(); i++) {
            for (size_t j = i + 1; j < v.size(); j++) {
                if (v[j]->mejorPuntaje < v[i]->mejorPuntaje) {
                    NodoABB* tmp = v[i];
                    v[i] = v[j];
                    v[j] = tmp;
                }
            }
        }

        cout << "   POS   DETECTIVE             MEJOR PUNTAJE\n";
        cout << "   ------------------------------------------\n";
        for (size_t i = 0; i < v.size(); i++) {
            cout << "   " << (i + 1) << ".    " << v[i]->nombre;
            // relleno para alinear un poco
            int espacios = 20 - (int)v[i]->nombre.size();
            for (int e = 0; e < espacios; e++) cout << " ";
            cout << v[i]->mejorPuntaje << " movimientos\n";
        }
    }
};

#endif
