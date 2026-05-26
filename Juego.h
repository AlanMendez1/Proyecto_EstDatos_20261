// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  Juego.h
//  Descripcion: Clase Juego. Es la que junta todas las estructuras
//               (mapa, pila, cola, tabla hash y ABB) y controla el
//               desarrollo de una partida.
// ============================================================
#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <vector>
#include "Mapa.h"
#include "Pila.h"
#include "Cola.h"
#include "TablaHash.h"
#include "ArbolBST.h"
#include "Entidades.h"
using namespace std;

class Juego {
private:
    Mapa mapa;                 // mapa de la ciudad (lista multiplemente enlazada)
    PilaPistas pistas;         // pistas recogidas (Pila / LIFO)
    ColaTestigos testigos;     // declaraciones por procesar (Cola / FIFO)
    TablaHash sospechosos;     // sospechosos del caso (Tabla Hash)
    ArbolPuntajes* ranking;    // ABB historico (vive en main, persiste entre partidas)

    string nombreDetective;
    int puntaje;
    Ubicacion* posDetective;   // donde esta el detective ahora mismo

    Sospechoso* culpable;          // sospechoso culpable (elegido al azar)
    vector<string> porRevelar;     // atributos del culpable aun no revelados
    vector<string> reveladas;      // atributos del culpable ya revelados

    int totalPistasMeta;           // pistas necesarias para acusar (10)

    // ---- metodos auxiliares ----
    void cargarSospechosos();
    void colocarElementos();
    Ubicacion* celdaVaciaAleatoria();
    void colocarDetectiveInicial();
    void revelarAtributo();
    void recogerSiHayPista(Ubicacion* u);
    void procesarSiHayTestigo(Ubicacion* u);
    void mover(char dir);
    void usarPista();
    void mostrarPistas();
    void mostrarSospechosos();
    void interrogarTestigo();
    void eliminarCallejones(int n);
    void teletransportarDetective();
    void reubicarPista(char tipo);
    void faseAcusacion();
    void guardarPuntaje(int puntajeFinal);
    void mostrarAyuda();
public:
    Juego(ArbolPuntajes* abb);
    void iniciar(const string& nombre);
};

#endif
