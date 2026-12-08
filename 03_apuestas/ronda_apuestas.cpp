#include "03_apuestas/ronda_apuestas.h"
using namespace std;

Ronda_apuestas::Ronda_apuestas() {
    n_ = 0;
}

void Ronda_apuestas::iniciar(Jugador jugadores[], int n, int primer_turno, int ciega_grande) {
    n_ = n;
    estado_.ciega_grande = ciega_grande;
    estado_.ultima_subida = ciega_grande;   // la primera subida minima es de una ciega grande

    // La apuesta a igualar es la mayor apuesta que ya haya en la ronda.
    estado_.apuesta_actual = 0;
    for (int i = 0; i < n_; i++) {
        if (jugadores[i].apuesta_ronda() > estado_.apuesta_actual) {
            estado_.apuesta_actual = jugadores[i].apuesta_ronda();
        }
    }

    // Todos los jugadores Activos empiezan pendientes
    // (incluida la ciega grande: conserva su derecho a actuar).
    for (int i = 0; i < n_; i++) {
        estado_.pendiente[i] = (jugadores[i].estado() == Estado_jugador::Activo);
    }

    estado_.turno = primer_turno;
    if (!estado_.pendiente[estado_.turno]) {
        siguiente_turno(jugadores);
    }
}

int Ronda_apuestas::turno()          { return estado_.turno; }
int Ronda_apuestas::apuesta_actual() { return estado_.apuesta_actual; }
int Ronda_apuestas::ciega_grande()   { return estado_.ciega_grande; }
int Ronda_apuestas::minimo_raise()   { return calcular_minimo_raise(estado_); }

int Ronda_apuestas::falta_para_igualar(Jugador jugadores[]) {
    return estado_.apuesta_actual - jugadores[estado_.turno].apuesta_ronda();
}

int Ronda_apuestas::contar_en_mano(Jugador jugadores[]) {
    int cuenta = 0;
    for (int i = 0; i < n_; i++) {
        if (jugadores[i].esta_en_mano()) {
            cuenta++;
        }
    }
    return cuenta;
}

bool Ronda_apuestas::accion_posible(Jugador jugadores[], Tipo_accion tipo) {
    Jugador& j = jugadores[estado_.turno];
    if (j.estado() != Estado_jugador::Activo) {
        return false;
    }
    int falta = falta_para_igualar(jugadores);
    switch (tipo) {
        case Tipo_accion::Check:
            return falta == 0;
        case Tipo_accion::Fold:
            return falta > 0;
        case Tipo_accion::Call:
            // si no le alcanzan las fichas para igualar, debe usar All_in
            return falta > 0 && falta < j.fichas();
        case Tipo_accion::Bet:
            return estado_.apuesta_actual == 0 && j.fichas() >= estado_.ciega_grande;
        case Tipo_accion::Raise:
            return estado_.apuesta_actual > 0 && j.apuesta_ronda() + j.fichas() >= minimo_raise();
        case Tipo_accion::All_in:
            return j.fichas() > 0;
    }
    return false;
}

bool Ronda_apuestas::validar(Jugador jugadores[], Accion accion, string& motivo) {
    Jugador& j = jugadores[estado_.turno];
    if (j.estado() != Estado_jugador::Activo) {
        motivo = "Ese jugador no puede actuar.";
        return false;
    }
    int falta = falta_para_igualar(jugadores);

    switch (accion.tipo) {
        case Tipo_accion::Check:
            if (falta > 0) {
                motivo = "No puedes pasar: hay una apuesta por igualar.";
                return false;
            }
            break;

        case Tipo_accion::Fold:
            if (falta == 0) {
                motivo = "No hace falta retirarse: puedes pasar (Check).";
                return false;
            }
            break;

        case Tipo_accion::Call:
            if (falta == 0) {
                motivo = "No hay nada que igualar: usa Check.";
                return false;
            }
            if (falta >= j.fichas()) {
                motivo = "No te alcanzan las fichas para igualar: usa All-in o Fold.";
                return false;
            }
            break;

        case Tipo_accion::Bet:
            if (estado_.apuesta_actual > 0) {
                motivo = "Ya hay una apuesta: usa Raise.";
                return false;
            }
            if (accion.monto < estado_.ciega_grande) {
                motivo = "La apuesta minima es " + to_string(estado_.ciega_grande) + ".";
                return false;
            }
            if (accion.monto > j.fichas()) {
                motivo = "No tienes tantas fichas.";
                return false;
            }
            break;

        case Tipo_accion::Raise:
            if (estado_.apuesta_actual == 0) {
                motivo = "No hay apuesta que subir: usa Bet.";
                return false;
            }
            if (accion.monto < minimo_raise()) {
                motivo = "La subida minima es llegar a " + to_string(minimo_raise()) + ".";
                return false;
            }
            // monto es el TOTAL de la ronda; lo que sale de la pila es monto - apuesta_ronda
            if (accion.monto - j.apuesta_ronda() > j.fichas()) {
                motivo = "No tienes tantas fichas.";
                return false;
            }
            break;

        case Tipo_accion::All_in:
            if (j.fichas() <= 0) {
                motivo = "No te quedan fichas.";
                return false;
            }
            break;
    }
    return true;
}

