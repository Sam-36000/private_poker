// ============================================================
// bote.h  -  El dinero apostado y su reparto
// ------------------------------------------------------------
// Por que es una CLASE: Mesa y Ronda_apuestas solo pueden agregar
// fichas o repartir; nadie modifica 'total_' desde afuera.
//
// El reparto usa BOTES POR CAPAS (side pots) con el total_aportado
// de cada jugador. Eso resuelve tambien el all-in con pilas distintas
// y devuelve la parte de una apuesta que nadie igualo.
// ============================================================
#pragma once
#include "02_core/jugador.h"
#include "02_core/resultado_mano.h"

class Bote {
public:
    Bote();
    void agregar(int fichas);     // suma fichas al bote
    int total();                  // fichas acumuladas
    void vaciar();                // deja el bote en 0

    // Reparte TODO el bote entre los ganadores y paga a cada jugador.
    //   jugadores[]  : los n jugadores de la mesa
    //   resultados[] : la mano de cada jugador (solo importa la de quienes siguen en la mano)
    //   dealer       : indice del dealer (las fichas sobrantes de un empate
    //                  van al primer ganador a la izquierda del dealer)
    //   ganado[]     : (salida) cuantas fichas gano cada jugador en este reparto
    void repartir(Jugador jugadores[], int n, Resultado_mano resultados[], int dealer, int ganado[]);

private:
    int total_;
};
