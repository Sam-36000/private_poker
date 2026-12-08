// Pruebas de manos completas con Mesa y acciones predefinidas (sin teclado).
#include <iostream>
#include <cstdlib>
#include <string>
#include "08_pruebas/ayuda_pruebas.h"
#include "04_juego/mesa.h"
using namespace std;

// Suma las fichas de todos los jugadores de la mesa (el bote debe estar vacio al terminar la mano).
int fichas_totales(Mesa& mesa) {
    int s = 0;
    for (int i = 0; i < mesa.n_jugadores(); i++) {
        s = s + mesa.jugador(i).fichas();
    }
    return s;
}

// Juega UNA mano completa. politica:
//   0 = todos pasan o igualan (llegan al showdown)
//   1 = el primero sube y todos los demas se retiran
//   2 = acciones al azar entre las legales
// Devuelve false si alguna accion considerada legal fue rechazada (inconsistencia).
bool jugar_mano(Mesa& mesa, int politica) {
    bool consistente = true;
    bool primera_accion = true;
    string motivo;
    while (!mesa.mano_terminada()) {
        while (!mesa.ronda_terminada()) {
            Accion accion = crear_accion(Tipo_accion::Check);

            if (politica == 0) {
                if (mesa.accion_posible(Tipo_accion::Call)) {
                    accion = crear_accion(Tipo_accion::Call);
                } else if (mesa.accion_posible(Tipo_accion::Check)) {
                    accion = crear_accion(Tipo_accion::Check);
                } else {
                    accion = crear_accion(Tipo_accion::All_in);
                }
            } else if (politica == 1) {
                if (primera_accion && mesa.accion_posible(Tipo_accion::Raise)) {
                    accion = crear_accion_con_monto(Tipo_accion::Raise, mesa.minimo_raise());
                } else if (mesa.accion_posible(Tipo_accion::Fold)) {
                    accion = crear_accion(Tipo_accion::Fold);
                } else {
                    accion = crear_accion(Tipo_accion::Check);
                }
            } else {
                // Elegir al azar una de las acciones posibles
                Tipo_accion todas[6] = { Tipo_accion::Check, Tipo_accion::Fold, Tipo_accion::Call,
                                         Tipo_accion::Bet, Tipo_accion::Raise, Tipo_accion::All_in };
                Tipo_accion posibles[6];
                int n = 0;
                for (int k = 0; k < 6; k++) {
                    if (mesa.accion_posible(todas[k])) {
                        posibles[n] = todas[k];
                        n++;
                    }
                }
                if (n == 0) {
                    return false;               // un jugador sin ninguna accion posible: error
                }
                Tipo_accion elegida = posibles[rand() % n];
                if (elegida == Tipo_accion::Bet) {
                    accion = crear_accion_con_monto(elegida, mesa.ciega_grande());
                } else if (elegida == Tipo_accion::Raise) {
                    accion = crear_accion_con_monto(elegida, mesa.minimo_raise());
                } else {
                    accion = crear_accion(elegida);
                }
            }

            if (!mesa.aplicar_accion(accion, motivo)) {
                consistente = false;            // accion_posible dijo que si, pero validar dijo que no
                return false;
            }
            primera_accion = false;
        }
        mesa.terminar_ronda();
    }
    return consistente;
}

