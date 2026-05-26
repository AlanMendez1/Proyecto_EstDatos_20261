// ============================================================
//  Proyecto: El Caso del Detective
//  Curso:    Estructuras de Datos
//  Autor:    Alan Mendez
//  Archivo:  Juego.cpp
//  Descripcion: Implementacion de la logica del juego.
// ============================================================
#include "Juego.h"
#include <iostream>
#include <cstdlib>   // rand()
#include <cctype>    // toupper()
using namespace std;

// ------------------------------------------------------------
// Funcion auxiliar (local a este archivo) para crear un sospechoso
// con su nombre y sus 6 atributos.
// ------------------------------------------------------------
static Sospechoso crearSosp(string n, string a1, string a2, string a3,
                                       string a4, string a5, string a6) {
    Sospechoso s(n);
    s.atributos.push_back(a1);
    s.atributos.push_back(a2);
    s.atributos.push_back(a3);
    s.atributos.push_back(a4);
    s.atributos.push_back(a5);
    s.atributos.push_back(a6);
    return s;
}

// Devuelve un tipo de pista al azar: 'H','C','T' o 'P'.
static char tipoPistaAleatorio() {
    int r = rand() % 4;
    if (r == 0) return 'H';
    if (r == 1) return 'C';
    if (r == 2) return 'T';
    return 'P';
}

// ------------------------------------------------------------
Juego::Juego(ArbolPuntajes* abb) : mapa(9, 9) {
    ranking = abb;
    puntaje = 0;
    posDetective = NULL;
    culpable = NULL;
    totalPistasMeta = 10;
}

// ------------------------------------------------------------
// Carga 8 sospechosos al azar (de una lista predefinida de 12) en
// la Tabla Hash y elige a uno como culpable.
// ------------------------------------------------------------
void Juego::cargarSospechosos() {
    // Lista predefinida de 12 sospechosos (todos con atributos distintos).
    // Atributos: sexo, estatura, cabello, piel, mano, complexion.
    vector<Sospechoso> pool;
    pool.push_back(crearSosp("Carlos",   "hombre","alto","cabello negro","piel morena","zurdo","corpulento"));
    pool.push_back(crearSosp("Diana",    "mujer","bajo","cabello rubio","piel clara","diestro","delgado"));
    pool.push_back(crearSosp("Eduardo",  "hombre","bajo","cabello rojo","piel clara","zurdo","delgado"));
    pool.push_back(crearSosp("Fernanda", "mujer","alto","cabello rojo","piel morena","diestro","delgado"));
    pool.push_back(crearSosp("Gonzalo",  "hombre","alto","cabello canoso","piel clara","diestro","corpulento"));
    pool.push_back(crearSosp("Hilda",    "mujer","bajo","cabello negro","piel morena","zurdo","corpulento"));
    pool.push_back(crearSosp("Ignacio",  "hombre","bajo","cabello rubio","piel morena","diestro","corpulento"));
    pool.push_back(crearSosp("Julia",    "mujer","alto","cabello canoso","piel morena","zurdo","delgado"));
    pool.push_back(crearSosp("Kevin",    "hombre","alto","cabello rubio","piel clara","zurdo","delgado"));
    pool.push_back(crearSosp("Laura",    "mujer","bajo","cabello rojo","piel clara","diestro","corpulento"));
    pool.push_back(crearSosp("Mateo",    "hombre","bajo","cabello canoso","piel clara","zurdo","corpulento"));
    pool.push_back(crearSosp("Natalia",  "mujer","alto","cabello negro","piel clara","diestro","delgado"));

    // Barajamos los indices 0..11 y tomamos los primeros 8.
    vector<int> idx;
    for (int i = 0; i < (int)pool.size(); i++) idx.push_back(i);
    for (int i = (int)idx.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = idx[i]; idx[i] = idx[j]; idx[j] = tmp;
    }

    for (int k = 0; k < 8; k++) {
        sospechosos.insertar(pool[idx[k]]);
    }

    // Elegimos al culpable entre los 8 que quedaron.
    int ic = rand() % 8;
    string nombreCulpable = pool[idx[ic]].nombre;
    culpable = sospechosos.buscar(nombreCulpable);   // puntero dentro de la tabla

    // Preparamos los atributos del culpable para irlos revelando (barajados).
    porRevelar = culpable->atributos;
    for (int i = (int)porRevelar.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        string tmp = porRevelar[i]; porRevelar[i] = porRevelar[j]; porRevelar[j] = tmp;
    }
    reveladas.clear();
}

