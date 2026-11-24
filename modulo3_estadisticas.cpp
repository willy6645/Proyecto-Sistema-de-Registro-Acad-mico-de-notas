// =========================================================================
// UNMSM - FISI | Programacion de Computadoras I (2026-II)
// Proyecto: Sistema de Registro Academico de Notas (Grupo 6)
// Modulo 3: Estadisticas y Ordenamiento (Integrante 3)
// Responsable: Roque Santisteban, Juan Alexis (25200119)
// Archivo: modulo3_estadisticas.cpp
// Subprogramas: ordenarCuadroMerito, calcularMaxMinProm,
//               calcularDesvEstandar, mostrarHistograma
// =========================================================================

#include <iostream>
#include <iomanip>
#include <cmath>
#include "estructuras.h"

using namespace std;

// 9. Ordenar Cuadro de Merito (Metodo de Seleccion + Sincronizacion de Matriz)
void ordenarCuadroMerito(Estudiante lista[], double matriz[][MAX_EVAL], int n) {
    int posMax;
    Estudiante auxEst;
    double auxNota;

    for (int i = 0; i < n - 1; i++) {
        posMax = i;
        for (int j = i + 1; j < n; j++) {
            if (lista[j].activo && (!lista[posMax].activo || lista[j].promedio > lista[posMax].promedio)) {
                posMax = j;
            }
        }

        if (posMax != i) {
            // Intercambiar registros de estudiantes
            auxEst = lista[i];
            lista[i] = lista[posMax];
            lista[posMax] = auxEst;

            // Sincronizar las filas correspondientes en la matriz de notas
            for (int k = 0; k < MAX_EVAL; k++) {
                auxNota = matriz[i][k];
                matriz[i][k] = matriz[posMax][k];
                matriz[posMax][k] = auxNota;
            }
        }
    }

    cout << "\n========================================================\n";
    cout << "               CUADRO DE MERITO DE LA SECCION           \n";
    cout << "========================================================\n";
    cout << left << setw(5) << "N°"
         << setw(12) << "CODIGO"
         << setw(30) << "APELLIDOS Y NOMBRES"
         << setw(9) << "PROM"
         << "CONDICION\n";
    cout << "--------------------------------------------------------\n";

    int orden = 1;
    for (int i = 0; i < n; i++) {
        if (lista[i].activo) {
            string nombreCompleto = string(lista[i].apellidos) + ", " + string(lista[i].nombres);
            cout << left << setw(5) << orden
                 << setw(12) << lista[i].codigo
                 << setw(30) << nombreCompleto
                 << fixed << setprecision(2) << setw(9) << lista[i].promedio
                 << lista[i].condicion << "\n";
            orden++;
        }
    }
    if (orden == 1) {
        cout << "No hay estudiantes activos registrados.\n";
    }
    cout << "========================================================\n";
}

// 10. Calcular Maxima, Minima y Promedio General (Paso por Referencia)
void calcularMaxMinProm(Estudiante lista[], int n, double &notaMax, double &notaMin, double &promSeccion) {
    int contActivos = 0;
    double suma = 0.0;

    notaMax = -1.0;
    notaMin = 21.0;

    for (int i = 0; i < n; i++) {
        if (lista[i].activo) {
            if (lista[i].promedio > notaMax) notaMax = lista[i].promedio;
            if (lista[i].promedio < notaMin) notaMin = lista[i].promedio;
            suma += lista[i].promedio;
            contActivos++;
        }
    }

    if (contActivos > 0) {
        promSeccion = suma / contActivos;
    } else {
        notaMax = 0.0;
        notaMin = 0.0;
        promSeccion = 0.0;
    }
}

// 11. Calcular Desviacion Estandar (Aritmetica de Apuntadores)
double calcularDesvEstandar(double *ptrProm, int n, double media) {
    if (n <= 0) return 0.0;

    double sumaCuad = 0.0;
    double dif;

    for (int i = 0; i < n; i++) {
        dif = *(ptrProm + i) - media;
        sumaCuad += dif * dif;
    }

    return sqrt(sumaCuad / n);
}

// 12. Mostrar Histograma de Frecuencias en Consola
void mostrarHistograma(Estudiante lista[], int n) {
    int frec[4] = {0, 0, 0, 0};
    const char* etiquetas[4] = {
        "[ 0 -  5]",
        "( 5 - 10]",
        "(10 - 15]",
        "(15 - 20]"
    };

    for (int i = 0; i < n; i++) {
        if (lista[i].activo) {
            int r;
            if (lista[i].promedio <= 5.0)       r = 0;
            else if (lista[i].promedio <= 10.0) r = 1;
            else if (lista[i].promedio <= 15.0) r = 2;
            else                                r = 3;

            frec[r]++;
        }
    }

    cout << "\n--- HISTOGRAMA DE FRECUENCIAS DE PROMEDIOS ---\n";
    for (int r = 0; r < 4; r++) {
        cout << etiquetas[r] << " | ";
        for (int k = 0; k < frec[r]; k++) {
            cout << "*";
        }
        cout << " (" << frec[r] << ")\n";
    }
    cout << "----------------------------------------------\n";
}