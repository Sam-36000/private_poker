#include "02_core/resultado_mano.h"

int comparar(Resultado_mano a, Resultado_mano b) {
    // 1) Primero se compara la categoria (el orden del enum es la fuerza)
    if (a.tipo > b.tipo) {
        return 1;
    }
    if (a.tipo < b.tipo) {
        return -1;
    }
    // 2) Misma categoria: se recorre la lista de desempate de izquierda a derecha
    for (int i = 0; i < a.n_desempate && i < b.n_desempate; i++) {
        if (a.desempate[i] > b.desempate[i]) {
            return 1;
        }
        if (a.desempate[i] < b.desempate[i]) {
            return -1;
        }
    }
    // 3) Todo igual: empate real
    return 0;
}

int codigo_mano(Tipo_mano tipo) {
    switch (tipo) {
        case Tipo_mano::Carta_alta:     return 0;
        case Tipo_mano::Par:            return 1;
        case Tipo_mano::Doble_par:      return 2;
        case Tipo_mano::Trio:           return 3;
        case Tipo_mano::Escalera:       return 4;
        case Tipo_mano::Color:          return 5;
        case Tipo_mano::Full:           return 6;
        case Tipo_mano::Poker:          return 7;
        case Tipo_mano::Escalera_color: return 8;
    }
    return 0;
}

Tipo_mano mano_desde_codigo(int codigo) {
    switch (codigo) {
        case 1: return Tipo_mano::Par;
        case 2: return Tipo_mano::Doble_par;
        case 3: return Tipo_mano::Trio;
        case 4: return Tipo_mano::Escalera;
        case 5: return Tipo_mano::Color;
        case 6: return Tipo_mano::Full;
        case 7: return Tipo_mano::Poker;
        case 8: return Tipo_mano::Escalera_color;
    }
    return Tipo_mano::Carta_alta;   // 0 o cualquier valor invalido
}
