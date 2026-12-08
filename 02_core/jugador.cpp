#include "02_core/jugador.h"
using namespace std;

Jugador::Jugador() {
    nombre_ = "";
    fichas_ = 0;
    apuesta_ronda_ = 0;
    total_aportado_ = 0;
    estado_ = Estado_jugador::Activo;
    n_cartas_ = 0;
}

void Jugador::inicializar(string nombre, int fichas) {
    nombre_ = nombre;
    fichas_ = fichas;
    apuesta_ronda_ = 0;
    total_aportado_ = 0;
    estado_ = Estado_jugador::Activo;
    n_cartas_ = 0;
}

int Jugador::poner_hasta(int objetivo) {
    // Cuanto falta para llegar al objetivo. ESTA es la unica resta de este tipo en el proyecto.
    int falta = objetivo - apuesta_ronda_;
    if (falta <= 0) {
        return 0;                      // ya estaba en el objetivo (o por encima)
    }
    if (falta > fichas_) {
        falta = fichas_;               // no alcanza: pone todo lo que tiene
    }
    fichas_ = fichas_ - falta;
    apuesta_ronda_ = apuesta_ronda_ + falta;
    total_aportado_ = total_aportado_ + falta;
    if (fichas_ == 0) {
        estado_ = Estado_jugador::All_in;
    }
    return falta;
}

void Jugador::sumar_fichas(int cantidad) {
    fichas_ = fichas_ + cantidad;
}

void Jugador::retirarse() {
    estado_ = Estado_jugador::Retirado;
}

void Jugador::nueva_fase() {
    apuesta_ronda_ = 0;                // total_aportado NO se toca
}

void Jugador::nueva_mano() {
    apuesta_ronda_ = 0;
    total_aportado_ = 0;
    estado_ = Estado_jugador::Activo;  // Mesa retira a quien no tenga fichas
    n_cartas_ = 0;
}

void Jugador::recibir_carta(Carta c) {
    if (n_cartas_ < 2) {
        mano_[n_cartas_] = c;
        n_cartas_++;
    }
}

string Jugador::nombre()        { return nombre_; }
int Jugador::fichas()           { return fichas_; }
int Jugador::apuesta_ronda()    { return apuesta_ronda_; }
int Jugador::total_aportado()   { return total_aportado_; }
Estado_jugador Jugador::estado(){ return estado_; }
Carta Jugador::carta(int i)     { return mano_[i]; }
int Jugador::n_cartas()         { return n_cartas_; }

bool Jugador::esta_en_mano() {
    return estado_ == Estado_jugador::Activo || estado_ == Estado_jugador::All_in;
}