bool Ronda_apuestas::aplicar(Jugador jugadores[], Accion accion, Bote& bote, string& motivo) {
    if (!validar(jugadores, accion, motivo)) {
        return false;                       // accion invalida: no se cambia nada
    }
    int actual = estado_.turno;
    Jugador& j = jugadores[actual];
    int puestas = 0;                        // fichas que salen de la pila en esta accion

    switch (accion.tipo) {
        case Tipo_accion::Check:
            break;
        case Tipo_accion::Fold:
            j.retirarse();
            break;
        case Tipo_accion::Call:
            puestas = j.poner_hasta(estado_.apuesta_actual);
            break;
        case Tipo_accion::Bet:
            puestas = j.poner_hasta(accion.monto);
            break;
        case Tipo_accion::Raise:
            puestas = j.poner_hasta(accion.monto);
            break;
        case Tipo_accion::All_in:
            puestas = j.poner_hasta(j.apuesta_ronda() + j.fichas());
            break;
    }

    bote.agregar(puestas);
    estado_.pendiente[actual] = false;      // ya actuo

    // Si su apuesta quedo por encima de la apuesta actual, es una subida
    if (j.apuesta_ronda() > estado_.apuesta_actual) {
        registrar_subida(jugadores, actual, j.apuesta_ronda());
    }

    siguiente_turno(jugadores);
    return true;
}

void Ronda_apuestas::registrar_subida(Jugador jugadores[], int quien, int nuevo_total) {
    int subida = nuevo_total - estado_.apuesta_actual;
    bool completa = (subida >= estado_.ultima_subida);

    estado_.apuesta_actual = nuevo_total;
    if (completa) {
        estado_.ultima_subida = subida;     // una subida completa fija la nueva subida minima
    }

    for (int i = 0; i < n_; i++) {
        if (i != quien && jugadores[i].estado() == Estado_jugador::Activo) {
            if (completa) {
                // Subida completa: TODOS los demas vuelven a quedar pendientes
                estado_.pendiente[i] = true;
            } else if (jugadores[i].apuesta_ronda() < estado_.apuesta_actual) {
                // All-in corto (menor a la subida minima): no reabre la ronda;
                // solo deben actuar quienes ahora les falta igualar.
                // (Simplificacion: no se les prohibe volver a subir.)
                estado_.pendiente[i] = true;
            }
        }
    }
}

void Ronda_apuestas::siguiente_turno(Jugador jugadores[]) {
    // Busca, a partir del siguiente asiento, al primer jugador pendiente.
    // Los retirados y los all-in nunca estan pendientes, asi que se saltan solos.
    for (int k = 1; k <= n_; k++) {
        int indice = (estado_.turno + k) % n_;
        if (estado_.pendiente[indice] && jugadores[indice].estado() == Estado_jugador::Activo) {
            estado_.turno = indice;
            return;
        }
    }
}

bool Ronda_apuestas::terminada(Jugador jugadores[]) {
    // 1) Si solo queda uno (o nadie) en la mano, no hay nada mas que apostar
    if (contar_en_mano(jugadores) <= 1) {
        return true;
    }
    // 2) Si nadie esta pendiente, la ronda termino
    int pendientes = 0;
    for (int i = 0; i < n_; i++) {
        if (estado_.pendiente[i]) {
            pendientes++;
        }
    }
    if (pendientes == 0) {
        return true;
    }
    // 3) Si solo un jugador puede actuar y ya igualo, tampoco hay mas apuestas
    //    (los demas estan all-in): se pasa directo a la siguiente fase.
    int activos = 0;
    int unico = -1;
    for (int i = 0; i < n_; i++) {
        if (jugadores[i].estado() == Estado_jugador::Activo) {
            activos++;
            unico = i;
        }
    }
    if (activos == 0) {
        return true;
    }
    if (activos == 1 && jugadores[unico].apuesta_ronda() >= estado_.apuesta_actual) {
        return true;
    }
    return false;
}
