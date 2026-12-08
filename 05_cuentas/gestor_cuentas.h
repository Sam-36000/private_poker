// ============================================================
// gestor_cuentas.h  -  Coleccion de cuentas y punto de entrada UNICO
// ------------------------------------------------------------
// Guarda hasta MAX_CUENTAS cuentas en un arreglo fijo (sin vector).
// Para trabajar con una cuenta se usa su INDICE (no punteros):
//   int i = gestor.iniciar_sesion("ana", "1234");
//   if (i != -1) gestor.cuenta(i).depositar(100);
// ============================================================
#pragma once
#include <string>
#include "02_core/tipos.h"      // MAX_CUENTAS y SALDO_INICIAL
#include "05_cuentas/cuenta.h"

class Gestor_cuentas {
public:
    Gestor_cuentas();

    // Registra una cuenta nueva con SALDO_INICIAL.
    // Devuelve false y explica por que en 'motivo' si el usuario o la clave no son validos
    // (usuario repetido sin distinguir mayusculas, caracteres raros, muy corto, lista llena...).
    bool registrar(std::string usuario, std::string clave, std::string& motivo);

    // Devuelve el indice de la cuenta si usuario y clave son correctos; -1 si no.
    int iniciar_sesion(std::string usuario, std::string clave);

    // Devuelve el indice del usuario (sin distinguir mayusculas) o -1 si no existe.
    int buscar(std::string usuario);

    // Agrega una cuenta ya armada (la usa el Almacen al cargar el archivo).
    bool agregar_cuenta(Cuenta c);

    int cantidad();
    Cuenta& cuenta(int indice);

private:
    Cuenta cuentas_[MAX_CUENTAS];
    int n_;
};
