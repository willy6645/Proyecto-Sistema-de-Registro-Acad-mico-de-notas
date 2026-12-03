#include <iostream>
#include <fstream>
#include <iomanip>
#include "estructuras.h"

using namespace std;

void guardarArchivosBin(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval) {
    ofstream archEst("estudiantes.dat", ios::binary);
    if (!archEst) {
        cout << "Error al crear estudiantes.dat\n";
    } else {
        archEst.write(reinterpret_cast<char*>(&numEst), sizeof(int));
        archEst.write(reinterpret_cast<char*>(listaEst), numEst * sizeof(Estudiante));
        archEst.close();
        cout << "Archivo estudiantes.dat guardado correctamente.\n";
    }

    ofstream archNotas("notas.dat", ios::binary);
    if (!archNotas) {
        cout << "Error al crear notas.dat\n";
    } else {
        archNotas.write(reinterpret_cast<char*>(ptrMatriz), numEst * totalEval * sizeof(double));
        archNotas.close();
        cout << "Archivo notas.dat guardado correctamente.\n";
    }
}

bool respaldarArchivos() {
    ifstream archOrig("estudiantes.dat", ios::binary);
    ofstream archDest("estudiantes.bak", ios::binary);
    if (!archOrig || !archDest) return false;

    archDest << archOrig.rdbuf();
    archOrig.close();
    archDest.close();

    ifstream notasOrig("notas.dat", ios::binary);
    ofstream notasDest("notas.bak", ios::binary);
    if (notasOrig && notasDest) {
        notasDest << notasOrig.rdbuf();
        notasOrig.close();
        notasDest.close();
    }
    return true;
}

// CAMBIO: funciones nuevas. Leen estudiantes y notas guardados para que sigan disponibles
//         al cerrar y volver a abrir el programa.
// CAMBIO: auxiliar que intenta leer un par de archivos (por ejemplo .dat o .bak)
static bool leerParArchivos(const char nombreEst[], const char nombreNotas[],
                            Estudiante listaEst[], int &numEst, double* ptrMatriz, int totalEval) {
    ifstream archEst(nombreEst, ios::binary);
    if (!archEst) return false;

    int cantidad = 0;
    archEst.read(reinterpret_cast<char*>(&cantidad), sizeof(int));
    if (!archEst || cantidad < 0 || cantidad > MAX_EST) return false;

    archEst.read(reinterpret_cast<char*>(listaEst), cantidad * sizeof(Estudiante));
    if (!archEst) return false;
    archEst.close();

    ifstream archNotas(nombreNotas, ios::binary);
    if (archNotas) {
        archNotas.read(reinterpret_cast<char*>(ptrMatriz), cantidad * totalEval * sizeof(double));
        archNotas.close();
    }

    numEst = cantidad;
    return true;
}

bool cargarArchivosBin(Estudiante listaEst[], int &numEst, double* ptrMatriz, int totalEval) {
    // CAMBIO: primero se intenta con los archivos .dat y, si no existen, con las copias .bak
    if (leerParArchivos("estudiantes.dat", "notas.dat", listaEst, numEst, ptrMatriz, totalEval)) return true;
    if (leerParArchivos("estudiantes.bak", "notas.bak", listaEst, numEst, ptrMatriz, totalEval)) return true;
    return false;
}

void exportarActaTexto(Estudiante listaEst[], int numEst) {
    ofstream archActa("acta.txt");
    if (!archActa) {
        cout << "Error al crear acta.txt\n";
        return;
    }
    archActa << "========================================================\n";
    archActa << "              ACTA OFICIAL DE CALIFICACIONES            \n";
    archActa << "========================================================\n";
    archActa << "CODIGO      | APELLIDOS Y NOMBRES           | PROM | COND\n";
    archActa << "--------------------------------------------------------\n";

    for (int i = 0; i < numEst; i++) {
        if (listaEst[i].activo) {
            archActa << listaEst[i].codigo << " | "
                     << listaEst[i].apellidos << " " << listaEst[i].nombres << " | "
                     << fixed << setprecision(2) << listaEst[i].promedio << " | "
                     << listaEst[i].condicion << "\n";
        }
    }
    archActa << "========================================================\n";
    archActa.close();
    cout << "Acta exportada exitosamente a acta.txt\n";
}

void detectarRiesgoAcad(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval) {
    cout << "\n--- ALERTA DE RIESGO ACADEMICO (Tendencia Descendente) ---\n";
    if (totalEval < 3) {
        cout << "No hay suficientes evaluaciones para medir tendencia.\n";
        return;
    }

    bool riesgoDetectado = false;
    for (int i = 0; i < numEst; i++) {
        if (listaEst[i].activo) {
            double nota1 = *(ptrMatriz + (i * totalEval) + (totalEval - 3));
            double nota2 = *(ptrMatriz + (i * totalEval) + (totalEval - 2));
            double nota3 = *(ptrMatriz + (i * totalEval) + (totalEval - 1));

            if (nota1 > nota2 && nota2 > nota3) {
                cout << "CODIGO: " << listaEst[i].codigo << " - " << listaEst[i].apellidos << "\n";
                cout << "  Historial reciente: " << nota1 << " -> " << nota2 << " -> " << nota3 << "\n";
                cout << "  Sugerencia: Citar a tutoria.\n\n";
                riesgoDetectado = true;
            }
        }
    }
    if (!riesgoDetectado) {
        cout << "Ningun estudiante presenta tendencia de riesgo descendente.\n";
    }
}

