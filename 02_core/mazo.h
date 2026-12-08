// ============================================================
// mazo.h  -  El mazo de 52 cartas
// ------------------------------------------------------------
// Por que es una CLASE: el arreglo y el indice 'siguiente_' son
// privados. Solo barajar() y repartir() los tocan, asi nunca se
// reparte la misma carta dos veces.
// ============================================================
#pragma once
#include "02_core/carta.h"

class Mazo {
public:
    Mazo();                    // crea las 52 cartas ordenadas (sin repetidas)
    void barajar();            // Fisher-Yates; el mazo vuelve a empezar desde la primera carta
    Carta repartir();          // entrega la carta de arriba (numero 0 si ya no quedan)
    int cartas_restantes();    // cuantas cartas faltan por repartir

private:
    Carta cartas_[CARTAS_MAZO];
    int siguiente_;            // indice de la proxima carta a repartir
};
