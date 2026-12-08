// ============================================================
// resultado_mano.h  -  Lo que devuelve el evaluador de manos
// ------------------------------------------------------------
// 'desempate' es una lista de numeros de carta ordenada de MAS a
// MENOS importante: primero las cartas que forman la combinacion
// y luego los kickers. Ejemplos:
//   Par de reyes con A,9,4  -> {13, 14, 9, 4}
//   Full de 8 con 3         -> {8, 3}
//   Escalera A-2-3-4-5      -> {5}      (NO 14)
// n_desempate dice cuantas posiciones del arreglo se usan.
// ============================================================
#pragma once
#include "02_core/tipos.h"

struct Resultado_mano {
    Tipo_mano tipo = Tipo_mano::Carta_alta;
    int desempate[MAX_DESEMPATE] = {0, 0, 0, 0, 0};
    int n_desempate = 0;
};

// Compara dos resultados:
//   devuelve  1 si gana 'a'
//   devuelve -1 si gana 'b'
//   devuelve  0 si empatan (se reparte el bote)
int comparar(Resultado_mano a, Resultado_mano b);

// Convierten Tipo_mano <-> numero fijo (0 = Carta_alta ... 8 = Escalera_color).
// Se usan para guardar la mejor mano en el archivo de cuentas.
int codigo_mano(Tipo_mano tipo);
Tipo_mano mano_desde_codigo(int codigo);
