#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

// Estructura para almacenar un par de datos (valor, tiempo)
struct DatoECG {
    double valor;
    double tiempo;
    
    DatoECG(double v = 0.0, double t = 0.0) : valor(v), tiempo(t) {}
};

// Clase SenalECG
class SenalECG {
private:
    vector<DatoECG> senalOriginal;
    vector<DatoECG> senalFiltrada;
    vector<double> picosDetectados; // Almacena los tiempos donde se detectaron picos
    
public:
    // Constructor: inicializa una lista vacía
    SenalECG() {
        senalOriginal.clear();
        senalFiltrada.clear();
        picosDetectados.clear();
    }
    
    // Destructor: libera información asignada dinámicamente
    ~SenalECG() {
        senalOriginal.clear();
        senalFiltrada.clear();
        picosDetectados.clear();
    }
    
    // Método para cargar la señal desde el archivo de texto
    bool cargarSenal(const string& nombreArchivo) {
        ifstream archivo(nombreArchivo);
        
        if (!archivo.is_open()) {
            cerr << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
            return false;
        }
        
        string linea;
        // Saltar la primera línea (encabezado)
        getline(archivo, linea);
        
        // Leer los datos línea por línea
        while (getline(archivo, linea)) {
            stringstream ss(linea);
            string valorStr, tiempoStr;
            
            // Separar por coma
            if (getline(ss, valorStr, ',') && getline(ss, tiempoStr, ',')) {
                double valor = stod(valorStr);
                double tiempo = stod(tiempoStr);
                senalOriginal.push_back(DatoECG(valor, tiempo));
            }
        }
        
        archivo.close();
        cout << "Señal cargada exitosamente. Total de muestras: " << senalOriginal.size() << endl;
        return true;
    }
    
    // Filtro digital pasa bajos basado en ecuaciones en diferencias
    // Filtro promediador móvil: y[n] = (x[n] + x[n-1] + x[n-2] + x[n-3] + x[n-4]) / 5
    void aplicarFiltroPasaBajos() {
        if (senalOriginal.empty()) {
            cerr << "Error: No hay señal cargada para filtrar" << endl;
            return;
        }
        
        senalFiltrada.clear();
        const int ventana = 5; // Tamaño de ventana para el filtro
        
        for (size_t i = 0; i < senalOriginal.size(); i++) {
            double suma = 0.0;
            int count = 0;
            
            // Calcular el promedio de los últimos 'ventana' valores
            for (int j = 0; j < ventana && (int)i - j >= 0; j++) {
                suma += senalOriginal[i - j].valor;
                count++;
            }
            
            double valorFiltrado = suma / count;
            senalFiltrada.push_back(DatoECG(valorFiltrado, senalOriginal[i].tiempo));
        }
        
        cout << "Filtro aplicado exitosamente" << endl;
    }
    
    // Método para detectar picos en la señal filtrada
    void detectarPicos() {
        if (senalFiltrada.empty()) {
            cerr << "Error: No hay señal filtrada para detectar picos" << endl;
            return;
        }
        
        picosDetectados.clear();
        
        // Calcular el umbral: 60% del valor máximo de la señal filtrada
        double valorMax = senalFiltrada[0].valor;
        for (size_t i = 1; i < senalFiltrada.size(); i++) {
            if (senalFiltrada[i].valor > valorMax) {
                valorMax = senalFiltrada[i].valor;
            }
        }
        
        double umbral = valorMax * 0.6;
        
        // Detectar picos: un punto es un pico si es mayor que sus vecinos y supera el umbral
        for (size_t i = 1; i < senalFiltrada.size() - 1; i++) {
            if (senalFiltrada[i].valor > umbral &&
                senalFiltrada[i].valor > senalFiltrada[i-1].valor &&
                senalFiltrada[i].valor > senalFiltrada[i+1].valor) {
                
                // Verificar que no haya otro pico muy cercano (mínimo 0.3 segundos de separación)
                bool picoValido = true;
                for (double tiempoPico : picosDetectados) {
                    if (fabs(senalFiltrada[i].tiempo - tiempoPico) < 0.3) {
                        picoValido = false;
                        break;
                    }
                }
                
                if (picoValido) {
                    picosDetectados.push_back(senalFiltrada[i].tiempo);
                }
            }
        }
        
        cout << "Picos detectados: " << picosDetectados.size() << endl;
    }
    