// Devuelve una ubicacion VACIA al azar (sin pista, testigo, callejon
// ni el detective). Sirve para colocar elementos en el mapa.
Ubicacion* Juego::celdaVaciaAleatoria() {
    Ubicacion* u = NULL;
    int intentos = 0;
    do {
        int f = rand() % mapa.getFilas();
        int c = rand() % mapa.getColumnas();
        u = mapa.getNodo(f, c);
        intentos++;
    } while ((u == NULL || u->contenido != VACIO || u == posDetective) && intentos < 2000);
    return u;
}

// Coloca al azar: 16 callejones, 10 pistas y 5 testigos.
void Juego::colocarElementos() {
    for (int i = 0; i < 16; i++) {
        Ubicacion* u = celdaVaciaAleatoria();
        if (u != NULL) u->contenido = CALLEJON;
    }
    for (int i = 0; i < 10; i++) {
        Ubicacion* u = celdaVaciaAleatoria();
        if (u != NULL) {
            u->contenido = PISTA;
            u->tipoPista = tipoPistaAleatorio();
        }
    }
    for (int i = 0; i < 5; i++) {
        Ubicacion* u = celdaVaciaAleatoria();
        if (u != NULL) u->contenido = TESTIGO;
    }
}

// Coloca al detective en una ubicacion vacia al azar (no sobre pista,
// testigo ni callejon), como pide el enunciado.
void Juego::colocarDetectiveInicial() {
    posDetective = celdaVaciaAleatoria();
    posDetective->descubierto = true;
}

// Revela un atributo del culpable (de los que faltan por revelar).
void Juego::revelarAtributo() {
    if (!porRevelar.empty()) {
        string atributo = porRevelar.back();
        porRevelar.pop_back();
        reveladas.push_back(atributo);
        cout << "   >> Dato revelado del culpable: " << atributo << "\n";
    } else {
        cout << "   >> Ya conoces todos los datos disponibles del culpable.\n";
    }
}

// Si en la ubicacion hay una pista, la recoge (la apila) y revela un dato.
void Juego::recogerSiHayPista(Ubicacion* u) {
    if (u->contenido == PISTA) {
        Pista p(u->tipoPista);
        pistas.apilar(p);
        u->contenido = VACIO;     // la pista ya no esta en el mapa
        u->tipoPista = ' ';
        cout << "\n   *** Has recogido una pista: " << p.nombre()
             << " (" << p.tipo << ") ***\n";
        cout << "   Pistas recogidas: " << pistas.tamano() << " de "
             << totalPistasMeta << "\n";
        revelarAtributo();
    }
}

// Si en la ubicacion hay un testigo (y no se ha procesado), su
// declaracion entra a la cola.
void Juego::procesarSiHayTestigo(Ubicacion* u) {
    if (u->contenido == TESTIGO && !u->procesado) {
        u->procesado = true;
        string decl = "Testigo en la ubicacion (" +
                      to_string(u->fila) + "," + to_string(u->columna) + ")";
        testigos.encolar(decl);
        cout << "\n   *** Encontraste un testigo. Su declaracion entro a la cola. ***\n";
        cout << "   Testigos por interrogar: " << testigos.tamano()
             << "  (usa la tecla I para interrogar)\n";
    }
}

// Mueve al detective segun la direccion (W/A/S/D). Cada movimiento suma 1 punto.
void Juego::mover(char dir) {
    Ubicacion* destino = NULL;
    if (dir == 'W') destino = posDetective->arriba;
    else if (dir == 'S') destino = posDetective->abajo;
    else if (dir == 'A') destino = posDetective->izquierda;
    else if (dir == 'D') destino = posDetective->derecha;

    puntaje++;  // cualquier movimiento cuesta 1 punto

    if (destino == NULL) {
        cout << "\n   Hay un edificio (#): no puedes salir de la ciudad.\n";
        return;
    }
    if (destino->contenido == CALLEJON) {
        destino->descubierto = true;   // se hace visible el callejon
        cout << "\n   Callejon cerrado (|): no hay paso, busca otra ruta.\n";
        return;
    }

    // Movimiento valido.
    posDetective = destino;
    posDetective->descubierto = true;
    recogerSiHayPista(posDetective);
    procesarSiHayTestigo(posDetective);
}

