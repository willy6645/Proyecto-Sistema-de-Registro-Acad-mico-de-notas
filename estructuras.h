#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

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

// Declaraciones de los modulos del Integrante 4
void guardarArchivosBin(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval);
bool respaldarArchivos();
void exportarActaTexto(Estudiante listaEst[], int numEst);
void detectarRiesgoAcad(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval);

#endif
