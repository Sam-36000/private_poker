#include "04_juego/mesa.h"
#include "02_core/evaluador.h"
using namespace std;

Mesa::Mesa() {
    n_comunitarias_ = 0;
    n_jugadores_ = 0;
    dealer_ = -1;                 // -1: todavia no hay dealer; la primera mano elige el asiento 0
    fase_ = Fase::Pre_flop;
    ciega_pequena_ = 10;
    ciega_grande_ = 20;
    mano_terminada_ = true;       // no hay mano en curso
    hubo_showdown_ = false;
    for (int i = 0; i < MAX_JUGADORES; i++) {
        ganado_[i] = 0;
        jugo_[i] = false;
        showdown_[i] = false;
    }
}

bool Mesa::agregar_jugador(string nombre, int fichas) {
    if (n_jugadores_ >= MAX_JUGADORES) {
        return false;
    }
    jugadores_[n_jugadores_].inicializar(nombre, fichas);
    n_jugadores_++;
    return true;
}

void Mesa::configurar_ciegas(int pequena, int grande) {
    ciega_pequena_ = pequena;
    ciega_grande_ = grande;
}

int Mesa::jugadores_con_fichas() {
    int cuenta = 0;
    for (int i = 0; i < n_jugadores_; i++) {
        if (jugadores_[i].fichas() > 0) {
            cuenta++;
        }
    }
    return cuenta;
}

int Mesa::siguiente_participante(int desde) {
    // Recorre los asientos hacia la izquierda (indices crecientes, dando la vuelta).
    for (int k = 1; k <= n_jugadores_; k++) {
        int indice = (desde + k) % n_jugadores_;
        if (jugo_[indice]) {
            return indice;
        }
    }
    return desde;
}

int Mesa::siguiente_activo(int desde) {
    for (int k = 1; k <= n_jugadores_; k++) {
        int indice = (desde + k) % n_jugadores_;
        if (jugadores_[indice].estado() == Estado_jugador::Activo) {
            return indice;
        }
    }
    return desde;
}

bool Mesa::iniciar_mano() {
    if (jugadores_con_fichas() < MIN_JUGADORES) {
        return false;                         // fin de la partida
    }

    // ---- 1) Reiniciar todo ----
    mano_terminada_ = false;
    hubo_showdown_ = false;
    n_comunitarias_ = 0;
    bote_.vaciar();
    int participantes = 0;
    for (int i = 0; i < n_jugadores_; i++) {
        jugadores_[i].nueva_mano();
        ganado_[i] = 0;
        showdown_[i] = false;
        resultados_[i] = Resultado_mano();
        jugo_[i] = (jugadores_[i].fichas() > 0);
        if (jugo_[i]) {
            participantes++;
        } else {
            jugadores_[i].retirarse();        // sin fichas: no juega esta mano
        }
    }

    // ---- 2) Barajar y rotar el dealer ----
    mazo_.barajar();
    dealer_ = siguiente_participante(dealer_);

    // ---- 3) Ciegas: son las PRIMERAS APUESTAS del pre-flop ----
    // (quedan registradas en apuesta_ronda y total_aportado, y no se reinician)
    int pequena;
    int grande;
    if (participantes == 2) {
        pequena = dealer_;                    // heads-up: el dealer pone la ciega pequena
        grande = siguiente_participante(dealer_);
    } else {
        pequena = siguiente_participante(dealer_);
        grande = siguiente_participante(pequena);
    }
    bote_.agregar(jugadores_[pequena].poner_hasta(ciega_pequena_));
    bote_.agregar(jugadores_[grande].poner_hasta(ciega_grande_));

    // ---- 4) Repartir 2 cartas privadas a cada participante ----
    for (int i = 0; i < n_jugadores_; i++) {
        if (jugo_[i]) {
            jugadores_[i].recibir_carta(mazo_.repartir());
            jugadores_[i].recibir_carta(mazo_.repartir());
        }
    }

    // ---- 5) Empezar la ronda de apuestas del pre-flop ----
    fase_ = Fase::Pre_flop;
    int primero = siguiente_activo(grande);   // el jugador siguiente a la ciega grande
    ronda_.iniciar(jugadores_, n_jugadores_, primero, ciega_grande_);
    return true;
}

