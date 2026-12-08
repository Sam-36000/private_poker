// ============================================================
// jugador.h  -  Un jugador durante UNA partida
// ------------------------------------------------------------
// Por que es una CLASE: las fichas no pueden quedar negativas ni
// ponerse mas fichas de las que se tienen. Eso lo garantiza
// poner_hasta(), la UNICA funcion que calcula "objetivo - apuesta".
//
// Diferencia con Cuenta: la Cuenta es permanente (saldo, estadisticas);
// el Jugador solo existe mientras dura la partida.
// ============================================================
#pragma once
#include <string>
#include "02_core/carta.h"
#include "02_core/tipos.h"

class Jugador {
public:
    Jugador();                                           // necesario para crear arreglos de Jugador
    void inicializar(std::string nombre, int fichas);    // se llama al sentar al jugador

    // Pone fichas hasta que su apuesta de la ronda llegue a 'objetivo'.
    // Devuelve cuantas fichas salieron realmente de su pila.
    // Si no le alcanzan, pone todas y queda All_in.
    int poner_hasta(int objetivo);

    void sumar_fichas(int cantidad);   // al ganar un bote
    void retirarse();                  // pasa a Retirado
    void nueva_fase();                 // apuesta_ronda vuelve a 0
    void nueva_mano();                 // reinicia ronda, total, estado y cartas
    void recibir_carta(Carta c);       // guarda una carta privada (maximo 2)

    // Consultas (solo leen)
    std::string nombre();
    int fichas();
    int apuesta_ronda();     // lo puesto en la ronda actual (se reinicia cada fase)
    int total_aportado();    // lo puesto en toda la mano (se reinicia cada mano)
    Estado_jugador estado();
    Carta carta(int i);      // carta privada numero i (0 o 1)
    int n_cartas();
    bool esta_en_mano();     // true si es Activo o All_in (no se ha retirado)

private:
    std::string nombre_;
    int fichas_;
    int apuesta_ronda_;
    int total_aportado_;
    Estado_jugador estado_;
    Carta mano_[2];
    int n_cartas_;
};
