#include "02_core/mazo.h"
#include <cstdlib>   // rand()
// OJO: srand() NO se llama aqui; se llama una sola vez en main.

Mazo::Mazo() {
    Palo palos[4] = { Palo::Treboles, Palo::Diamantes, Palo::Corazones, Palo::Picas };
    int k = 0;
    // 4 palos x 13 numeros (2..14) = 52 cartas, cada combinacion UNA sola vez
    for (int p = 0; p < 4; p++) {
        for (int n = 2; n <= 14; n++) {
            cartas_[k].numero = n;
            cartas_[k].palo = palos[p];
            k++;
        }
    }
    siguiente_ = 0;
}

void Mazo::barajar() {
    // Fisher-Yates: de atras hacia adelante, intercambiar la carta i
    // con otra elegida entre 0 e i. Cada orden posible es igual de probable.
    for (int i = CARTAS_MAZO - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carta temp = cartas_[i];      // variable temporal: evita duplicar cartas
        cartas_[i] = cartas_[j];
        cartas_[j] = temp;
    }
    siguiente_ = 0;
}

Carta Mazo::repartir() {
    if (siguiente_ >= CARTAS_MAZO) {
        Carta vacia;                  // numero = 0 indica "no hay carta"
        return vacia;
    }
    Carta c = cartas_[siguiente_];
    siguiente_++;
    return c;
}

int Mazo::cartas_restantes() {
    return CARTAS_MAZO - siguiente_;
}
