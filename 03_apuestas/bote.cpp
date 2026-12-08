#include "03_apuestas/bote.h"

Bote::Bote() {
    total_ = 0;
}

void Bote::agregar(int fichas) {
    total_ = total_ + fichas;
}

int Bote::total() {
    return total_;
}

void Bote::vaciar() {
    total_ = 0;
}

void Bote::repartir(Jugador jugadores[], int n, Resultado_mano resultados[], int dealer, int ganado[]) {
    // restante[i] = fichas de i que todavia no se han repartido en ninguna capa
    int restante[MAX_JUGADORES];
    for (int i = 0; i < n; i++) {
        restante[i] = jugadores[i].total_aportado();
        ganado[i] = 0;
    }

    // Cada vuelta del ciclo reparte UNA capa del bote.
    while (true) {
        // 1) El nivel de la capa es el menor aporte pendiente entre los que siguen en la mano.
        int nivel = 0;
        for (int i = 0; i < n; i++) {
            if (jugadores[i].esta_en_mano() && restante[i] > 0) {
                if (nivel == 0 || restante[i] < nivel) {
                    nivel = restante[i];
                }
            }
        }
        if (nivel == 0) {
            break;                      // ya no queda nada por repartir
        }

        // 2) Armar la capa: cada jugador (incluso los retirados) aporta hasta 'nivel'.
        //    Pueden ganarla solo los que siguen en la mano Y aportaron a esta capa.
        int capa = 0;
        bool participa[MAX_JUGADORES];
        for (int i = 0; i < n; i++) {
            participa[i] = jugadores[i].esta_en_mano() && restante[i] > 0;
            int tomar = restante[i];
            if (tomar > nivel) {
                tomar = nivel;
            }
            capa = capa + tomar;
            restante[i] = restante[i] - tomar;
        }

        // 3) Buscar la mejor mano entre los participantes.
        int mejor = -1;
        for (int i = 0; i < n; i++) {
            if (participa[i]) {
                if (mejor == -1 || comparar(resultados[i], resultados[mejor]) > 0) {
                    mejor = i;
                }
            }
        }

        // 4) Ganadores = los que empatan con la mejor mano.
        bool gana[MAX_JUGADORES];
        int n_ganadores = 0;
        for (int i = 0; i < n; i++) {
            gana[i] = false;
            if (participa[i] && (i == mejor || comparar(resultados[i], resultados[mejor]) == 0)) {
                gana[i] = true;
                n_ganadores++;
            }
        }

        // 5) Dividir la capa en partes iguales; el sobrante se da de a 1 ficha
        //    empezando por el primer ganador a la izquierda del dealer.
        int parte = capa / n_ganadores;
        int sobrante = capa % n_ganadores;
        for (int i = 0; i < n; i++) {
            if (gana[i]) {
                ganado[i] = ganado[i] + parte;
            }
        }
        int k = 1;
        while (sobrante > 0 && k <= n) {
            int indice = (dealer + k) % n;
            if (gana[indice]) {
                ganado[indice]++;
                sobrante--;
            }
            k++;
        }
    }

    // Pagar a cada jugador lo que gano y dejar el bote vacio.
    for (int i = 0; i < n; i++) {
        if (ganado[i] > 0) {
            jugadores[i].sumar_fichas(ganado[i]);
        }
    }
    total_ = 0;
}
