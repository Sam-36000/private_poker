#include "08_pruebas/ayuda_pruebas.h"
#include <iostream>
using namespace std;

int total_pruebas = 0;
int pruebas_falladas = 0;

void comprobar(bool condicion, string nombre) {
    total_pruebas++;
    if (condicion) {
        cout << "  OK     " << nombre << endl;
    } else {
        pruebas_falladas++;
        cout << "  FALLO  " << nombre << endl;
    }
}

int resumen() {
    cout << endl << "Pruebas: " << total_pruebas << "   Falladas: " << pruebas_falladas << endl;
    if (pruebas_falladas == 0) {
        cout << "TODO CORRECTO" << endl;
        return 0;
    }
    return 1;
}
