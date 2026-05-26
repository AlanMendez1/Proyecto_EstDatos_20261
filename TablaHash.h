// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  TablaHash.h
//  Descripcion: Tabla Hash implementada a mano con "encadenamiento
//               separado" (cada cubeta es una lista enlazada).
//               Guarda los sospechosos y permite buscarlos por
//               nombre en tiempo O(1) en promedio.
//
//  Nota: el arreglo interno "tabla[]" es la estructura propia del
//        TAD Tabla Hash (las cubetas). El enunciado prohibe usar
//        arreglos/matrices para la JUGABILIDAD (el mapa), no para
//        la implementacion interna de una estructura de datos.
// ============================================================
#ifndef TABLAHASH_H
#define TABLAHASH_H

#include <iostream>
#include <string>
#include <vector>
#include "Entidades.h"
using namespace std;

// Nodo de una cubeta de la tabla hash.
class NodoHash {
public:
    Sospechoso dato;
    NodoHash* siguiente;
    NodoHash(Sospechoso s) { dato = s; siguiente = NULL; }
};

class TablaHash {
private:
    static const int CAP = 13;   // numero primo de cubetas (mas que 8 sospechosos)
    NodoHash* tabla[CAP];        // cada posicion es el inicio de una lista enlazada

    // Funcion hash sencilla: suma de los codigos ASCII del nombre,
    // y se ajusta al rango de cubetas con el operador modulo.
    int hash(const string& nombre) const {
        int suma = 0;
        for (size_t i = 0; i < nombre.size(); i++) {
            suma += (int)nombre[i];
        }
        return suma % CAP;
    }
public:
    TablaHash() {
        for (int i = 0; i < CAP; i++) tabla[i] = NULL;
    }

    ~TablaHash() {
        for (int i = 0; i < CAP; i++) {
            NodoHash* actual = tabla[i];
            while (actual != NULL) {
                NodoHash* tmp = actual;
                actual = actual->siguiente;
                delete tmp;
            }
        }
    }

    // Inserta un sospechoso en la cubeta que le corresponde.
    void insertar(Sospechoso s) {
        int pos = hash(s.nombre);
        NodoHash* nuevo = new NodoHash(s);
        nuevo->siguiente = tabla[pos];   // se inserta al inicio de la lista
        tabla[pos] = nuevo;
    }

    // Busca un sospechoso por nombre. Devuelve un puntero a el o NULL.
    // Es O(1) en promedio: solo recorre la cubeta donde caeria el nombre.
    Sospechoso* buscar(const string& nombre) {
        int pos = hash(nombre);
        NodoHash* actual = tabla[pos];
        while (actual != NULL) {
            if (actual->dato.nombre == nombre) return &actual->dato;
            actual = actual->siguiente;
        }
        return NULL;
    }

    // Devuelve la cubeta en la que cae un nombre (para mostrar en la
    // sustentacion que la busqueda va directo a una posicion).
    int cubetaDe(const string& nombre) const { return hash(nombre); }

    // Devuelve punteros a todos los sospechosos (para poder mostrarlos).
    vector<Sospechoso*> obtenerTodos() {
        vector<Sospechoso*> v;
        for (int i = 0; i < CAP; i++) {
            NodoHash* actual = tabla[i];
            while (actual != NULL) {
                v.push_back(&actual->dato);
                actual = actual->siguiente;
            }
        }
        return v;
    }
};

#endif
