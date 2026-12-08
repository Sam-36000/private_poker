#include "02_core/carta.h"

Carta crear_carta(int numero, Palo palo) {
    Carta c;
    c.numero = numero;
    c.palo = palo;
    return c;
}
