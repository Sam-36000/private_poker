// ============================================================
// mesa.h  -  La mesa: orquesta una mano completa de Texas Hold'em
// ------------------------------------------------------------
// Mesa guarda: mazo, cartas comunitarias, jugadores, dealer, fase y bote.
// Mesa NO imprime ni lee teclado (eso es de la Consola).
//
// Como se usa (lo hace main):
//   mesa.agregar_jugador(...);  mesa.configurar_ciegas(...);
//   while (mesa.iniciar_mano()) {
//       while (!mesa.mano_terminada()) {
//           while (!mesa.ronda_terminada()) {
//               ... pedir una Accion al jugador mesa.turno() ...
//               mesa.aplicar_accion(accion, motivo);
//           }
//           mesa.terminar_ronda();      // avanza de fase o hace el showdown
//       }
//       ... mostrar el resultado ...
//   }
//
// Orden de turnos:
//   - Pre-flop: empieza el jugador siguiente a la ciega grande.
//   - Flop, turn y river: empieza el primer jugador activo a la izquierda del dealer.
//   - Heads-up (2 jugadores): el dealer pone la ciega pequena.
// ============================================================
#pragma once
#include <string>
#include "02_core/tipos.h"
#include "02_core/carta.h"
#include "02_core/mazo.h"
#include "02_core/jugador.h"
#include "02_core/resultado_mano.h"
#include "03_apuestas/accion.h"
#include "03_apuestas/bote.h"
#include "03_apuestas/ronda_apuestas.h"

class Mesa {
public:
    Mesa();

    // ---- Preparar la partida ----
    bool agregar_jugador(std::string nombre, int fichas);  // false si la mesa esta llena
    void configurar_ciegas(int pequena, int grande);

    // ---- Avanzar el juego ----
    bool iniciar_mano();      // false si no hay al menos 2 jugadores con fichas
    bool ronda_terminada();   // true cuando ya no hay mas apuestas en esta ronda
    bool mano_terminada();    // true cuando la mano ya se resolvio y el bote se repartio
    void terminar_ronda();    // pasa a la siguiente fase, o resuelve la mano
    bool aplicar_accion(Accion accion, std::string& motivo);

    // ---- Consultas durante la mano ----
    int turno();                          // indice del jugador al que le toca
    bool accion_posible(Tipo_accion t);   // para mostrar solo opciones legales
    int falta_para_igualar();             // del jugador en turno
    int minimo_raise();
    int apuesta_actual();
    int ciega_grande();
    int n_jugadores();
    Jugador& jugador(int i);              // acceso al jugador i
    Carta comunitaria(int i);
    int n_comunitarias();
    Fase fase();
    int bote();                           // fichas en el bote
    int dealer();

    // ---- Consultas al terminar la mano ----
    int ganado(int i);                    // fichas que gano el jugador i
    bool jugo_la_mano(int i);             // true si participo (tenia fichas)
    bool llego_a_showdown(int i);         // true si mostro cartas
    bool hubo_showdown();                 // false si todos se retiraron menos uno
    Resultado_mano resultado(int i);      // su mejor mano (valido si llego_a_showdown)
    int jugadores_con_fichas();

private:
    Mazo mazo_;
    Carta comunitarias_[5];
    int n_comunitarias_;
    Jugador jugadores_[MAX_JUGADORES];
    int n_jugadores_;
    int dealer_;
    Fase fase_;
    Bote bote_;
    Ronda_apuestas ronda_;
    int ciega_pequena_;
    int ciega_grande_;
    bool mano_terminada_;
    bool hubo_showdown_;

    // datos de la ultima mano (para estadisticas y para mostrar resultados)
    int ganado_[MAX_JUGADORES];
    bool jugo_[MAX_JUGADORES];
    bool showdown_[MAX_JUGADORES];
    Resultado_mano resultados_[MAX_JUGADORES];

    int siguiente_participante(int desde);   // proximo asiento con jugador en esta mano
    int siguiente_activo(int desde);         // proximo jugador que puede actuar
    void repartir_comunitarias(int cantidad);
    void resolver(bool con_showdown);
};
