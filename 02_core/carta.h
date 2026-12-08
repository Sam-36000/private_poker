// ============================================================
// carta.h  -  Una carta de la baraja
// ============================================================
#pragma once
#include "02_core/tipos.h"

struct Carta {
    int  numero = 0;                 // 2 a 14 (11=J, 12=Q, 13=K, 14=As). 0 = carta vacia/invalida
    Palo palo   = Palo::Treboles;
};   // <- el punto y coma del struct es obligatorio

// Crea una carta con los datos dados (util sobre todo en las pruebas).
Carta crear_carta(int numero, Palo palo);
