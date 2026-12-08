// ============================================================
// estado_ronda.h  -  Datos de la ronda de apuestas en curso
// ------------------------------------------------------------
// El raise minimo NO se guarda: se CALCULA con calcular_minimo_raise().
// Guardar menos datos evita que se desincronicen.
// ============================================================
#pragma once
#include "02_core/tipos.h"

struct Estado_ronda {
    int apuesta_actual = 0;                 // la apuesta mas alta de la ronda (lo que hay que igualar)
    int ultima_subida = 0;                  // cuanto subio la apuesta en la ultima subida completa
    int ciega_grande = 0;                   // minimo para abrir una apuesta
    bool pendiente[MAX_JUGADORES] = {false}; // pendiente[i] = true si el jugador i aun debe actuar
    int turno = 0;                          // indice del jugador al que le toca
};

// Menor total al que se puede subir: apuesta_actual + ultima_subida.
// (Se llama calcular_... para no confundirla con Ronda_apuestas::minimo_raise.)
int calcular_minimo_raise(Estado_ronda& estado);
