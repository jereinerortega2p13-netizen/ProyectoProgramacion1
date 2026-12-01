// PROYECTO 1: Sistema de asignacion de medicos a areas hospitalarias
// Tema matematico: Matriz identidad
// Filas = medicos, columnas = areas. 1 = asignado, 0 = no asignado.

#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
using namespace std;

const int N = 5;

// Prototipos
void capturarMatriz(int matriz[N][N]);
void mostrarMatriz(const int matriz[N][N]);
bool esIdentidad(const int matriz[N][N]);
void interpretarResultado(const int matriz[N][N], bool identidad);

int main() {
    int asignaciones[N][N];

    cout << "=== ASIGNACION DE MEDICOS A AREAS HOSPITALARIAS ===\n";

    capturarMatriz(asignaciones);
    mostrarMatriz(asignaciones);

    bool identidad = esIdentidad(asignaciones);
    interpretarResultado(asignaciones, identidad);

    return 0;
}

// Procedimiento: pide los datos y solo acepta 0 o 1
void capturarMatriz(int matriz[N][N]) {
    cout << "\nIngrese 1 si el medico esta asignado al area, 0 si no.\n";

    for (int i = 0; i < N; i++) {
        cout << "\n--- Medico " << i + 1 << " ---\n";
        for (int j = 0; j < N; j++) {
            bool valido = false;
            while (!valido) {
                cout << "Area " << j + 1 << ": ";
                if (cin >> matriz[i][j] && (matriz[i][j] == 0 || matriz[i][j] == 1)) {
                    valido = true;
                } else {
                    if (cin.eof()) {
                        cout << "\nEntrada interrumpida.\n";
                        exit(1);
                    }
                    cout << "Dato no valido. Solo se permite 0 o 1.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
        }
    }
}

// Procedimiento: muestra la matriz en forma de tabla
void mostrarMatriz(const int matriz[N][N]) {
    cout << "\n=== MATRIZ DE ASIGNACIONES ===\n";
    cout << setw(10) << " ";
    for (int j = 0; j < N; j++) {
        cout << setw(5) << "A" << j + 1;
    }
    cout << "\n";

    for (int i = 0; i < N; i++) {
        cout << "Medico " << i + 1 << "  ";
        for (int j = 0; j < N; j++) {
            cout << setw(6) << matriz[i][j];
        }
        cout << "\n";
    }
}

// Funcion: devuelve true si la diagonal es 1 y los demas elementos son 0
bool esIdentidad(const int matriz[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j && matriz[i][j] != 1) {
                return false;
            }
            if (i != j && matriz[i][j] != 0) {
                return false;
            }
        }
    }
    return true;
}

// Procedimiento: explica el resultado en el contexto del hospital
void interpretarResultado(const int matriz[N][N], bool identidad) {
    cout << "\n=== RESULTADO ===\n";

    if (identidad) {
        cout << "La matriz SI es una matriz identidad.\n";
        cout << "Cada medico esta asignado unicamente a su area correspondiente\n";
        cout << "(Medico 1 -> Area 1, Medico 2 -> Area 2, ..., Medico 5 -> Area 5).\n";
        return;
    }

    cout << "La matriz NO es una matriz identidad.\n";
    cout << "La distribucion no cumple la correspondencia establecida:\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j && matriz[i][j] == 0) {
                cout << "- Al Medico " << i + 1
                     << " le falta la asignacion a su Area " << j + 1 << ".\n";
            }
            if (i != j && matriz[i][j] == 1) {
                cout << "- El Medico " << i + 1 << " esta en el Area " << j + 1
                     << ", que no le corresponde.\n";
            }
        }
    }
}