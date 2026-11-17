#include <iostream>
#include <fstream>
#include <iomanip>
#include "estructuras.h"

using namespace std;

// 13. Guardar en Archivos Binarios
void guardarArchivosBin(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval) {
    ofstream archEst("estudiantes.dat", ios::binary);
    if(!archEst) {
        cout << "Error al crear estudiantes.dat\n";
    } else {
        archEst.write(reinterpret_cast<char*>(&numEst), sizeof(int));
        archEst.write(reinterpret_cast<char*>(listaEst), numEst * sizeof(Estudiante));
        archEst.close();
        cout << "Archivo estudiantes.dat guardado correctamente.\n";
    }

    ofstream archNotas("notas.dat", ios::binary);
    if(!archNotas) {
        cout << "Error al crear notas.dat\n";
    } else {
        // Guarda el bloque completo de memoria apuntado por la matriz
        archNotas.write(reinterpret_cast<char*>(ptrMatriz), numEst * totalEval * sizeof(double));
        archNotas.close();
        cout << "Archivo notas.dat guardado correctamente.\n";
    }
}

// 14. Respaldo de Archivos (Operacion bloque a bloque)
bool respaldarArchivos() {
    // Respaldo de estudiantes
    ifstream archOrig("estudiantes.dat", ios::binary);
    ofstream archDest("estudiantes.bak", ios::binary);
    if(!archOrig || !archDest) return false;
    
    archDest << archOrig.rdbuf(); // Copia eficiente de todo el buffer
    
    archOrig.close();
    archDest.close();
    
    // Respaldo de notas
    ifstream notasOrig("notas.dat", ios::binary);
    ofstream notasDest("notas.bak", ios::binary);
    if(notasOrig && notasDest) {
        notasDest << notasOrig.rdbuf();
        notasOrig.close();
        notasDest.close();
    }
    return true;
}

// 15. Exportar Acta en Texto
void exportarActaTexto(Estudiante listaEst[], int numEst) {
    ofstream archActa("acta.txt");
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
    cout << "Acta exportada exitosamente a acta.txt\n";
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
            // Aritmetica de apuntadores para extraer las ultimas 3 evaluaciones
            double nota1 = *(ptrMatriz + (i * totalEval) + (totalEval - 3));
            double nota2 = *(ptrMatriz + (i * totalEval) + (totalEval - 2));
            double nota3 = *(ptrMatriz + (i * totalEval) + (totalEval - 1));
            
            // Verifica tendencia estrictamente descendente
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
