// ============================================================
// evaluador.h  -  Identifica la mano de poker (funciones sueltas, no clase)
// ============================================================
#pragma once
#include "02_core/carta.h"
#include "02_core/resultado_mano.h"

// Evalua EXACTAMENTE 5 cartas y DEVUELVE el resultado (no imprime nada).
Resultado_mano identificar_mano(Carta mano[]);

// Dada una lista de 5, 6 o 7 cartas, devuelve la mejor mano de 5.
// Con 7 cartas prueba las 21 combinaciones posibles.
Resultado_mano mejor_mano(Carta cartas[], int n);

// Auxiliar: evalua las cartas ignorando las posiciones omitir1 y omitir2
// (usar -1 si no se quiere omitir ninguna).
Resultado_mano evaluar_omitiendo(Carta cartas[], int n, int omitir1, int omitir2);
