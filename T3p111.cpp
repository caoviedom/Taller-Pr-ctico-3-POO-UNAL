#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <limits> // Para std::numeric_limits
#include <sstream> // Para std::stringstream

// --- ESTRUCTURAS DE DATOS ---

// Estructura para almacenar los datos de un estudiante
struct Estudiante {
    std::string nombreCompleto;
    int anioNacimiento;
    std::string numeroIdentificacion;
    double promedioAcademico;
    std::string email;

    // Constructor de la estructura Estudiante
    Estudiante(const std::string& nombre, int anio, const std::string& id, double promedio, const std::string& correo)
        : nombreCompleto(nombre), anioNacimiento(anio), numeroIdentificacion(id), promedioAcademico(promedio), email(correo) {}

    // Funcion para formatear la informacion del estudiante para la salida
    std::string toString() const {
        std::stringstream ss;
        ss << "Nombre: " << nombreCompleto
           << " | ID: " << numeroIdentificacion
           << " | Nacimiento: " << anioNacimiento
           << " | Promedio: " << std::fixed << std::setprecision(2) << promedioAcademico
           << " | Email: " << email;
        return ss.str();
    }
};

// Estructura para representar un nodo de la lista enlazada
struct Nodo {
    Estudiante datos;       // Contiene el objeto Estudiante
    Nodo* siguiente;        // Puntero al siguiente nodo

    // Constructor del nodo
    Nodo(const Estudiante& estudiante) : datos(estudiante), siguiente(nullptr) {}
};

// --- CLASE LISTADOESTUDIANTIL ---

/**
 * @brief Clase ListadoEstudiantil que implementa una lista enlazada simple y sus operaciones.
 */
class ListadoEstudiantil {
private:
    Nodo* cabeza; // Puntero al primer nodo de la lista

public:
    // 1. Constructor: Inicializa la lista vacia
    ListadoEstudiantil() : cabeza(nullptr) {}

    // 2. Destructor: Libera toda la memoria de los nodos
    ~ListadoEstudiantil() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        cabeza = nullptr;
    }

    // 3. Metodo para insertar un nuevo nodo al final
    void insertarAlFinal(const Estudiante& nuevoEstudiante) {
        Nodo* nuevoNodo = new Nodo(nuevoEstudiante);

        if (cabeza == nullptr) {
            cabeza = nuevoNodo;
        } else {
            Nodo* actual = cabeza;
            while (actual->siguiente != nullptr) {
                actual = actual->siguiente;
            }
            actual->siguiente = nuevoNodo;
        }
        std::cout << "[Exito] Estudiante agregado al final de la lista.\n";
    }

    // 4. Metodo para eliminar un nodo por Numero de Identificacion (ID)
    bool eliminarPorID(const std::string& id) {
        if (cabeza == nullptr) return false;

        Nodo* actual = cabeza;
        Nodo* previo = nullptr;

        // Caso 1: El nodo a eliminar es la cabeza
        if (actual != nullptr && actual->datos.numeroIdentificacion == id) {
            cabeza = actual->siguiente;
            delete actual;
            return true;
        }

        // Buscar el nodo en el resto de la lista
        while (actual != nullptr && actual->datos.numeroIdentificacion != id) {
            previo = actual;
            actual = actual->siguiente;
        }

        if (actual == nullptr) return false; // ID no encontrado

        // ID encontrado
        previo->siguiente = actual->siguiente;
        delete actual;
        return true;
    }

    // 5. Metodo para buscar y devolver la posicion por ID
    int buscarPosicionPorID(const std::string& id) const {
        Nodo* actual = cabeza;
        int posicion = 0;

        while (actual != nullptr) {
            if (actual->datos.numeroIdentificacion == id) {
                return posicion;
            }
            actual = actual->siguiente;
            posicion++;
        }
        return -1; // ID no encontrado
    }

    // 6. Metodo para imprimir todos los elementos de la lista en un archivo de texto (.txt)
    void imprimirAArchivo(const std::string& nombreArchivo = "listado_estudiantil_completo.txt") const {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            archivo << "--- Listado Estudiantil Detallado ---\n";
            Nodo* actual = cabeza;
            int indice = 0;
            while (actual != nullptr) {
                archivo << "[" << indice << "]: " << actual->datos.toString() << "\n";
                actual = actual->siguiente;
                indice++;
            }
            archivo.close();
            std::cout << "\n[Exito] Lista impresa en el archivo '" << nombreArchivo << "'.\n";
        } else {
            std::cerr << "\n[Error] No se pudo abrir el archivo para escritura.\n";
        }
    }

    // 7. Sobrecarga del operador de acceso []
    const Estudiante& operator[](int indice) const {
        Nodo* actual = cabeza;
        int contador = 0;

        while (actual != nullptr) {
            if (contador == indice) {
                return actual->datos;
            }
            actual = actual->siguiente;
            contador++;
        }
        // Lanza excepcion si el indice esta fuera de rango
        throw std::out_of_range("Indice fuera de rango en ListadoEstudiantil::operator[]");
    }

    // 8. Metodo para invertir la lista enlazada
    void invertirLista() {
        Nodo* previo = nullptr;
        Nodo* actual = cabeza;
        Nodo* siguiente = nullptr;

        while (actual != nullptr) {
            siguiente = actual->siguiente;
            actual->siguiente = previo;
            previo = actual;
            actual = siguiente;
        }
        cabeza = previo;
        std::cout << "[Exito] La lista enlazada ha sido invertida.\n";
    }

    // Metodo auxiliar para imprimir a consola todos los estudiantes
    void imprimirListaConsola() const {
        std::cout << "\n\n--- CONTENIDO DE LA LISTA ENLAZADA ---\n";
        Nodo* actual = cabeza;
        int indice = 0;
        if (actual == nullptr) {
            std::cout << "La lista esta vacia.\n";
        } else {
            while (actual != nullptr) {
                std::cout << "[" << indice << "]: " << actual->datos.toString() << "\n";
                actual = actual->siguiente;
                indice++;
            }
        }
        std::cout << "--------------------------------------\n";
    }
};