// Muestra la pila de pistas recogidas (tecla T).
void Juego::mostrarPistas() {
    cout << "\n" << nombreDetective << ", mira las pistas que llevas (de la ultima a la primera):\n";
    pistas.imprimir();
}

// Muestra la tabla hash de sospechosos con los atributos del culpable
// revelados hasta el momento (tecla S).
void Juego::mostrarSospechosos() {
    cout << "\n" << nombreDetective
         << ", sospechosos del caso (atributos del culpable revelados hasta ahora):\n";

    // Lista de atributos confirmados del culpable.
    cout << "   Atributos confirmados del culpable: ";
    if (reveladas.empty()) cout << "(ninguno aun)";
    else {
        for (size_t i = 0; i < reveladas.size(); i++) {
            cout << reveladas[i];
            if (i + 1 < reveladas.size()) cout << ", ";
        }
    }
    cout << "\n\n";

    // Por cada sospechoso mostramos cuales de esos atributos revelados tiene.
    vector<Sospechoso*> todos = sospechosos.obtenerTodos();

    // Ordenamos por nombre para que se vea ordenado (seleccion simple).
    for (size_t i = 0; i < todos.size(); i++)
        for (size_t j = i + 1; j < todos.size(); j++)
            if (todos[j]->nombre < todos[i]->nombre) {
                Sospechoso* t = todos[i]; todos[i] = todos[j]; todos[j] = t;
            }

    for (size_t i = 0; i < todos.size(); i++) {
        cout << "   " << todos[i]->nombre << "  | atributos confirmados: ";
        bool alguno = false;
        for (size_t r = 0; r < reveladas.size(); r++) {
            if (todos[i]->tieneAtributo(reveladas[r])) {
                if (alguno) cout << ", ";
                cout << reveladas[r];
                alguno = true;
            }
        }
        if (!alguno) cout << "-";
        cout << "\n";
    }
}

// Interroga al siguiente testigo de la cola (tecla I) -> revela un dato.
void Juego::interrogarTestigo() {
    if (testigos.vacia()) {
        cout << "\n   No hay testigos en la cola por interrogar.\n";
        return;
    }
    string decl = testigos.desencolar();
    cout << "\n   Interrogando al siguiente testigo: " << decl << "\n";
    revelarAtributo();
}

// Elimina n callejones del tablero al azar (beneficio de la Coartada).
void Juego::eliminarCallejones(int n) {
    for (int v = 0; v < n; v++) {
        // 1) contar cuantos callejones quedan
        int total = 0;
        Ubicacion* filaActual = mapa.getInicio();
        while (filaActual != NULL) {
            Ubicacion* actual = filaActual;
            while (actual != NULL) {
                if (actual->contenido == CALLEJON) total++;
                actual = actual->derecha;
            }
            filaActual = filaActual->abajo;
        }
        if (total == 0) break;

        // 2) escoger uno al azar y convertirlo en calle abierta
        int objetivo = rand() % total;
        int cuenta = 0;
        bool eliminado = false;
        filaActual = mapa.getInicio();
        while (filaActual != NULL && !eliminado) {
            Ubicacion* actual = filaActual;
            while (actual != NULL) {
                if (actual->contenido == CALLEJON) {
                    if (cuenta == objetivo) {
                        actual->contenido = VACIO;
                        eliminado = true;
                        break;
                    }
                    cuenta++;
                }
                actual = actual->derecha;
            }
            filaActual = filaActual->abajo;
        }
    }
}

