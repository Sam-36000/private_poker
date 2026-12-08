#include "03_apuestas/estado_ronda.h"

int calcular_minimo_raise(Estado_ronda& estado) {
    return estado.apuesta_actual + estado.ultima_subida;
}
