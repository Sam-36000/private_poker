#include "05_cuentas/estadisticas.h"

void registrar_mano(Estadisticas& e, int ganado, int aportado, bool llego_showdown, int codigo_mano) {
    e.manos_jugadas++;
    if (ganado > 0) {
        e.manos_ganadas++;
    }
    if (ganado > e.mayor_bote) {
        e.mayor_bote = ganado;
    }
    if (llego_showdown && codigo_mano > e.mejor_mano) {
        e.mejor_mano = codigo_mano;
    }
    e.balance = e.balance + ganado - aportado;
}

void registrar_partida(Estadisticas& e, bool gano) {
    e.partidas_jugadas++;
    if (gano) {
        e.partidas_ganadas++;
    }
}