bool Mesa::ronda_terminada() {
    return ronda_.terminada(jugadores_);
}

bool Mesa::mano_terminada() {
    return mano_terminada_;
}

bool Mesa::aplicar_accion(Accion accion, string& motivo) {
    return ronda_.aplicar(jugadores_, accion, bote_, motivo);
}

void Mesa::repartir_comunitarias(int cantidad) {
    for (int k = 0; k < cantidad; k++) {
        if (n_comunitarias_ < 5) {
            comunitarias_[n_comunitarias_] = mazo_.repartir();
            n_comunitarias_++;
        }
    }
}

void Mesa::terminar_ronda() {
    // Si todos menos uno se retiraron, esa persona gana sin mostrar cartas.
    if (ronda_.contar_en_mano(jugadores_) <= 1) {
        resolver(false);
        return;
    }
    // Despues del river viene el showdown.
    if (fase_ == Fase::River) {
        resolver(true);
        return;
    }

    // Avanzar de fase y repartir las cartas comunitarias que correspondan.
    switch (fase_) {
        case Fase::Pre_flop:
            fase_ = Fase::Flop;
            repartir_comunitarias(3);
            break;
        case Fase::Flop:
            fase_ = Fase::Turn;
            repartir_comunitarias(1);
            break;
        case Fase::Turn:
            fase_ = Fase::River;
            repartir_comunitarias(1);
            break;
        default:
            break;
    }

    // Al cambiar de fase, el dinero ya esta en el bote y la apuesta de la ronda vuelve a 0.
    // (total_aportado NO se reinicia: se necesita para los botes laterales.)
    for (int i = 0; i < n_jugadores_; i++) {
        jugadores_[i].nueva_fase();
    }
    int primero = siguiente_activo(dealer_);  // primer activo a la izquierda del dealer
    ronda_.iniciar(jugadores_, n_jugadores_, primero, ciega_grande_);
    // Si nadie puede apostar (todos all-in), ronda_terminada() sera true enseguida
    // y el ciclo de main llegara solo hasta el showdown.
}

void Mesa::resolver(bool con_showdown) {
    hubo_showdown_ = con_showdown;
    if (con_showdown) {
        // Cada jugador que sigue en la mano forma su mejor mano de 5 entre sus 7 cartas.
        for (int i = 0; i < n_jugadores_; i++) {
            if (jugadores_[i].esta_en_mano()) {
                Carta siete[7];
                siete[0] = jugadores_[i].carta(0);
                siete[1] = jugadores_[i].carta(1);
                for (int k = 0; k < 5; k++) {
                    siete[2 + k] = comunitarias_[k];
                }
                resultados_[i] = mejor_mano(siete, 7);
                showdown_[i] = true;
            }
        }
    }
    bote_.repartir(jugadores_, n_jugadores_, resultados_, dealer_, ganado_);
    fase_ = Fase::Showdown;
    mano_terminada_ = true;
}

// ---------------- Consultas ----------------
int Mesa::turno()                    { return ronda_.turno(); }
bool Mesa::accion_posible(Tipo_accion t) { return ronda_.accion_posible(jugadores_, t); }
int Mesa::falta_para_igualar()       { return ronda_.falta_para_igualar(jugadores_); }
int Mesa::minimo_raise()             { return ronda_.minimo_raise(); }
int Mesa::apuesta_actual()           { return ronda_.apuesta_actual(); }
int Mesa::ciega_grande()             { return ciega_grande_; }
int Mesa::n_jugadores()              { return n_jugadores_; }
Jugador& Mesa::jugador(int i)        { return jugadores_[i]; }
Carta Mesa::comunitaria(int i)       { return comunitarias_[i]; }
int Mesa::n_comunitarias()           { return n_comunitarias_; }
Fase Mesa::fase()                    { return fase_; }
int Mesa::bote()                     { return bote_.total(); }
int Mesa::dealer()                   { return dealer_; }
int Mesa::ganado(int i)              { return ganado_[i]; }
bool Mesa::jugo_la_mano(int i)       { return jugo_[i]; }
bool Mesa::llego_a_showdown(int i)   { return showdown_[i]; }
bool Mesa::hubo_showdown()           { return hubo_showdown_; }
Resultado_mano Mesa::resultado(int i){ return resultados_[i]; }