// --- FUNCIONES AUXILIARES PARA EL MENU ---

/**
 * @brief Solicita y valida la entrada de un estudiante por consola.
 * @return Estudiante: La estructura de estudiante recien creada.
 */
Estudiante solicitarDatosEstudiante() {
    std::string nombre, id, email;
    int anio;
    double promedio;

    std::cout << "\n--- INGRESO DE NUEVO ESTUDIANTE ---\n";

    // Nombre Completo
    std::cout << "Nombre Completo: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Limpiar buffer
    std::getline(std::cin, nombre);

    // Numero de Identificacion
    std::cout << "Numero de Identificacion: ";
    std::getline(std::cin, id);

    // Anio de Nacimiento (Validacion de entero)
    std::cout << "Anio de Nacimiento (ej. 2000): ";
    while (!(std::cin >> anio)) {
        std::cout << "[Error] Entrada invalida. Ingrese un numero de anio: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Promedio Academico (Validacion de double)
    std::cout << "Promedio Academico (ej. 4.50, entre 0.0 y 5.0): ";
    while (!(std::cin >> promedio) || promedio < 0.0 || promedio > 5.0) {
        std::cout << "[Error] Entrada invalida. Ingrese un promedio entre 0.0 y 5.0: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Limpiar buffer

    // Email
    std::cout << "Email: ";
    std::getline(std::cin, email);

    std::cout << "-----------------------------------\n";
    return Estudiante(nombre, anio, id, promedio, email);
}

/**
 * @brief Muestra el menu de opciones al usuario.
 */
void mostrarMenu() {
    std::cout << "\n============================================\n";
    std::cout << "  MENU LISTADO ESTUDIANTIL (Lista Enlazada)\n";
    std::cout << "============================================\n";
    std::cout << "1. Insertar un nuevo estudiante al final.\n";
    std::cout << "2. Eliminar estudiante por Numero de Identificacion.\n";
    std::cout << "3. Buscar posicion de estudiante por Numero de Identificacion.\n";
    std::cout << "4. Imprimir todos los elementos a la consola.\n";
    std::cout << "5. Guardar Listado completo en archivo de texto (.txt).\n";
    std::cout << "6. Invertir el orden de la lista enlazada.\n";
    std::cout << "7. Salir del programa.\n";
    std::cout << "--------------------------------------------\n";
    std::cout << "Seleccione una opcion: ";
}

// --- FUNCION PRINCIPAL (MAIN) ---

int main() {
    ListadoEstudiantil lista;
    int opcion;
    std::string idBuscado;
    int pos;

    do {
        mostrarMenu();
        if (!(std::cin >> opcion)) {
            // Manejo de errores de entrada no numerica
            std::cout << "\n[Error] Entrada invalida. Por favor, ingrese un numero del menu.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue; // Volver al inicio del bucle
        }

        switch (opcion) {
            case 1: // Insertar
                lista.insertarAlFinal(solicitarDatosEstudiante());
                break;

            case 2: // Eliminar
                std::cout << "\nIngrese el Numero de Identificacion del estudiante a eliminar: ";
                std::cin >> idBuscado;
                if (lista.eliminarPorID(idBuscado)) {
                    std::cout << "[Exito] Estudiante con ID " << idBuscado << " eliminado exitosamente.\n";
                } else {
                    std::cout << "[Advertencia] No se encontro ningun estudiante con el ID " << idBuscado << ".\n";
                }
                break;

            case 3: // Buscar Posicion
                std::cout << "\nIngrese el Numero de Identificacion del estudiante a buscar: ";
                std::cin >> idBuscado;
                pos = lista.buscarPosicionPorID(idBuscado);
                if (pos != -1) {
                    std::cout << "[Exito] Estudiante encontrado en la Posicion " << pos << ".\n";
                    // Uso del operador de acceso []
                    try {
                        std::cout << "Detalles: " << lista[pos].toString() << "\n";
                    } catch (const std::out_of_range& e) {
                        std::cerr << "[Error] " << e.what() << "\n";
                    }
                } else {
                    std::cout << "[Advertencia] Estudiante con ID " << idBuscado << " no encontrado.\n";
                }
                break;

            case 4: // Imprimir a Consola
                lista.imprimirListaConsola();
                break;

            case 5: // Imprimir a Archivo
                lista.imprimirAArchivo();
                break;

            case 6: // Invertir Lista
                lista.invertirLista();
                break;

            case 7: // Salir
                std::cout << "\nSaliendo del programa. Toda la memoria dinamica sera liberada por el destructor.\n";
                break;

            default:
                std::cout << "\n[Error] Opcion no valida. Intente de nuevo.\n";
                break;
        }
    } while (opcion != 7);

        return 0;
}