#include <iostream>
#include <cstring>
#include "estructuras.h"

using namespace std;

bool validarFecha(int dia, int mes, int anio) {
    int diasMes;

    if (anio < 1900 || anio > 2026) return false;
    if (mes < 1 || mes > 12)        return false;

    switch (mes) {
        case 4: case 6: case 9: case 11:
            diasMes = 30;
            break;
        case 2:
            if ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0))
                diasMes = 29;
            else
                diasMes = 28;
            break;
        default:
            diasMes = 31;
    }
    return (dia >= 1 && dia <= diasMes);
}

int buscarPorCodigo(const Estudiante lista[], int n, const char codigo[]) {
    for (int i = 0; i < n; i++) {
        if (lista[i].activo && strcmp(lista[i].codigo, codigo) == 0)
            return i;
    }
    return -1;
}

int leerEntero(const char mensaje[], int minimo, int maximo) {
    int valor;
    bool ok;
    do {
        cout << mensaje;
        cin >> valor;
        ok = !cin.fail() && valor >= minimo && valor <= maximo;
        if (!ok) {
            cout << "  Entrada invalida. Ingrese un numero entre "
                 << minimo << " y " << maximo << ".\n";
            cin.clear();
        }
        cin.ignore(10000, '\n');
    } while (!ok);
    return valor;
}

void leerCadena(const char mensaje[], char destino[], int tam) {
    do {
        cout << mensaje;
        cin.getline(destino, tam);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            destino[0] = '\0';
        }
        if (strlen(destino) == 0)
            cout << "  El campo no puede estar vacio ni exceder "
                 << tam - 1 << " caracteres.\n";
    } while (strlen(destino) == 0);
}

void leerFecha(Fecha &f) {
    bool valida;
    do {
        f.dia  = leerEntero("  Dia de nacimiento (1-31): ", 1, 31);
        f.mes  = leerEntero("  Mes de nacimiento (1-12): ", 1, 12);
        f.anio = leerEntero("  Anio de nacimiento: ", 1900, 2026);
        valida = validarFecha(f.dia, f.mes, f.anio);
        if (!valida) cout << "  Fecha invalida. Intente de nuevo.\n";
    } while (!valida);
}

void registrarEstudiante(Estudiante lista[], int &numEst) {
    char cod[12];

    if (numEst >= MAX_EST) {
        cout << "Seccion llena: no se admiten mas estudiantes.\n";
        return;
    }

    leerCadena("Codigo (max. 11 caracteres): ", cod, 12);
    if (buscarPorCodigo(lista, numEst, cod) != -1) {
        cout << "Error: el codigo " << cod << " ya existe.\n";
        return;
    }

    strcpy(lista[numEst].codigo, cod);
    leerCadena("Apellidos: ", lista[numEst].apellidos, 40);
    leerCadena("Nombres: ",   lista[numEst].nombres,   40);
    leerFecha(lista[numEst].nacimiento);

    lista[numEst].promedio = 0.0;
    strcpy(lista[numEst].condicion, "PENDIENTE");
    lista[numEst].activo = true;

    numEst++;
    cout << "Estudiante registrado correctamente.\n";
}

void modificarOEliminarEst(Estudiante lista[], int n) {
    char cod[12];
    int pos, opcion;

    leerCadena("Codigo del estudiante: ", cod, 12);
    pos = buscarPorCodigo(lista, n, cod);
    if (pos == -1) {
        cout << "Estudiante no encontrado.\n";
        return;
    }

    cout << "Estudiante: " << lista[pos].apellidos << ", "
         << lista[pos].nombres << "\n";
    cout << "  1. Modificar datos\n  2. Baja logica\n  3. Cancelar\n";
    opcion = leerEntero("Opcion: ", 1, 3);

    switch (opcion) {
        case 1:
            leerCadena("Nuevos apellidos: ", lista[pos].apellidos, 40);
            leerCadena("Nuevos nombres: ",   lista[pos].nombres,   40);
            leerFecha(lista[pos].nacimiento);
            cout << "Datos modificados.\n";
            break;
        case 2:
            lista[pos].activo = false;
            cout << "Estudiante dado de baja (baja logica).\n";
            break;
        default:
            cout << "Operacion cancelada.\n";
    }
}

void mostrarEstudiantes(const Estudiante lista[], int n) {
    int cont = 0;
    cout << "\n--- Estudiantes vigentes ---\n";
    for (int i = 0; i < n; i++) {
        if (lista[i].activo) {
            cout << ++cont << ". " << lista[i].codigo << " | "
                 << lista[i].apellidos << ", " << lista[i].nombres << " | "
                 << lista[i].nacimiento.dia << "/" << lista[i].nacimiento.mes
                 << "/" << lista[i].nacimiento.anio << "\n";
        }
    }
    if (cont == 0) cout << "(sin estudiantes registrados)\n";
}

