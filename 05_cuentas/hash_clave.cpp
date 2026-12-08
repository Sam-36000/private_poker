#include "05_cuentas/hash_clave.h"
#include <cstdlib>   // rand()
using namespace std;

string generar_sal() {
    string letras = "abcdefghijklmnopqrstuvwxyz0123456789";
    int largo_letras = letras.size();
    string sal = "";
    for (int i = 0; i < 8; i++) {
        sal = sal + letras[rand() % largo_letras];
    }
    return sal;
}

string calcular_hash(string sal, string clave) {
    string texto = sal + clave;
    int largo = texto.size();
    unsigned long long h = 5381;                 // valor inicial clasico (algoritmo "djb2")
    // Se repite 1000 veces para que calcularlo sea un poco mas lento
    for (int vuelta = 0; vuelta < 1000; vuelta++) {
        for (int i = 0; i < largo; i++) {
            h = h * 33 + texto[i];               // el desbordamiento es normal en unsigned
        }
    }
    return to_string(h);                         // se guarda como texto de digitos
}