// Lleva al detective a una ubicacion vacia y no descubierta al azar
// (beneficio de la Prueba forense).
void Juego::teletransportarDetective() {
    Ubicacion* u = NULL;
    int intentos = 0;
    do {
        int f = rand() % mapa.getFilas();
        int c = rand() % mapa.getColumnas();
        u = mapa.getNodo(f, c);
        intentos++;
    } while ((u == NULL || u->contenido != VACIO || u->descubierto || u == posDetective)
             && intentos < 2000);

    if (u != NULL) {
        posDetective = u;
        posDetective->descubierto = true;
    }
}

// Coloca de nuevo una pista del tipo dado en una ubicacion vacia al azar.
void Juego::reubicarPista(char tipo) {
    Ubicacion* u = celdaVaciaAleatoria();
    if (u != NULL) {
        u->contenido = PISTA;
        u->tipoPista = tipo;
    }
}

// Usa la pista de la cima de la pila (tecla X). Aplica su beneficio,
// la quita de la pila, la vuelve a esconder en el mapa y tapa el mapa.
void Juego::usarPista() {
    if (pistas.vacia()) {
        cout << "\n   No tienes pistas para usar todavia.\n";
        return;
    }

    Pista p = pistas.tope();
    cout << "\n   Usando la ultima pista recogida: " << p.nombre()
         << " (" << p.tipo << ")\n";

    if (p.tipo == 'H') {
        puntaje = puntaje / 2;
        cout << "   Huella: tu puntaje se reduce a la mitad. Ahora tienes "
             << puntaje << ".\n";
    } else if (p.tipo == 'C') {
        eliminarCallejones(2);
        cout << "   Coartada: se eliminaron 2 callejones cerrados del tablero.\n";
    } else if (p.tipo == 'T') {
        int r = rand() % 2;
        if (r == 0) {
            puntaje = 0;
            cout << "   Testimonio (suerte): tu puntaje se redujo a 0.\n";
        } else {
            puntaje = puntaje * 2;
            cout << "   Testimonio (mala suerte): tu puntaje se multiplico por 2. Ahora tienes "
                 << puntaje << ".\n";
        }
    } else if (p.tipo == 'P') {
        teletransportarDetective();
        cout << "   Prueba forense: el detective se traslado a otra parte del tablero.\n";
    }

    // La pista se gasta: sale de la pila y vuelve a esconderse en el mapa.
    pistas.desapilar();
    reubicarPista(p.tipo);
    mapa.taparTodo(posDetective);   // se vuelve a llenar el mapa con "o"
    cout << "   La pista " << p.nombre() << " volvio al mapa (tendras que buscarla de nuevo).\n";
}

// Fase de acusacion: ocurre cuando se recogen las 10 pistas.
void Juego::faseAcusacion() {
    cout << "\n========================================================\n";
    cout << nombreDetective << ", has recolectado las 10 pistas. Es momento de acusar.\n";
    cout << "========================================================\n";

    // Mostramos los sospechosos (nombres) ordenados.
    vector<Sospechoso*> todos = sospechosos.obtenerTodos();
    for (size_t i = 0; i < todos.size(); i++)
        for (size_t j = i + 1; j < todos.size(); j++)
            if (todos[j]->nombre < todos[i]->nombre) {
                Sospechoso* t = todos[i]; todos[i] = todos[j]; todos[j] = t;
            }

    cout << "Sospechosos disponibles (Tabla Hash):\n   ";
    for (size_t i = 0; i < todos.size(); i++) {
        cout << todos[i]->nombre;
        if (i + 1 < todos.size()) cout << ", ";
    }
    cout << "\n";

    cout << "Atributos confirmados del culpable: ";
    for (size_t i = 0; i < reveladas.size(); i++) {
        cout << reveladas[i];
        if (i + 1 < reveladas.size()) cout << ", ";
    }
    cout << "\n";

    // Pedimos el nombre y lo buscamos en la tabla hash.
    Sospechoso* acusado = NULL;
    while (acusado == NULL) {
        cout << "\n¿A quien acusas? > ";
        string nombre;
        if (!(cin >> nombre)) return;   // fin de entrada

        cout << "   [Tabla Hash] Buscando \"" << nombre << "\" en la cubeta "
             << sospechosos.cubetaDe(nombre) << " (busqueda O(1) promedio)...\n";

        acusado = sospechosos.buscar(nombre);
        if (acusado == NULL) {
            cout << "   Ese nombre no esta en la lista de sospechosos. Intenta de nuevo.\n";
        }
    }

    cout << "\n";
    if (acusado->nombre == culpable->nombre) {
        cout << "   ¡CASO RESUELTO! " << culpable->nombre << " era el/la culpable.\n";
        cout << "   Puntaje final: " << puntaje << " movimientos.\n";
        guardarPuntaje(puntaje);
    } else {
        cout << "   FALLASTE. El/la culpable era " << culpable->nombre << ".\n";
        cout << "   El caso se cierra como fracasado y el puntaje se penaliza al doble.\n";
        puntaje = puntaje * 2;
        cout << "   Puntaje final: " << puntaje << " movimientos.\n";
        guardarPuntaje(puntaje);
    }
}

