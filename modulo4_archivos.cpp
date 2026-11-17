#include <iostream>
#include <fstream>
#include <iomanip>
#include "estructuras.h"

using namespace std;

// 13. Guardar en Archivos Binarios
void guardarArchivosBin(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval) {
    system("mkdir \"C:\\Nueva carpeta\" > nul 2>&1");

    ofstream archEst("C:\\Nueva carpeta\\estudiantes.dat", ios::binary);
    if(!archEst) {
        cout << "Error al crear estudiantes.dat\n";
    } else {
        archEst.write(reinterpret_cast<char*>(&numEst), sizeof(int));
        archEst.write(reinterpret_cast<char*>(listaEst), numEst * sizeof(Estudiante));
        archEst.close();
        cout << "Archivo estudiantes.dat guardado correctamente en C:\\Nueva carpeta.\n";
    }

    ofstream archNotas("C:\\Nueva carpeta\\notas.dat", ios::binary);
    if(!archNotas) {
        cout << "Error al crear notas.dat\n";
    } else {
        archNotas.write(reinterpret_cast<char*>(ptrMatriz), numEst * totalEval * sizeof(double));
        archNotas.close();
        cout << "Archivo notas.dat guardado correctamente en C:\\Nueva carpeta.\n";
    }
}

// 14. Respaldo de Archivos
bool respaldarArchivos() {
    system("mkdir \"C:\\Nueva carpeta\" > nul 2>&1");

    ifstream archOrig("C:\\Nueva carpeta\\estudiantes.dat", ios::binary);
    ofstream archDest("C:\\Nueva carpeta\\estudiantes.bak", ios::binary);
    if(!archOrig || !archDest) return false;
    
    archDest << archOrig.rdbuf(); 
    
    archOrig.close();
    archDest.close();
    
    ifstream notasOrig("C:\\Nueva carpeta\\notas.dat", ios::binary);
    ofstream notasDest("C:\\Nueva carpeta\\notas.bak", ios::binary);
    if(notasOrig && notasDest) {
        notasDest << notasOrig.rdbuf();
        notasOrig.close();
        notasDest.close();
    }
    return true;
}

// 15. Exportar Acta en Texto
void exportarActaTexto(Estudiante listaEst[], int numEst) {
    system("mkdir \"C:\\Nueva carpeta\" > nul 2>&1");

    ofstream archActa("C:\\Nueva carpeta\\acta.txt");
    if(!archActa) {
        cout << "Error al crear acta.txt\n";
        return;
    }
    archActa << "========================================================\n";
    archActa << "              ACTA OFICIAL DE CALIFICACIONES            \n";
    archActa << "========================================================\n";
    archActa << "CÓDIGO      | APELLIDOS Y NOMBRES           | PROM | COND\n";
    archActa << "--------------------------------------------------------\n";
    
    for(int i = 0; i < numEst; i++) {
        if(listaEst[i].activo) {
            archActa << listaEst[i].codigo << " | "
                     << listaEst[i].apellidos << " " << listaEst[i].nombres << " | "
                     << fixed << setprecision(2) << listaEst[i].promedio << " | "
                     << listaEst[i].condicion << "\n";
        }
    }
    archActa << "========================================================\n";
    archActa.close();
    cout << "Acta exportada exitosamente a C:\\Nueva carpeta\\acta.txt\n";
}

// 16. Innovacion - Deteccion de Riesgo Academico
void detectarRiesgoAcad(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval) {
    cout << "\n--- ALERTA DE RIESGO ACADEMICO (Tendencia Descendente) ---\n";
    if(totalEval < 3) {
        cout << "No hay suficientes evaluaciones para medir tendencia.\n";
        return;
    }
    
    bool riesgoDetectado = false;
    for(int i = 0; i < numEst; i++) {
        if(listaEst[i].activo) {
            double nota1 = *(ptrMatriz + (i * totalEval) + (totalEval - 3));
            double nota2 = *(ptrMatriz + (i * totalEval) + (totalEval - 2));
            double nota3 = *(ptrMatriz + (i * totalEval) + (totalEval - 1));
            
            if(nota1 > nota2 && nota2 > nota3) {
                cout << "CÓDIGO: " << listaEst[i].codigo << " - " << listaEst[i].apellidos << "\n";
                cout << "  Historial reciente: " << nota1 << " -> " << nota2 << " -> " << nota3 << "\n";
                cout << "  Sugerencia: Citar a tutoria.\n\n";
                riesgoDetectado = true;
            }
        }
    }
    if(!riesgoDetectado) {
        cout << "Ningun estudiante presenta tendencia de riesgo descendente.\n";
    }
}
