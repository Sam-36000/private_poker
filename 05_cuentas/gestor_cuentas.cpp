#include "05_cuentas/gestor_cuentas.h"
#include "02_core/utilidades.h"
using namespace std;

// Un usuario valido: de 3 a 15 caracteres, solo letras, numeros o '_'.
// (Sin comas ni espacios, para no romper el archivo CSV.)
bool usuario_valido(string usuario) {
    int largo = usuario.size();
    if (largo < 3 || largo > 15) {
        return false;
    }
    for (int i = 0; i < largo; i++) {
        char c = usuario[i];
        bool es_letra = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool es_numero = (c >= '0' && c <= '9');
        if (!es_letra && !es_numero && c != '_') {
            return false;
        }
    }
    return true;
}

Gestor_cuentas::Gestor_cuentas() {
    n_ = 0;
}

int Gestor_cuentas::cantidad() {
    return n_;
}

Cuenta& Gestor_cuentas::cuenta(int indice) {
    return cuentas_[indice];
}

int Gestor_cuentas::buscar(string usuario) {
    string buscado = a_minusculas(usuario);
    for (int i = 0; i < n_; i++) {
        if (a_minusculas(cuentas_[i].usuario()) == buscado) {
            return i;
        }
    }
    return -1;
}

bool Gestor_cuentas::registrar(string usuario, string clave, string& motivo) {
    if (n_ >= MAX_CUENTAS) {
        motivo = "No caben mas cuentas.";
        return false;
    }
    if (!usuario_valido(usuario)) {
        motivo = "El usuario debe tener de 3 a 15 caracteres: letras, numeros o _ (sin espacios).";
        return false;
    }
    int largo_clave = clave.size();
    if (largo_clave < 4 || largo_clave > 30) {
        motivo = "La contrasena debe tener de 4 a 30 caracteres.";
        return false;
    }
    if (buscar(usuario) != -1) {
        motivo = "Ese usuario ya existe.";
        return false;
    }
    cuentas_[n_].crear(usuario, clave, SALDO_INICIAL);
    n_++;
    return true;
}

int Gestor_cuentas::iniciar_sesion(string usuario, string clave) {
    int indice = buscar(usuario);
    if (indice == -1) {
        return -1;
    }
    if (!cuentas_[indice].verificar_clave(clave)) {
        return -1;
    }
    return indice;
}

bool Gestor_cuentas::agregar_cuenta(Cuenta c) {
    if (n_ >= MAX_CUENTAS) {
        return false;
    }
    cuentas_[n_] = c;
    n_++;
    return true;
}