// Guarda el puntaje del detective en el ABB historico.
void Juego::guardarPuntaje(int puntajeFinal) {
    int anterior;
    bool existia = ranking->buscar(nombreDetective, anterior);
    ranking->insertar(nombreDetective, puntajeFinal);

    cout << "\n   Puntaje guardado en el historico (ABB).\n";
    if (existia) {
        int mejor = (puntajeFinal < anterior) ? puntajeFinal : anterior;
        cout << "   " << nombreDetective << " ya habia jugado (mejor anterior: "
             << anterior << "). Se conserva el mejor: " << mejor << ".\n";
    }
}

void Juego::mostrarAyuda() {
    cout << "\n--- CONTROLES ---\n";
    cout << "  W = arriba   S = abajo   A = izquierda   D = derecha\n";
    cout << "  T = ver pistas recogidas (Pila)\n";
    cout << "  V = ver sospechosos y datos del culpable (Tabla Hash)\n";
    cout << "  I = interrogar al siguiente testigo (Cola)\n";
    cout << "  X = usar la ultima pista recogida\n";
    cout << "  H = ver esta ayuda     Q = abandonar la partida\n";
    cout << "  Objetivo: recoge 10 pistas y acusa al culpable correcto.\n";
    cout << "  Recuerda: menos movimientos = mejor puntaje.\n";
    cout << "  (Nota: el PDF usa 'S' para 'abajo' y tambien para 'ver\n";
    cout << "   sospechosos'; como S ya es un movimiento, la vista de\n";
    cout << "   sospechosos se hace con la tecla V.)\n";
    cout << "-----------------\n";
}

// ------------------------------------------------------------
// Punto de entrada de una partida.
// ------------------------------------------------------------
void Juego::iniciar(const string& nombre) {
    nombreDetective = nombre;
    puntaje = 0;

    mapa.construir();
    cargarSospechosos();
    colocarElementos();
    colocarDetectiveInicial();

    cout << "\n¡Bienvenido detective " << nombreDetective << "!\n";
    cout << "La ciudad esconde 10 pistas. Recogelas y descubre al culpable.\n";
    mostrarAyuda();
    mapa.imprimir(posDetective, nombreDetective, puntaje);

    // Bucle principal: termina cuando se recogen las 10 pistas o se abandona.
    bool abandono = false;
    while (pistas.tamano() < totalPistasMeta && !abandono) {
        cout << "\nMovimiento (W/A/S/D) u opcion (T/V/I/X/H/Q): ";
        string comando;
        if (!(cin >> comando)) { abandono = true; break; }  // fin de entrada
        char c = toupper(comando[0]);

        if (c == 'W' || c == 'A' || c == 'S' || c == 'D') {
            mover(c);
            mapa.imprimir(posDetective, nombreDetective, puntaje);
        } else if (c == 'T') {
            mostrarPistas();
        } else if (c == 'V') {
            mostrarSospechosos();
        } else if (c == 'I') {
            interrogarTestigo();
        } else if (c == 'X') {
            usarPista();
            mapa.imprimir(posDetective, nombreDetective, puntaje);
        } else if (c == 'H') {
            mostrarAyuda();
        } else if (c == 'Q') {
            cout << "\n   Abandonaste la partida. No se guarda puntaje.\n";
            abandono = true;
        } else {
            cout << "\n   Comando no valido. Pulsa H para ver la ayuda.\n";
        }
    }

    if (!abandono) {
        faseAcusacion();
    }
}
