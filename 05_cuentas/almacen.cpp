#include "05_cuentas/almacen.h"
#include "02_core/utilidades.h"
#include <fstream>
#include <cstdio>    // remove() y rename()
using namespace std;

// Divide 'linea' por comas. Devuelve true si salieron EXACTAMENTE 'esperados' campos.
bool separar_campos(string linea, string campos[], int esperados) {
    int largo = linea.size();
    int cuenta = 0;
    string actual = "";
    for (int i = 0; i < largo; i++) {
        if (linea[i] == ',') {
            if (cuenta >= esperados) {
                return false;                 // hay mas campos de los esperados
            }
            campos[cuenta] = actual;
            cuenta++;
            actual = "";
        } else {
            actual = actual + linea[i];
        }
    }
    if (cuenta >= esperados) {
        return false;
    }
    campos[cuenta] = actual;                  // el ultimo campo no termina en coma
    cuenta++;
    return cuenta == esperados;
}

bool guardar_cuentas(Gestor_cuentas& gestor, string ruta) {
    string temporal = ruta + ".tmp";
    ofstream archivo(temporal.c_str(), ios::out);   // ios::out sobrescribe todo
    if (!archivo.is_open()) {
        return false;
    }
    archivo << "usuario,sal,hash,saldo,manos_jugadas,manos_ganadas,partidas_jugadas,"
            << "partidas_ganadas,mayor_bote,mejor_mano,balance" << endl;
    for (int i = 0; i < gestor.cantidad(); i++) {
        Cuenta& c = gestor.cuenta(i);
        Estadisticas& e = c.estadisticas();
        archivo << c.usuario() << "," << c.sal() << "," << c.hash() << "," << c.saldo() << ","
                << e.manos_jugadas << "," << e.manos_ganadas << ","
                << e.partidas_jugadas << "," << e.partidas_ganadas << ","
                << e.mayor_bote << "," << e.mejor_mano << "," << e.balance << endl;
    }
    archivo.flush();
    bool escritura_ok = archivo.good();       // false si el disco se lleno o hubo un error
    archivo.close();
    if (!escritura_ok) {
        remove(temporal.c_str());             // temporal incompleto: NO tocar el archivo real
        return false;
    }

    // Reemplazar el archivo real por el temporal
    remove(ruta.c_str());
    if (rename(temporal.c_str(), ruta.c_str()) != 0) {
        return false;
    }
    return true;
}

bool cargar_cuentas(Gestor_cuentas& gestor, string ruta, int& lineas_danadas) {
    lineas_danadas = 0;
    ifstream archivo(ruta.c_str(), ios::in);
    if (!archivo.is_open()) {
        // Recuperacion: si el programa se cerro justo entre remove() y rename() al guardar,
        // el archivo real no existe pero el temporal esta completo.
        archivo.clear();
        string temporal = ruta + ".tmp";
        archivo.open(temporal.c_str(), ios::in);
        if (!archivo.is_open()) {
            return true;                      // primer arranque: todavia no hay archivo
        }
    }
    string linea;
    while (getline(archivo, linea)) {
        linea = recortar(linea);
        if (linea == "") {
            continue;                         // linea vacia
        }
        if (linea.substr(0, 11) == "usuario,sal") {
            continue;                         // encabezado
        }
        string campos[11];
        if (!separar_campos(linea, campos, 11)) {
            lineas_danadas++;
            continue;
        }
        // Convertir los 8 campos numericos (sin stoi: no usamos excepciones)
        int numeros[8];
        bool todo_ok = true;
        for (int k = 0; k < 8; k++) {
            if (!texto_a_entero(campos[3 + k], numeros[k])) {
                todo_ok = false;
            }
        }
        if (!todo_ok) {
            lineas_danadas++;
            continue;
        }
        // Validar valores: un archivo editado a mano puede traer datos imposibles
        bool valores_ok = (campos[0] != "" && campos[1] != "" && campos[2] != "");
        for (int k = 0; k < 6; k++) {         // saldo, manos, partidas y mayor_bote: no negativos
            if (numeros[k] < 0) {
                valores_ok = false;
            }
        }
        if (numeros[6] < -1 || numeros[6] > 8) {   // mejor_mano: -1 (ninguna) o 0 a 8
            valores_ok = false;
        }
        if (!valores_ok) {
            lineas_danadas++;
            continue;
        }
        if (gestor.buscar(campos[0]) != -1) {      // usuario repetido (sin distinguir mayusculas)
            lineas_danadas++;
            continue;
        }
        Estadisticas e;
        e.manos_jugadas = numeros[1];
        e.manos_ganadas = numeros[2];
        e.partidas_jugadas = numeros[3];
        e.partidas_ganadas = numeros[4];
        e.mayor_bote = numeros[5];
        e.mejor_mano = numeros[6];
        e.balance = numeros[7];
        Cuenta c;
        c.restaurar(campos[0], campos[1], campos[2], numeros[0], e);
        if (!gestor.agregar_cuenta(c)) {
            lineas_danadas++;                 // la lista estaba llena
        }
    }
    archivo.close();
    return true;
}
