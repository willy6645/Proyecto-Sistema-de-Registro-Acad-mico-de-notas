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

// Modulo 1
bool validarFecha(int dia, int mes, int anio);
int  buscarPorCodigo(const Estudiante lista[], int n, const char codigo[]);
void registrarEstudiante(Estudiante lista[], int &numEst);
void modificarOEliminarEst(Estudiante lista[], int n);
int  leerEntero(const char mensaje[], int minimo, int maximo);
void leerCadena(const char mensaje[], char destino[], int tam);
void leerFecha(Fecha &f);
void mostrarEstudiantes(const Estudiante lista[], int n);

// Modulo 2
void   configurarPesos(double pesos[], int totalEval);
bool   registrarNotaPuntero(double *ptrMatriz, int filaEst, int colEval, int totalCols, double nota);
double sumarFilaRecursiva(double *ptrMatriz, double pesos[], int filaEst, int colEval, int totalCols);
void   actualizarPromedios(Estudiante lista[], int n, double *ptrMatriz, double pesos[], double notaMinima);

// Modulo 3
void   ordenarCuadroMerito(Estudiante lista[], double matriz[][MAX_EVAL], int n);
void   calcularMaxMinProm(Estudiante lista[], int n, double &notaMax, double &notaMin, double &promSeccion);
double calcularDesvEstandar(double *ptrProm, int n, double media);
void   mostrarHistograma(Estudiante lista[], int n);

// Modulo 4
void guardarArchivosBin(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval);
bool respaldarArchivos();
// CAMBIO: nueva funcion para leer los datos guardados al abrir el programa
bool cargarArchivosBin(Estudiante listaEst[], int &numEst, double* ptrMatriz, int totalEval);
void exportarActaTexto(Estudiante listaEst[], int numEst);
void detectarRiesgoAcad(Estudiante listaEst[], int numEst, double* ptrMatriz, int totalEval);

#endif
