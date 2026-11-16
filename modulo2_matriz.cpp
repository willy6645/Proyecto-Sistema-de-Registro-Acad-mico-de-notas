#include <iostream>
#include <cmath>

using namespace std;

const int MAX_EST = 40;
const int MAX_EVAL = 6;

struct Fecha {
    int dia;
    int mes;
    int anio;
};

struct Estudiante {
    char codigo[12];
    char apellidos[40];
    char nombres[40];
    Fecha nacimiento;
    double promedio;
    char condicion[15];
    bool activo;
};

void configurarPesos(double pesos[], int totalEval) {
    double suma;
    do {
        suma = 0.0;
        cout << "\nCONFIGURACION DE PESOS (Debe sumar 1.0)" << endl;
        for (int i = 0; i < totalEval; i++) {
            do {
                cout << "Peso evaluacion " << i << ": ";
                cin >> pesos[i];
            } while (pesos[i] < 0 || pesos[i] > 1);
            suma += pesos[i];
        }
        if (abs(suma - 1.0) > 0.001) {
            cout << "Error: los pesos no suman 1.0" << endl;
        }
    } while (abs(suma - 1.0) > 0.001);
}

bool registrarNotaPuntero(double *ptrMatriz, int filaEst, int colEval, int totalCols, double nota) {
    if (nota < 0.0 || nota > 20.0) {
        return false;
    }
    *(ptrMatriz + (filaEst * totalCols) + colEval) = nota;
    return true;
}

double sumarFilaRecursiva(double *ptrMatriz, double pesos[], int filaEst, int colEval, int totalCols) {
    if (colEval < 0) {
        return 0.0;
    }
    double notaActual = *(ptrMatriz + (filaEst * totalCols) + colEval);
    double pesoActual = pesos[colEval];
    
    return (notaActual * pesoActual) + sumarFilaRecursiva(ptrMatriz, pesos, filaEst, colEval - 1, totalCols);
}

void actualizarPromedios(Estudiante lista[], int n, double *ptrMatriz, double pesos[], double notaMinima) {
    for (int i = 0; i < n; i++) {
        if (lista[i].activo == true) {
            double prom = sumarFilaRecursiva(ptrMatriz, pesos, i, MAX_EVAL - 1, MAX_EVAL);
            lista[i].promedio = prom;
            
            if (prom >= notaMinima) {
                string cond = "APROBADO";
                for(int k=0; k<9; k++) lista[i].condicion[k] = cond[k];
                lista[i].condicion[9] = '\0';
            } else {
                string cond = "DESAPROBADO";
                for(int k=0; k<12; k++) lista[i].condicion[k] = cond[k];
                lista[i].condicion[11] = '\0';
            }
        }
    }
}
