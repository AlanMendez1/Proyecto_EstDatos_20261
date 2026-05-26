// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  Entidades.h
//  Descripcion: Definiciones basicas que se usan en todo el juego
//               (tipos de contenido de una ubicacion, la clase Pista
//                y la clase Sospechoso).
// ============================================================
#ifndef ENTIDADES_H
#define ENTIDADES_H

#include <string>
#include <vector>
using namespace std;

// Lo que puede haber en una ubicacion (un nodo) del mapa de la ciudad.
enum Contenido {
    VACIO,     // calle abierta (al descubrirla se muestra como " ")
    CALLEJON,  // callejon cerrado, no se puede pasar  -> "|"
    PISTA,     // hay una pista oculta para el usuario
    TESTIGO    // hay un testigo -> "W"
};

// ------------------------------------------------------------
// Clase Pista: una pista que el detective puede recoger.
// El tipo es una sola letra: 'H','C','T','P'
// ------------------------------------------------------------
class Pista {
public:
    char tipo;

    Pista() { tipo = 'H'; }
    Pista(char t) { tipo = t; }

    // Devuelve el nombre legible de la pista segun su tipo.
    string nombre() const {
        if (tipo == 'H') return "Huella";
        if (tipo == 'C') return "Coartada";
        if (tipo == 'T') return "Testimonio";
        if (tipo == 'P') return "Prueba forense";
        return "Desconocida";
    }
};

// ------------------------------------------------------------
// Clase Sospechoso: tiene un nombre y una lista de atributos
// (por ejemplo: "alto", "cabello rojo", "zurdo", etc.).
// ------------------------------------------------------------
class Sospechoso {
public:
    string nombre;
    vector<string> atributos;   // lista de atributos del sospechoso

    Sospechoso() {}
    Sospechoso(string n) { nombre = n; }

    // Indica si el sospechoso posee un atributo dado.
    bool tieneAtributo(const string& a) const {
        for (size_t i = 0; i < atributos.size(); i++) {
            if (atributos[i] == a) return true;
        }
        return false;
    }
};

#endif