int main() {
    srand(12345);

    cout << "== Mano completa hasta el showdown ==" << endl;
    Mesa mesa;
    mesa.agregar_jugador("A", 1000);
    mesa.agregar_jugador("B", 1000);
    mesa.agregar_jugador("C", 1000);
    mesa.configurar_ciegas(10, 20);
    comprobar(mesa.iniciar_mano(), "se puede iniciar la mano");
    comprobar(mesa.fase() == Fase::Pre_flop, "empieza en pre-flop");
    comprobar(mesa.bote() == 30, "las ciegas ya estan en el bote (10 + 20)");
    comprobar(mesa.jugador(0).n_cartas() == 2 && mesa.jugador(2).n_cartas() == 2, "cada jugador recibio 2 cartas");
    comprobar(jugar_mano(mesa, 0), "todos igualan hasta el final sin errores");
    comprobar(mesa.mano_terminada() && mesa.hubo_showdown(), "la mano termino en showdown");
    comprobar(mesa.n_comunitarias() == 5, "se repartieron las 5 comunitarias");
    comprobar(fichas_totales(mesa) == 3000, "no se pierde ni se crea ninguna ficha (3000 en total)");

    cout << endl << "== Todos se retiran ==" << endl;
    Mesa mesa2;
    mesa2.agregar_jugador("A", 1000);
    mesa2.agregar_jugador("B", 1000);
    mesa2.agregar_jugador("C", 1000);
    mesa2.iniciar_mano();
    comprobar(jugar_mano(mesa2, 1), "uno sube y los demas se retiran");
    comprobar(mesa2.mano_terminada() && !mesa2.hubo_showdown(), "termina sin showdown");
    int ganadores = 0;
    for (int i = 0; i < 3; i++) {
        if (mesa2.ganado(i) > 0) { ganadores++; }
    }
    comprobar(ganadores == 1, "hay un unico ganador");
    comprobar(fichas_totales(mesa2) == 3000, "se conservan las 3000 fichas");

    cout << endl << "== Heads-up (2 jugadores) ==" << endl;
    Mesa mesa3;
    mesa3.agregar_jugador("A", 500);
    mesa3.agregar_jugador("B", 500);
    mesa3.iniciar_mano();
    comprobar(mesa3.bote() == 30, "heads-up: ciegas 10 + 20");
    comprobar(mesa3.jugador(mesa3.dealer()).apuesta_ronda() == 10, "el dealer pone la ciega pequena");
    comprobar(mesa3.turno() == mesa3.dealer(), "pre-flop actua primero el dealer");
    comprobar(jugar_mano(mesa3, 0), "se juega la mano completa");
    comprobar(fichas_totales(mesa3) == 1000, "se conservan las 1000 fichas");

    cout << endl << "== Todos all-in: salta directo al showdown ==" << endl;
    Mesa mesa4;
    mesa4.agregar_jugador("A", 300);
    mesa4.agregar_jugador("B", 500);
    mesa4.agregar_jugador("C", 700);
    mesa4.iniciar_mano();
    string motivo;
    // cada jugador va all-in cuando le toca
    while (!mesa4.ronda_terminada()) {
        mesa4.aplicar_accion(crear_accion(Tipo_accion::All_in), motivo);
    }
    mesa4.terminar_ronda();                       // flop
    comprobar(mesa4.ronda_terminada(), "tras el all-in nadie puede apostar mas");
    while (!mesa4.mano_terminada()) {
        mesa4.terminar_ronda();
    }
    comprobar(mesa4.hubo_showdown() && mesa4.n_comunitarias() == 5, "showdown con las 5 comunitarias");
    comprobar(fichas_totales(mesa4) == 1500, "se conservan las 1500 fichas (botes laterales)");

    cout << endl << "== Prueba de esfuerzo: 400 manos con acciones al azar ==" << endl;
    bool todo_ok = true;
    bool fichas_ok = true;
    int manos = 0;
    for (int partida = 0; partida < 40; partida++) {
        Mesa m;
        int n = 2 + rand() % 7;                   // entre 2 y 8 jugadores
        for (int i = 0; i < n; i++) {
            m.agregar_jugador("J" + to_string(i), 200 + 100 * (rand() % 8));
        }
        int total = fichas_totales(m);
        int intentos = 0;
        while (intentos < 10 && m.iniciar_mano()) {
            if (!jugar_mano(m, 2)) {
                todo_ok = false;
            }
            if (fichas_totales(m) != total) {
                fichas_ok = false;
            }
            manos++;
            intentos++;
        }
    }
    cout << "  (se jugaron " << manos << " manos)" << endl;
    comprobar(todo_ok, "ninguna accion 'posible' fue rechazada y ningun jugador quedo bloqueado");
    comprobar(fichas_ok, "las fichas totales se conservaron en TODAS las manos");

    return resumen();
}
