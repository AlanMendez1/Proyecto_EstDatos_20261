// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  main.cpp
//  Descripcion: Programa principal. Muestra el menu, lanza partidas
//               y maneja el ABB historico de puntajes, que se mantiene
//               vivo mientras el programa este abierto.
//
//  Estructuras de datos usadas (todas implementadas a mano):
//    - Lista multiplemente enlazada -> mapa de la ciudad (Mapa.h)
//    - Pila  -> pistas recogidas        (Pila.h)
//    - Cola  -> declaraciones de testigos (Cola.h)
//    - Tabla Hash -> sospechosos        (TablaHash.h)
//    - Arbol Binario de Busqueda -> puntajes historicos (ArbolBST.h)
//
//  Compilacion:
//    g++ -std=c++11 main.cpp Mapa.cpp Juego.cpp -o detective
//  Ejecucion:
//    ./detective        (Linux/Mac)
//    detective.exe      (Windows)
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include "ArbolBST.h"
#include "Juego.h"
using namespace std;

void mostrarMenu() {
    cout << "\n==================== MENU PRINCIPAL ====================\n";
    cout << "  1. Jugar una nueva partida\n";
    cout << "  2. Buscar un detective y ver su mejor puntaje\n";
    cout << "  3. Ver ranking de detectives (del menor al mayor puntaje)\n";
    cout << "  4. Salir\n";
    cout << "=======================================================\n";
    cout << "  Opcion: ";
}

int main() {
    srand((unsigned)time(NULL));   // semilla para los numeros aleatorios

    ArbolPuntajes ranking;         // ABB historico (persiste entre partidas)

    cout << "\n==========================================\n";
    cout << "        EL CASO DEL DETECTIVE\n";
    cout << "   Proyecto de Estructuras de Datos\n";
    cout << "   Autor: Alan Mendez\n";
    cout << "==========================================\n";

    int opcion = 0;
    do {
        mostrarMenu();

        if (!(cin >> opcion)) {
            if (cin.eof()) break;   // se acabo la entrada: salimos del programa
            // El usuario escribio algo que no es un numero: limpiamos la entrada.
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "   Entrada no valida. Escribe un numero del 1 al 4.\n";
            opcion = 0;
            continue;
        }

        if (opcion == 1) {
            cout << "\n   Nombre del detective: ";
            string nombre;
            cin >> nombre;
            Juego partida(&ranking);
            partida.iniciar(nombre);
        }
        else if (opcion == 2) {
            cout << "\n   Nombre del detective a buscar: ";
            string nombre;
            cin >> nombre;
            int puntaje;
            if (ranking.buscar(nombre, puntaje)) {
                cout << "   " << nombre << " si ha jugado antes. Su mejor puntaje es: "
                     << puntaje << " movimientos.\n";
            } else {
                cout << "   " << nombre << " no tiene partidas registradas.\n";
            }
        }
        else if (opcion == 3) {
            cout << "\n   RANKING DE DETECTIVES (mejor puntaje = menos movimientos)\n";
            ranking.mostrarRanking();
        }
        else if (opcion == 4) {
            cout << "\n   Hasta pronto, detective. Caso cerrado.\n";
        }
        else {
            cout << "   Opcion no valida. Elige del 1 al 4.\n";
        }

    } while (opcion != 4);

    return 0;
}
