#include <iostream>
#include <cmath>
#include <cstring>
#include "estructuras.h"

using namespace std;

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
    cout << "Pesos configurados correctamente." << endl;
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
                strcpy(lista[i].condicion, "APROBADO");
            } else {
                strcpy(lista[i].condicion, "DESAPROBADO");
            }
        }
    }
}
