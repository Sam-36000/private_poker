// ============================================================
// tipos.h  -  Enumerados y constantes compartidas por TODO el proyecto
// ------------------------------------------------------------
// - Solo UNA persona modifica este archivo (lo incluyen todos).
// - No tiene .cpp: los enumerados y las constantes no llevan codigo.
// - No usa vector: todo se guarda en arreglos de tamano fijo.
// ============================================================
#pragma once

// ---------- Constantes (maximos de los arreglos) ----------
const int MAX_JUGADORES = 9;    // maximo de jugadores en una mesa
const int MIN_JUGADORES = 2;    // minimo para jugar (2 = heads-up)
const int MAX_CUENTAS   = 100;  // maximo de cuentas registradas
const int MAX_DESEMPATE = 5;    // una mano tiene 5 cartas
const int CARTAS_MAZO   = 52;   // cartas de una baraja
const int SALDO_INICIAL = 5000; // saldo de una cuenta nueva

// ---------- Enumerados ----------

// Palo de una carta. Se compara solo con == (ningun palo vale mas).
enum class Palo { Treboles, Diamantes, Corazones, Picas };

// Categoria de una mano.
// IMPORTANTE: el ORDEN va de menor a mayor fuerza.
// Asi "a gana a b" se resuelve comparando con < y >.
// NO cambiar el orden sin avisar al equipo.
enum class Tipo_mano {
    Carta_alta,      // 0
    Par,             // 1
    Doble_par,       // 2
    Trio,            // 3
    Escalera,        // 4
    Color,           // 5
    Full,            // 6
    Poker,           // 7
    Escalera_color   // 8  (la escalera real es Escalera_color con carta alta 14)
};

// Lo que un jugador QUIERE hacer en su turno.
enum class Tipo_accion { Check, Fold, Call, Bet, Raise, All_in };

// Situacion de un jugador en la mano actual.
enum class Estado_jugador { Activo, Retirado, All_in };

// Momento de la mano en que estamos.
enum class Fase { Pre_flop, Flop, Turn, River, Showdown };
