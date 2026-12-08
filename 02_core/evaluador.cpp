#include "02_core/evaluador.h"

Resultado_mano identificar_mano(Carta mano[]) {
    // ---------- 1) Contar cuantas veces aparece cada numero ----------
    // conteo[7] = cuantas cartas con numero 7 hay en la mano (posiciones 2..14)
    int conteo[15];
    for (int i = 0; i < 15; i++) {
        conteo[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (mano[i].numero >= 2 && mano[i].numero <= 14) {
            conteo[mano[i].numero]++;
        }
    }

    // ---------- 2) Cuantos pares, trios y pokers hay ----------
    int pares = 0;
    int trios = 0;
    int pokers = 0;
    for (int n = 2; n <= 14; n++) {
        if (conteo[n] == 2) { pares++; }
        if (conteo[n] == 3) { trios++; }
        if (conteo[n] == 4) { pokers++; }
    }

    // ---------- 3) Color: las 5 cartas del mismo palo ----------
    bool es_color = true;
    for (int i = 1; i < 5; i++) {
        if (mano[i].palo != mano[0].palo) {
            es_color = false;
        }
    }

    // ---------- 4) Menor y mayor numero de la mano ----------
    int menor = 14;
    int mayor = 2;
    for (int i = 0; i < 5; i++) {
        if (mano[i].numero < menor) { menor = mano[i].numero; }
        if (mano[i].numero > mayor) { mayor = mano[i].numero; }
    }

    // ---------- 5) Escalera ----------
    bool es_escalera = false;
    int alta_escalera = 0;                 // carta mas alta de la escalera
    bool sin_repetidos = (pares == 0 && trios == 0 && pokers == 0);
    if (sin_repetidos && mayor - menor == 4) {
        es_escalera = true;                // 5 numeros consecutivos
        alta_escalera = mayor;
    }
    // Caso especial A-2-3-4-5: el As vale 14, asi que se revisa aparte.
    // En esa escalera la carta mas alta es el 5.
    if (conteo[14] == 1 && conteo[2] == 1 && conteo[3] == 1 && conteo[4] == 1 && conteo[5] == 1) {
        es_escalera = true;
        alta_escalera = 5;
    }

    // ---------- 6) Lista de desempate ----------
    // Se recorren los numeros de 14 a 2, primero los que se repiten 4 veces,
    // luego 3, luego 2 y luego 1. Asi quedan primero las cartas que forman la
    // combinacion y despues los kickers, de mayor a menor.
    Resultado_mano r;
    for (int cantidad = 4; cantidad >= 1; cantidad--) {
        for (int n = 14; n >= 2; n--) {
            if (conteo[n] == cantidad && r.n_desempate < MAX_DESEMPATE) {
                r.desempate[r.n_desempate] = n;
                r.n_desempate++;
            }
        }
    }

    // ---------- 7) Decidir la categoria (de la mas fuerte a la mas debil) ----------
    if (es_escalera && es_color) {
        r.tipo = Tipo_mano::Escalera_color;
        r.desempate[0] = alta_escalera;    // en escaleras solo importa la carta alta
        r.n_desempate = 1;
    } else if (pokers == 1) {
        r.tipo = Tipo_mano::Poker;
    } else if (trios == 1 && pares == 1) {
        r.tipo = Tipo_mano::Full;
    } else if (es_color) {
        r.tipo = Tipo_mano::Color;
    } else if (es_escalera) {
        r.tipo = Tipo_mano::Escalera;
        r.desempate[0] = alta_escalera;
        r.n_desempate = 1;
    } else if (trios == 1) {
        r.tipo = Tipo_mano::Trio;
    } else if (pares == 2) {
        r.tipo = Tipo_mano::Doble_par;
    } else if (pares == 1) {
        r.tipo = Tipo_mano::Par;
    } else {
        r.tipo = Tipo_mano::Carta_alta;
    }
    return r;
}

Resultado_mano evaluar_omitiendo(Carta cartas[], int n, int omitir1, int omitir2) {
    Carta mano[5];
    int k = 0;                              // cuantas cartas llevamos copiadas
    for (int i = 0; i < n; i++) {
        if (i != omitir1 && i != omitir2 && k < 5) {
            mano[k] = cartas[i];
            k++;
        }
    }
    return identificar_mano(mano);
}

Resultado_mano mejor_mano(Carta cartas[], int n) {
    Resultado_mano mejor;                   // si n < 5 se devuelve "carta alta" vacia
    bool primera = true;

    if (n == 5) {
        return evaluar_omitiendo(cartas, n, -1, -1);
    }
    if (n == 6) {
        // quitar una carta cada vez: 6 combinaciones
        for (int a = 0; a < 6; a++) {
            Resultado_mano actual = evaluar_omitiendo(cartas, n, a, -1);
            if (primera || comparar(actual, mejor) > 0) {
                mejor = actual;
                primera = false;
            }
        }
        return mejor;
    }
    if (n == 7) {
        // quitar dos cartas cada vez: 21 combinaciones
        for (int a = 0; a < 6; a++) {
            for (int b = a + 1; b < 7; b++) {
                Resultado_mano actual = evaluar_omitiendo(cartas, n, a, b);
                if (primera || comparar(actual, mejor) > 0) {
                    mejor = actual;
                    primera = false;
                }
            }
        }
        return mejor;
    }
    return mejor;
}
