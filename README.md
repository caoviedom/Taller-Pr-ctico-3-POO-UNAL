# Trabajo Práctico No. 3 - Estructuras Dinámicas en C++

## Información del proyecto

**Asignatura:** Programación Avanzada  
**Grupo:** Carlos Alberto Oviedo Machado, Luiyi David Brito Palmezano e Ismael David Perze Cudris
**Profesor:** M.Sc. Mauro Baquero-Suárez  
**Programa:** Ingeniería Mecatrónica  
**Universidad:** Universidad Nacional de Colombia – Sede de La Paz  
**Trabajo:** Taller 3 – Estructuras dinámicas en C++ (listas enlazadas)

Este repositorio contiene la resolución completa del Trabajo Práctico No. 3 de la asignatura Programación Avanzada del programa de Ingeniería Mecatrónica de la Universidad Nacional de Colombia, sede de La Paz, correspondiente al tema de estructuras dinámicas (listas enlazadas) en C++.

El taller está compuesto por tres puntos, cada uno orientado a un tipo de problema diferente:

1. Gestión de estudiantes mediante una lista enlazada simple.
2. Procesamiento de una señal electrocardiográfica (ECG) mediante una lista enlazada doble y filtrado digital.
3. Juego de dominó que registra el historial de jugadas usando una lista enlazada dinámica.

---

## Estructura del repositorio

TP_03/
├── README.md # Este archivo
├── TP_03.pdf # Enunciado oficial del taller
├── T3p111.cpp # Punto 1: ListadoEstudiantil
├── senalEGC.cpp # Punto 2: Procesamiento ECG
├── ECG.txt # Datos de entrada ECG
├── T3p3.cpp # Punto 3: Juego de dominó
├── listado_estudiantil_completo.txt # Salida punto 1
├── ECG_procesado.txt # Salida punto 2
└── historial_domino.txt # Salida punto 3

text

---

## Punto 1: Sistema de Gestión Estudiantil (25%)

### Enunciado

Diseñar una clase `ListadoEstudiantil` que implemente una lista enlazada simple para almacenar información de estudiantes: nombre completo, año de nacimiento, número de identificación, promedio académico y correo electrónico.

**Requisitos:**
- Constructor que inicialice la lista vacía
- Insertar nodo al final
- Eliminar nodo por ID
- Buscar y devolver posición
- Imprimir en archivo .txt
- Destructor para liberar memoria
- Sobrecarga del operador []
- Método para invertir la lista

### Implementación

**Archivo:** `T3p111.cpp`

**Estructuras:**
struct Estudiante {
std::string nombreCompleto;
int anioNacimiento;
std::string numeroIdentificacion;
double promedioAcademico;
std::string email;
};

struct Nodo {
Estudiante datos;
Nodo* siguiente;
};

class ListadoEstudiantil {
private:
Nodo* cabeza;
public:
// Métodos requeridos...
};

text

### Resolución de cada requisito

**1. Constructor:** Inicializa `cabeza` en `nullptr`, creando lista vacía.

**2. Insertar al final:** Reserva memoria con `new`, recorre hasta el último nodo y enlaza el nuevo.

**3. Eliminar por ID:** Maneja caso especial de cabeza, luego usa dos punteros (previo y actual) para reconectar la lista saltando el nodo a eliminar. Libera memoria con `delete`.

**4. Buscar posición:** Recorre secuencialmente con contador, retorna posición si encuentra el ID o -1 si no existe.

**5. Imprimir a
no lo extiendas tanto tampoco, con que menciones lo importante y la funcion correspondiente basta, un ejemplo de salida por codigo, las formas de ejecutar y eso, dame codigo para el readme, solo copiar y pegar
text
# Trabajo Práctico No. 3 - Estructuras Dinámicas en C++

**Asignatura:** Programación Avanzada  
**Profesor:** M.Sc. Mauro Baquero-Suárez  
**Programa:** Ingeniería Mecatrónica  
**Universidad:** Universidad Nacional de Colombia - Sede de La Paz

## Descripción

