#include "05_cuentas/cuenta.h"
#include "05_cuentas/hash_clave.h"
using namespace std;

Cuenta::Cuenta() {
    usuario_ = "";
    sal_ = "";
    hash_ = "";
    saldo_ = 0;
}

void Cuenta::crear(string usuario, string clave, int saldo) {
    usuario_ = usuario;
    sal_ = generar_sal();
    hash_ = calcular_hash(sal_, clave);   // la clave en si NO se guarda
    saldo_ = saldo;
    est_ = Estadisticas();                // estadisticas en cero
}

void Cuenta::restaurar(string usuario, string sal, string hash, int saldo, Estadisticas est) {
    usuario_ = usuario;
    sal_ = sal;
    hash_ = hash;
    saldo_ = saldo;
    est_ = est;
}

bool Cuenta::verificar_clave(string clave) {
    // Se repite el calculo con la sal guardada y se comparan los hashes
    return calcular_hash(sal_, clave) == hash_;
}

bool Cuenta::retirar_saldo(int cantidad) {
    if (cantidad < 0 || cantidad > saldo_) {
        return false;
    }
    saldo_ = saldo_ - cantidad;
    return true;
}

void Cuenta::depositar(int cantidad) {
    if (cantidad > 0) {
        saldo_ = saldo_ + cantidad;
    }
}

string Cuenta::usuario()             { return usuario_; }
string Cuenta::sal()                 { return sal_; }
string Cuenta::hash()                { return hash_; }
int Cuenta::saldo()                  { return saldo_; }
Estadisticas& Cuenta::estadisticas() { return est_; }
