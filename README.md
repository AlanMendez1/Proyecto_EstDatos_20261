# El Caso del Detective

Proyecto final de **Estructuras de Datos** — un juego de consola en C++ donde
asumes el rol de un detective que recorre una ciudad (cuadrícula de 9x9),
recoge 10 pistas ocultas y acusa al culpable correcto.

**Autor:** Alan Mendez

---

## Cómo compilar y ejecutar

El proyecto está en C++ (estándar C++11). Desde la carpeta del proyecto:

```bash
g++ -std=c++11 main.cpp Mapa.cpp Juego.cpp -o detective
```

Ejecutar:

```bash
./detective        # Linux / Mac
detective.exe      # Windows
```

> Solo se compilan los `.cpp` (`main.cpp`, `Mapa.cpp`, `Juego.cpp`).
> Los demás archivos son cabeceras `.h` que se incluyen automáticamente.

---

## Archivos del proyecto

| Archivo        | Qué contiene                                                        |
|----------------|---------------------------------------------------------------------|
| `Entidades.h`  | Clases básicas: `Pista`, `Sospechoso` y el tipo `Contenido`.        |
| `Mapa.h/.cpp`  | **Lista múltiplemente enlazada** = mapa de la ciudad.               |
| `Pila.h`       | **Pila (LIFO)** = pistas recogidas.                                 |
| `Cola.h`       | **Cola (FIFO)** = declaraciones de testigos por procesar.           |
| `TablaHash.h`  | **Tabla Hash** = sospechosos del caso (búsqueda por nombre O(1)).   |
| `ArbolBST.h`   | **Árbol Binario de Búsqueda (ABB)** = puntajes históricos.          |
| `Juego.h/.cpp` | Lógica del juego (junta todas las estructuras).                     |
| `main.cpp`     | Menú principal y manejo del ABB histórico.                          |

Todas las estructuras de datos están **implementadas a mano** (con nodos y
punteros), no se usaron las de la STL para la jugabilidad.

---

## Controles del juego

| Tecla | Acción                                                        |
|-------|---------------------------------------------------------------|
| `W`   | Mover arriba                                                  |
| `S`   | Mover abajo                                                   |
| `A`   | Mover izquierda                                               |
| `D`   | Mover derecha                                                 |
| `T`   | Ver las pistas recogidas (Pila)                               |
| `V`   | Ver los sospechosos y los datos revelados del culpable (Hash) |
| `I`   | Interrogar al siguiente testigo (Cola)                        |
| `X`   | Usar la última pista recogida                                 |
| `H`   | Ver la ayuda                                                  |
| `Q`   | Abandonar la partida                                          |

### Símbolos del tablero

- `#` edificio (borde, no se puede atravesar)
- `o` ubicación sin visitar
- ` ` (espacio) calle abierta ya visitada
- `|` callejón cerrado
- `W` testigo (ya visitado)
- `D` detective

---

## Cómo se cumple cada requisito del enunciado

- **Mapa = lista múltiplemente enlazada (req. 3, 4):** cada `Ubicacion` guarda
  punteros a sus vecinos `arriba`, `abajo`, `izquierda` y `derecha`.
- **Bordes con `#` (req. 5):** se dibujan como marco; moverse hacia afuera
  choca con un "edificio" y no cambia la posición.
- **Detective aleatorio (req. 6):** aparece en una celda vacía al azar (nunca
  sobre pistas, testigos ni callejones).
- **10 pistas de 4 tipos (req. 7):** H, C, T, P, ubicadas al azar. Al juntar 10
  se pasa a la fase de acusación.
- **Pistas a una Pila (req. 8):** al recoger una pista se apila; solo se puede
  usar la de la cima (la última recogida).
- **16 callejones `|` (req. 9):** bloquean el paso y avisan al usuario.
- **Movimiento WASD y reimpresión del tablero (req. 10):** tras cada jugada se
  vuelve a mostrar el tablero.
- **Puntaje (req. 11):** cada movimiento suma 1 punto; menos puntos = mejor.
- **Espacios `o` / ` ` / `|` (req. 12):** al visitar se revela la celda.
- **Tecla T (req. 13):** muestra la pila de pistas.
- **Tecla X y beneficios (req. 14):** Huella → mitad de puntos; Coartada →
  elimina 2 callejones; Testimonio → puntaje a 0 o x2 al azar; Prueba forense →
  teletransporta al detective. Al usar una pista, ésta vuelve al mapa y el
  tablero se vuelve a tapar con `o`.
- **Sospechosos en Tabla Hash (req. 15):** 8 sospechosos elegidos al azar de una
  lista de 12; uno es el culpable. Búsqueda por nombre O(1) promedio.
- **Atributos del culpable (req. 16):** cada pista revela un atributo verídico;
  se ven con la tecla `V`.
- **Testigos `W` en una Cola (req. 17):** 5 testigos; al pasar por ellos su
  declaración entra a la cola; con `I` se interroga y se revela otro atributo.
- **Fase de acusación (req. 18):** se busca el nombre acusado en la Hash; acierto
  = caso resuelto; error = fracaso y puntaje x2.
- **ABB de puntajes (req. 19, 20, 21):** se guarda el puntaje al terminar y se
  conserva el mejor (menor) por detective.
- **Buscar detective (req. 22)** y **ranking del menor al mayor (req. 23):**
  opciones 2 y 3 del menú principal.

---

## Nota sobre la tecla "S"

El enunciado usa la letra **S** para dos cosas distintas: mover hacia abajo
(punto 10) y ver los sospechosos (punto 16). Como WASD necesita la `S` para
bajar, en este proyecto **la vista de sospechosos se hace con la tecla `V`**.
Toda la funcionalidad del punto 16 está implementada; solo cambia la tecla.

## Nota sobre la cantidad de sospechosos

El punto 15 pide **8 sospechosos** y las imágenes de ejemplo muestran 6. Se
siguió el requisito explícito del punto 15: **8 sospechosos**.