Resolución completa del Taller 3 sobre estructuras dinámicas (listas enlazadas) en C++. El taller consta de tres puntos:

1. **Sistema de Gestión Estudiantil (25%)** - Lista enlazada simple
2. **Procesamiento de Señales ECG (50%)** - Lista enlazada doble
3. **Juego de Dominó con Historial (25%)** - Lista enlazada para registro de movimientos

---

text

---

## Punto 1: Sistema de Gestión Estudiantil

### Descripción

Implementa una clase `ListadoEstudiantil` con lista enlazada simple que gestiona información de estudiantes.

### Funcionalidades implementadas

- `ListadoEstudiantil()`: Constructor que inicializa lista vacía
- `insertarAlFinal()`: Inserta estudiante al final de la lista
- `eliminarPorID()`: Elimina estudiante por número de identificación
- `buscarPosicionPorID()`: Busca y retorna posición del estudiante
- `imprimirAArchivo()`: Guarda listado completo en archivo .txt
- `operator[]`: Sobrecarga para acceso por índice
- `invertirLista()`: Invierte el orden de la lista
- `~ListadoEstudiantil()`: Destructor que libera toda la memoria

### Compilación y ejecución

g++ -o listado T3p111.cpp -std=c++11 -Wall
./listado

text

### Menú interactivo

============================================
MENÚ LISTADO ESTUDIANTIL
Insertar un nuevo estudiante

Eliminar estudiante por ID

Buscar posición por ID

Imprimir en consola

Guardar en archivo .txt

Invertir lista

Salir

text

### Salida generada

Archivo `listado_estudiantil_completo.txt`:

=== Listado Estudiantil Detallado ===

Nombre: Juan Pérez
ID: 1001234567
Nacimiento: 2000
Promedio: 4.50
Email: juan.perez@unal.edu.co
text

---

## Punto 2: Procesamiento de Señales ECG

### Descripción

Clase `SeñalECG` que procesa señales electrocardiográficas usando lista enlazada doble (implementada con `std::vector<std::pair<double,double>>`).

### Funcionalidades implementadas

- `cargarSeñal()`: Lee archivo ECG.txt (formato: valor,tiempo)
- `aplicarFiltroPasaBajas()`: Filtro digital mediante ecuación en diferencias (media móvil de 7 muestras)
- `detectarPicos()`: Detecta complejos QRS usando máximos locales y umbral
- `calcularFrecuenciaCardiaca()`: Calcula BPM basado en intervalos R-R
- `imprimirSeñales()`: Exporta señal original y filtrada a CSV
- `limpiarMemoria()`: Libera memoria dinámica

### Compilación y ejecución

g++ -o procesarECG senalEGC.cpp -std=c++11 -Wall
./procesarECG

text

**Nota:** El archivo `ECG.txt` debe estar en el mismo directorio.

### Características del archivo ECG.txt

- 600 muestras (0.000s - 2.995s)
- Frecuencia de muestreo: 200 Hz
- Formato: `value,time` (primera línea es encabezado)

### Salida del programa

=== SISTEMA DE PROCESAMIENTO DE SEÑALES ECG ===

✓ Señal cargada: 600 muestras (0.000s - 2.995s)
✓ Filtro pasa bajas aplicado (ventana=7)
✓ Picos detectados: 4 (umbral=80.0 mV)
✓ Frecuencia cardíaca: 75.00 bpm
✓ Señales guardadas en ECG_procesado.txt

text

### Archivo generado: ECG_procesado.txt

Tiempo(s),Amplitud_Original(mV),Amplitud_Filtrada(mV),Pico
0.000,4.001,5.234,
0.005,7.391,6.123,
0.230,99.311,102.456,PICO
...

text

### Ecuación del filtro

Filtro de media móvil (FIR pasa-bajas):

$$y[n] = \frac{1}{7} \sum_{k=-3}^{3} x[n+k]$$

---

## Punto 3: Juego de Dominó con Historial

### Descripción

Juego de dominó que usa lista enlazada dinámica para registrar el historial completo de movimientos.

