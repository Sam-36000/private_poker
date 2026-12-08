// ============================================================
// cuenta.h  -  Una cuenta de usuario (permanente, vive entre partidas)
// ------------------------------------------------------------
// Por que es una CLASE: protege el saldo (no puede quedar negativo)
// y el hash de la contrasena (la clave en texto plano nunca se guarda).
// ============================================================
#pragma once
#include <string>
#include "05_cuentas/estadisticas.h"

class Cuenta {
public:
    Cuenta();

    // Crea una cuenta nueva: genera la sal y guarda el hash de la clave.
    void crear(std::string usuario, std::string clave, int saldo);

    // Rellena la cuenta con datos ya guardados (al cargar el archivo).
    void restaurar(std::string usuario, std::string sal, std::string hash, int saldo, Estadisticas est);

    bool verificar_clave(std::string clave);   // true si la clave es correcta
    bool retirar_saldo(int cantidad);          // false si no alcanza (no cambia nada)
    void depositar(int cantidad);

    std::string usuario();
    std::string sal();
    std::string hash();
    int saldo();
    Estadisticas& estadisticas();              // por referencia: se puede modificar

private:
    std::string usuario_;
    std::string sal_;
    std::string hash_;
    int saldo_;
    Estadisticas est_;
};