    // Método para imprimir la señal original y filtrada en un archivo de texto
    void imprimirSenales(const string& nombreArchivo) {
        ofstream archivo(nombreArchivo);
        
        if (!archivo.is_open()) {
            cerr << "Error: No se pudo crear el archivo " << nombreArchivo << endl;
            return;
        }
        
        // Escribir encabezado
        archivo << "tiempo,original,filtrada" << endl;
        
        // Escribir datos
        size_t tamano = min(senalOriginal.size(), senalFiltrada.size());
        for (size_t i = 0; i < tamano; i++) {
            archivo << senalOriginal[i].tiempo << ","
                   << senalOriginal[i].valor << ","
                   << senalFiltrada[i].valor << endl;
        }
        
        archivo.close();
        cout << "Señales guardadas en " << nombreArchivo << endl;
    }
    
    // Método para calcular la frecuencia cardíaca promedio basada en los picos detectados
    double calcularFrecuenciaCardiaca() {
        if (picosDetectados.size() < 2) {
            cerr << "Error: Se necesitan al menos 2 picos para calcular la frecuencia" << endl;
            return 0.0;
        }
        
        // Calcular el intervalo promedio entre picos (en segundos)
        double sumaIntervalos = 0.0;
        for (size_t i = 1; i < picosDetectados.size(); i++) {
            sumaIntervalos += (picosDetectados[i] - picosDetectados[i-1]);
        }
        
        double intervaloPromedio = sumaIntervalos / (picosDetectados.size() - 1);
        
        // Convertir a latidos por minuto (BPM)
        double frecuenciaCardiaca = 60.0 / intervaloPromedio;
        
        return frecuenciaCardiaca;
    }
    
    // Método para mostrar información de la señal
    void mostrarInformacion() {
        cout << "\n===== INFORMACIÓN DE LA SEÑAL ECG =====" << endl;
        cout << "Muestras originales: " << senalOriginal.size() << endl;
        cout << "Muestras filtradas: " << senalFiltrada.size() << endl;
        cout << "Picos detectados: " << picosDetectados.size() << endl;
        
        if (!picosDetectados.empty()) {
            cout << "\nTiempos de los picos detectados:" << endl;
            for (size_t i = 0; i < picosDetectados.size(); i++) {
                cout << "  Pico " << (i+1) << ": " << picosDetectados[i] << " s" << endl;
            }
        }
        
        double frecuencia = calcularFrecuenciaCardiaca();
        if (frecuencia > 0) {
            cout << "\nFrecuencia cardíaca promedio: " << frecuencia << " BPM" << endl;
        }
        cout << "========================================\n" << endl;
    }
};

// Función principal
int main() {
    cout << "===== PROCESAMIENTO DE SEÑAL ECG =====" << endl;
    
    // Crear objeto de la clase SenalECG
    SenalECG ecg;
    
    // Cargar la señal desde el archivo
    if (!ecg.cargarSenal("ECG.txt")) {
        return 1;
    }
    
    // Aplicar el filtro pasa bajos
    ecg.aplicarFiltroPasaBajos();
    
    // Detectar picos en la señal filtrada
    ecg.detectarPicos();
    
    // Imprimir señales en un archivo
    ecg.imprimirSenales("ECG_filtrada.txt");
    
    // Mostrar información de la señal
    ecg.mostrarInformacion();
    
    cout << "Procesamiento completado exitosamente" << endl;
    
    return 0;
}
