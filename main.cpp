#include <iostream>
#include <iomanip>
#include "estructuras.h"

using namespace std;

int main() {
    Estudiante listaEstudiantes[MAX_EST];
    int numEst = 0;
    double matrizNotas[MAX_EST][MAX_EVAL] = {0.0};
    // CAMBIO: los pesos quedan predeterminados y fijos: nota 1 (10%), nota 2 (10%), nota 3 (10%),
    //         laboratorio (10%), parcial (30%) y final (30%). Ya no se pueden modificar desde el menu.
    double pesosEvaluaciones[MAX_EVAL] = {0.10, 0.10, 0.10, 0.10, 0.30, 0.30};
    // CAMBIO: nombres de cada evaluacion, usados para pedir las notas en orden
    const char *nombresEval[MAX_EVAL] = {"nota 1", "nota 2", "nota 3",
                                         "nota de laboratorio", "nota de parcial", "nota de final"};
    double notaMinima = 10.5;
    double *ptrMatriz = &matrizNotas[0][0];

    // CAMBIO: al abrir el programa se leen los datos ya guardados (estudiantes.dat / notas.dat)
    if (cargarArchivosBin(listaEstudiantes, numEst, ptrMatriz, MAX_EVAL)) {
        cout << "Datos guardados cargados correctamente (" << numEst << " estudiante(s)).\n";
    } else {
        cout << "No se encontraron datos guardados. Se inicia con el sistema vacio.\n";
    }

    int opcionPrincipal, opcionSub;

    do {
        cout << "\n=======================================================\n";
        cout << "   SISTEMA DE REGISTRO ACADEMICO DE NOTAS - GRUPO 6    \n";
        cout << "=======================================================\n";
        cout << "1. Gestion de Estudiantes\n";
        cout << "2. Matriz de Notas y Promedios\n";
        cout << "3. Estadisticas y Cuadro de Merito\n";
        cout << "4. Archivos, Reportes e Innovacion\n";
        cout << "0. Salir del Sistema\n";
        cout << "-------------------------------------------------------\n";
        opcionPrincipal = leerEntero("Ingrese una opcion: ", 0, 4);

        switch (opcionPrincipal) {
            case 1:
                do {
                    cout << "\n--- 1. GESTION DE ESTUDIANTES ---\n";
                    cout << "1. Registrar estudiante\n";
                    cout << "2. Modificar o dar de baja\n";
                    cout << "3. Listar estudiantes vigentes\n";
                    cout << "0. Volver al Menu Principal\n";
                    opcionSub = leerEntero("Seleccione: ", 0, 3);

                    switch (opcionSub) {
                        case 1: registrarEstudiante(listaEstudiantes, numEst); break;
                        case 2: modificarOEliminarEst(listaEstudiantes, numEst); break;
                        case 3: mostrarEstudiantes(listaEstudiantes, numEst); break;
                    }
                } while (opcionSub != 0);
                break;

            case 2:
                do {
                    cout << "\n--- 2. GESTION DE EVALUACIONES ---\n";
                    // CAMBIO: se elimino la opcion "Configuracion de pesos" (los pesos ahora son fijos)
                    //         y el menu se renumero: 1 = Registro de notas, 2 = Actualizacion de promedios
                    cout << "1. Registro de notas\n";
                    cout << "2. Actualizacion de promedios\n";
                    cout << "0. Volver al Menu Principal\n";
                    opcionSub = leerEntero("Seleccione: ", 0, 2);   // CAMBIO: maximo 2 en lugar de 3

                    switch (opcionSub) {
                        case 1: {   // CAMBIO: antes era case 2
                            char codBuscado[12];
                            leerCadena("Ingrese codigo del alumno: ", codBuscado, 12);   // CAMBIO: texto del mensaje
                            int indexEst = buscarPorCodigo(listaEstudiantes, numEst, codBuscado);
                            if (indexEst != -1) {
                                // CAMBIO: ya no se pregunta "N de evaluacion"; se piden las 6 notas en orden:
                                //         nota 1, nota 2, nota 3, laboratorio, parcial y final
                                for (int numEval = 0; numEval < MAX_EVAL; numEval++) {
                                    bool notaValida;
                                    // CAMBIO: si la nota es invalida se vuelve a pedir la misma nota
                                    do {
                                        double notaIngresada;
                                        cout << "Ingrese su " << nombresEval[numEval] << " (0 a 20): ";
                                        cin >> notaIngresada;
                                        if (cin.fail()) {
                                            cin.clear();
                                            notaIngresada = -1;
                                        }
                                        cin.ignore(10000, '\n');

                                        notaValida = registrarNotaPuntero(ptrMatriz, indexEst, numEval, MAX_EVAL, notaIngresada);
                                        if (!notaValida) {
                                            cout << "Error: nota fuera de rango (0 a 20).\n";
                                        }
                                    } while (!notaValida);
                                }
                                cout << "Notas guardadas correctamente.\n";   // CAMBIO: mensaje en plural
                            } else {
                                cout << "El estudiante no existe.\n";
                            }
                            break;
                        }
                        case 2:   // CAMBIO: antes era case 3
                            actualizarPromedios(listaEstudiantes, numEst, ptrMatriz, pesosEvaluaciones, notaMinima);
                            cout << "Promedios calculados y actualizados.\n";
                            break;
                    }
                } while (opcionSub != 0);
                break;

            case 3:
                do {
                    cout << "\n--- 3. ESTADISTICAS Y ORDENAMIENTO ---\n";
                    cout << "1. Generacion de Cuadro de Merito\n";
                    cout << "2. Calculo de Estadisticas (Max, Min, Promedio)\n";
                    cout << "3. Calculo de Desviacion Estandar\n";
                    cout << "4. Visualizacion de Histograma\n";
                    cout << "0. Volver al Menu Principal\n";
                    opcionSub = leerEntero("Seleccione: ", 0, 4);

                    double notaMax, notaMin, promSeccion;
                    switch (opcionSub) {
                        case 1:
                            ordenarCuadroMerito(listaEstudiantes, matrizNotas, numEst);
                            break;
                        case 2:
                            calcularMaxMinProm(listaEstudiantes, numEst, notaMax, notaMin, promSeccion);
                            cout << fixed << setprecision(2);
                            cout << "Maxima: " << notaMax
                                 << " | Minima: " << notaMin
                                 << " | Promedio seccion: " << promSeccion << "\n";
                            break;
                        case 3: {
                            calcularMaxMinProm(listaEstudiantes, numEst, notaMax, notaMin, promSeccion);
                            double promediosAux[MAX_EST];
                            int contActivos = 0;
                            for (int i = 0; i < numEst; i++) {
                                if (listaEstudiantes[i].activo) {
                                    promediosAux[contActivos++] = listaEstudiantes[i].promedio;
                                }
                            }
                            double desv = calcularDesvEstandar(promediosAux, contActivos, promSeccion);
                            cout << fixed << setprecision(2);
                            cout << "Desviacion estandar: " << desv << "\n";
                            break;
                        }
                        case 4:
                            mostrarHistograma(listaEstudiantes, numEst);
                            break;
                    }
                } while (opcionSub != 0);
                break;

            case 4:
                do {
                    cout << "\n--- 4. ARCHIVOS, REPORTES E INNOVACION ---\n";
                    cout << "1. Guardar registros y notas en binario\n";
                    cout << "2. Crear copia de seguridad (.bak)\n";
                    cout << "3. Exportar Acta Oficial (.txt)\n";
                    cout << "4. Detectar Riesgo Academico\n";
                    cout << "0. Volver al Menu Principal\n";
                    opcionSub = leerEntero("Seleccione: ", 0, 4);

                    switch (opcionSub) {
                        case 1:
                            guardarArchivosBin(listaEstudiantes, numEst, ptrMatriz, MAX_EVAL);
                            break;
                        case 2:
                            if (respaldarArchivos()) cout << "Respaldo exitoso en archivos .bak\n";
                            else cout << "Error al realizar el respaldo. Primero guarde los archivos.\n";
                            break;
                        case 3:
                            exportarActaTexto(listaEstudiantes, numEst);
                            break;
                        case 4:
                            detectarRiesgoAcad(listaEstudiantes, numEst, ptrMatriz, MAX_EVAL);
                            break;
                    }
                } while (opcionSub != 0);
                break;

            case 0:
                cout << "Saliendo del sistema...\n";
                break;
        }
    } while (opcionPrincipal != 0);

    return 0;
}
