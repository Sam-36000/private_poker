// ============================================================
// ronda_apuestas.h  -  Las reglas de UNA ronda de apuestas
// ------------------------------------------------------------
// Aqui viven las reglas mas delicadas del proyecto:
// validar acciones, aplicarlas, pasar el turno y decidir cuando
// termina la ronda.
//
// - NO imprime ni lee teclado: recibe acciones ya armadas.
// - NO guarda los jugadores: cada funcion recibe el arreglo.
//
// Como se sabe cuando termina la ronda: con la lista 'pendiente'.
//   * Al empezar, todos los jugadores Activos estan pendientes.
//   * Cada jugador que actua deja de estar pendiente.
//   * Si alguien SUBE, los demas vuelven a quedar pendientes.
//   * La ronda termina cuando nadie esta pendiente.
// (Un simple contador de turnos NO sirve: una subida obliga a
//  todos a volver a actuar.)
// ============================================================
#pragma once
#include <string>
#include "02_core/jugador.h"
#include "03_apuestas/accion.h"
#include "03_apuestas/estado_ronda.h"
#include "03_apuestas/bote.h"

class Ronda_apuestas {
public:
    Ronda_apuestas();

    // Prepara una ronda nueva.
    //   primer_turno: indice del jugador que actua primero
    //   ciega_grande: minimo de una apuesta
    // La apuesta a igualar sale de lo que los jugadores ya pusieron en la
    // ronda (las ciegas en el pre-flop; 0 en flop, turn y river).
    void iniciar(Jugador jugadores[], int n, int primer_turno, int ciega_grande);

    // ---- Consultas ----
    int turno();                                  // indice del jugador al que le toca
    int apuesta_actual();                         // lo que hay que igualar
    int ciega_grande();
    int minimo_raise();                           // menor total al que se puede subir
    int falta_para_igualar(Jugador jugadores[]);  // fichas que le faltan al jugador en turno

    // Dice si un TIPO de accion esta disponible para el jugador en turno
    // (la consola la usa para mostrar solo las opciones legales).
    bool accion_posible(Jugador jugadores[], Tipo_accion tipo);

    // ---- Reglas ----
    // Valida una accion. Si es invalida devuelve false y explica por que en 'motivo'.
    bool validar(Jugador jugadores[], Accion accion, std::string& motivo);

    // Valida y, si es legal, la aplica (mueve fichas, actualiza el bote y el estado).
    // Devuelve false (sin cambiar nada) si la accion es invalida.
    bool aplicar(Jugador jugadores[], Accion accion, Bote& bote, std::string& motivo);

    // true cuando ya no hay mas apuestas posibles en esta ronda.
    bool terminada(Jugador jugadores[]);

    // Cuantos jugadores siguen en la mano (Activos + All_in).
    int contar_en_mano(Jugador jugadores[]);

private:
    Estado_ronda estado_;
    int n_;                                       // cantidad de jugadores de la mesa

    void siguiente_turno(Jugador jugadores[]);                       // pasa al proximo pendiente
    void registrar_subida(Jugador jugadores[], int quien, int nuevo_total);
};
