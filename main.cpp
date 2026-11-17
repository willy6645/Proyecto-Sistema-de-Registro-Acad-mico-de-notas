#include <iostream>
#include "estructuras.h"

using namespace std;

int main() {
    // 1. Estructuras principales en memoria (compartidas por todo el grupo)
    Estudiante listaEstudiantes[MAX_EST];
    int numEst = 0;
    double matrizNotas[MAX_EST][MAX_EVAL] = {0.0};
    
    // --- DATOS DE PRUEBA QUEMADOS PARA TESTEAR TU MODULO ---
    numEst = 2;
    listaEstudiantes[0] = {"20261001", "Perez", "Juan", {1,1,2000}, 10.5, "DESAPROBADO", true};
    listaEstudiantes[1] = {"20261002", "Gomez", "Ana", {15,6,2001}, 15.0, "APROBADO", true};
    
    // Notas descendentes para Juan (forzar alerta de riesgo)
    matrizNotas[0][3] = 16.0;
    matrizNotas[0][4] = 12.0;
    matrizNotas[0][5] = 09.0;

    int opcionPrincipal, opcionSub;

    // 2. Bucle del Menú Principal
    do {
        cout << "\n=======================================================\n";
        cout << "   SISTEMA DE REGISTRO ACADEMICO DE NOTAS - GRUPO 4    \n";
        cout << "=======================================================\n";
        cout << "1. Gestion de Estudiantes (Integrante 1)\n";
        cout << "2. Matriz de Notas y Promedios (Integrante 2)\n";
        cout << "3. Estadisticas y Cuadro de Merito (Integrante 3)\n";
        cout << "4. Archivos, Reportes e Innovacion (Integrante 4 - Tu)\n";
        cout << "5. Salir del Sistema\n";
        cout << "-------------------------------------------------------\n";
        cout << "Ingrese una opcion: ";
        cin >> opcionPrincipal;

        switch (opcionPrincipal) {
            case 1:
                cout << "\n[ Modulo 1: Estudiantes en construccion... ]\n";
                break;
            case 2:
                cout << "\n[ Modulo 2: Matriz de Notas en construccion... ]\n";
                break;
            case 3:
                cout << "\n[ Modulo 3: Estadisticas en construccion... ]\n";
                break;
            case 4:
                // SUBMENU DE TU PARTE
                do {
                    cout << "\n--- SUBMENU: ARCHIVOS Y REPORTES ---\n";
                    cout << "1. Guardar Registros y Notas en Binario\n";
                    cout << "2. Crear Copia de Seguridad (.bak)\n";
                    cout << "3. Exportar Acta Oficial (.txt)\n";
                    cout << "4. Detectar Riesgo Academico\n";
                    cout << "5. Volver al Menu Principal\n";
                    cout << "Seleccione: ";
                    cin >> opcionSub;

                    switch(opcionSub) {
                        case 1: 
                            guardarArchivosBin(listaEstudiantes, numEst, &matrizNotas[0][0], MAX_EVAL); 
                            break;
                        case 2: 
                            if(respaldarArchivos()) cout << "Respaldo exitoso en archivos .bak\n";
                            else cout << "Error al realizar el respaldo. Primero guarde los archivos.\n";
                            break;
                        case 3: 
                            exportarActaTexto(listaEstudiantes, numEst); 
                            break;
                        case 4: 
                            detectarRiesgoAcad(listaEstudiantes, numEst, &matrizNotas[0][0], MAX_EVAL); 
                            break;
                        case 5:
                            cout << "Regresando...\n";
                            break;
                        default:
                            cout << "Opcion invalida.\n";
                    }
                } while(opcionSub != 5);
                break;
            case 5: 
                cout << "Saliendo del sistema...\n"; 
                break;
            default: 
                cout << "Opcion invalida.\n";
        }
    } while(opcionPrincipal != 5);

    return 0;
}
