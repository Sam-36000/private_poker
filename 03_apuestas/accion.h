// ============================================================
// accion.h  -  Lo que el jugador decide hacer en su turno
// ------------------------------------------------------------
// REGLA DEL EQUIPO (leer dos veces):
//   'monto' SOLO se usa en Bet y Raise, y es el TOTAL al que queda
//   la apuesta del jugador en la ronda. NO es lo que sale de su pila.
//   Ejemplo: ya puse 20 y quiero subir hasta 300 -> monto = 300
//   (de mi pila saldran 280; eso lo calcula Jugador::poner_hasta).
// En las demas acciones el monto se ignora (queda en 0).
// ============================================================
#pragma once
#include "02_core/tipos.h"

struct Accion {
    Tipo_accion tipo = Tipo_accion::Check;
    int monto = 0;
};

Accion crear_accion(Tipo_accion tipo);                     // Check, Fold, Call, All_in
Accion crear_accion_con_monto(Tipo_accion tipo, int monto); // Bet, Raise