### Funcionalidades implementadas

- `registrarMovimiento()`: Agrega movimiento a lista enlazada
- `imprimirHistorial()`: Exporta historial completo a archivo .txt
- Lógica completa del juego de dominó (28 fichas, 2 jugadores)
- Validación de jugadas según reglas del dominó
- Detección de ganador

### Compilación y ejecución

g++ -o domino T3p3.cpp -std=c++11 -Wall
./domino

text

### Ejemplo de partida

=== JUEGO DE DOMINÓ ===

Repartiendo 7 fichas a cada jugador...

--- Turno de Jugador 1 ---
Tablero: (vacío)
Jugando: [6|4]

--- Turno de Jugador 2 ---
Tablero: [6|4]
Jugando: [4|2]

...

=== FIN DEL JUEGO ===
Ganador: Jugador 1 (sin fichas)
Historial guardado en: historial_domino.txt

text

### Archivo generado: historial_domino.txt

========================================
HISTORIAL COMPLETO DE JUEGO
Movimiento #1:
Jugador: Jugador 1
Ficha jugada: [6|4]
Estado del tablero: [6|4]
Movimiento #2:
Jugador: Jugador 2
Ficha jugada: [4|2]
Estado del tablero: [6|4]-[4|2]
...

========================================
Ganador: Jugador 1
Total de movimientos: 15
text

---

## Compilación de todos los programas

### Individual

***********g++ -o listado T3p111.cpp -std=c++11 -Wall
***********g++ -o procesarECG senalEGC.cpp -std=c++11 -Wall
***********g++ -o domino T3p3.cpp -std=c++11 -Wall

text

### Con Makefile

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

all: listado procesarECG domino

listado: T3p111.cpp
$(CXX) $(CXXFLAGS) -o listado T3p111.cpp

procesarECG: senalEGC.cpp
$(CXX) $(CXXFLAGS) -o procesarECG senalEGC.cpp

domino: T3p3.cpp
$(CXX) $(CXXFLAGS) -o domino T3p3.cpp

clean:
rm -f listado procesarECG domino *.txt

text

Luego ejecutar:

make all # Compila todo
make clean # Limpia ejecutables y archivos de salida

text

---

## Requisitos

- **Compilador:** GCC/G++ 7.0+, Clang 5.0+, o MSVC 19.0+
- **Estándar:** C++11 o superior
- **Sistema operativo:** Linux, macOS, Windows

---

## Archivos de salida

| Archivo | Descripción |
|---------|-------------|
| `listado_estudiantil_completo.txt` | Listado completo de estudiantes |
| `ECG_procesado.txt` | Señal ECG original, filtrada y picos detectados (CSV) |
| `historial_domino.txt` | Historial cronológico de la partida de dominó |

---

## Conceptos implementados

### Estructuras dinámicas
- Lista enlazada simple (Punto 1)
- Lista enlazada doble (Punto 2)
- Gestión de memoria dinámica con `new` y `delete`

### Algoritmos
- Inserción/eliminación en listas enlazadas
- Inversión de lista enlazada (O(n), espacio O(1))
- Filtro digital FIR pasa-bajas (media móvil)
- Detección de picos (máximos locales con umbral)
- Cálculo de frecuencia cardíaca (intervalos R-R)

### Buenas prácticas
- Destructor que libera toda la memoria
- Validación de entrada de usuario
- Manejo de errores (archivos, índices fuera de rango)
- Sobrecarga de operadores
- RAII (Resource Acquisition Is Initialization)

---

## Autor

Estudiante de Ingeniería Mecatrónica  
Universidad Nacional de Colombia - Sede de La Paz  
Programación Avanzada - 2025

---

## Referencias

- Cormen, T. H., et al. (2009). *Introduction to Algorithms*. MIT Press.
- Weiss, M. A. (2013). *Data Structures and Algorithm Analysis in C++*. Pearson.
- Pan, J., & Tompkins, W. J. (1985). *A Real-Time QRS Detection Algorithm*. IEEE Trans. Biomed. Eng.
