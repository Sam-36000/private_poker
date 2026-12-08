// ============================================================
// estadisticas.h  -  Datos acumulados de una cuenta (struct: solo datos)
// ------------------------------------------------------------
// mejor_mano se guarda como CODIGO NUMERICO FIJO (0 = Carta_alta ...
// 8 = Escalera_color, -1 = todavia ninguna). No se guarda el texto
// ni el enum directamente: si algun dia cambia el orden del enum,
// los archivos viejos seguirian leyendose bien.
// ============================================================
#pragma once

struct Estadisticas {
    int manos_jugadas = 0;
    int manos_ganadas = 0;
    int partidas_jugadas = 0;
    int partidas_ganadas = 0;
    int mayor_bote = 0;        // mayor cantidad de fichas ganada en una sola mano
    int mejor_mano = -1;       // codigo de la mejor mano lograda en un showdown
    int balance = 0;           // fichas ganadas menos fichas perdidas (puede ser negativo)
};

// Actualiza las estadisticas al terminar UNA mano.
//   ganado         : fichas que gano en la mano
//   aportado       : fichas que puso en la mano
//   llego_showdown : si mostro cartas
//   codigo_mano    : codigo de su mano (solo cuenta si llego al showdown)
void registrar_mano(Estadisticas& e, int ganado, int aportado, bool llego_showdown, int codigo_mano);

// Actualiza las estadisticas al terminar una PARTIDA (cuando se levantan de la mesa).
void registrar_partida(Estadisticas& e, bool gano);
