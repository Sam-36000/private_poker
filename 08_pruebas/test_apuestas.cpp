// Pruebas de la ronda de apuestas con escenarios armados a mano (sin teclado).
#include <iostream>
#include <string>
#include "08_pruebas/ayuda_pruebas.h"
#include "03_apuestas/ronda_apuestas.h"
using namespace std;

// Prepara un pre-flop de 3 jugadores: A(0) dealer, B(1) ciega pequena 10, C(2) ciega grande 20.
// Empieza actuando A. Ciega grande = 20.
void preparar_preflop(Jugador j[], Ronda_apuestas& ronda, Bote& bote, int fichas_a, int fichas_b, int fichas_c) {
    j[0].inicializar("A", fichas_a);
    j[1].inicializar("B", fichas_b);
    j[2].inicializar("C", fichas_c);
    bote.vaciar();
    bote.agregar(j[1].poner_hasta(10));
    bote.agregar(j[2].poner_hasta(20));
    ronda.iniciar(j, 3, 0, 20);
}

// Prepara una ronda post-flop (nadie ha apostado)
void preparar_postflop(Jugador j[], Ronda_apuestas& ronda, Bote& bote, int fa, int fb, int fc) {
    j[0].inicializar("A", fa);
    j[1].inicializar("B", fb);
    j[2].inicializar("C", fc);
    bote.vaciar();
    ronda.iniciar(j, 3, 0, 20);
}

int main() {
    Jugador j[3];
    Ronda_apuestas ronda;
    Bote bote;
    string motivo;

    cout << "== Escenario 1: A iguala, B completa, C pasa ==" << endl;
    preparar_preflop(j, ronda, bote, 1000, 1000, 1000);
    comprobar(ronda.apuesta_actual() == 20, "la apuesta a igualar en pre-flop es la ciega grande (20)");
    comprobar(ronda.turno() == 0, "empieza actuando A");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::Call), bote, motivo), "A hace Call");
    comprobar(ronda.turno() == 1, "ahora le toca a B");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::Call), bote, motivo), "B completa hasta 20");
    comprobar(j[1].apuesta_ronda() == 20, "B puso 10 mas (llega a 20)");
    comprobar(!ronda.terminada(j), "la ronda NO termina: la ciega grande aun tiene opcion");
    comprobar(ronda.accion_posible(j, Tipo_accion::Raise), "la ciega grande puede subir");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::Check), bote, motivo), "C pasa (Check)");
    comprobar(ronda.terminada(j), "ahora si termina la ronda");
    comprobar(bote.total() == 60, "bote = 60");

    cout << endl << "== Escenario 2: una subida reabre la ronda ==" << endl;
    preparar_preflop(j, ronda, bote, 1000, 1000, 1000);
    ronda.aplicar(j, crear_accion(Tipo_accion::Call), bote, motivo);                    // A iguala
    comprobar(ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 60), bote, motivo), "B sube a 60 (monto = total)");
    comprobar(j[1].apuesta_ronda() == 60, "B tiene 60 en la ronda");
    comprobar(ronda.minimo_raise() == 100, "subida minima siguiente = 60 + 40 = 100");
    comprobar(ronda.turno() == 2, "le toca a C");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::Fold), bote, motivo), "C se retira");
    comprobar(!ronda.terminada(j), "la ronda no termino: A debe volver a actuar");
    comprobar(ronda.turno() == 0, "le toca a A otra vez");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::Call), bote, motivo), "A iguala 60");
    comprobar(ronda.terminada(j), "ahora si termina");
    comprobar(bote.total() == 140, "bote = 140");

    cout << endl << "== Escenario 3: todos se retiran menos uno ==" << endl;
    preparar_preflop(j, ronda, bote, 1000, 1000, 1000);
    comprobar(ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 60), bote, motivo), "A sube a 60");
    ronda.aplicar(j, crear_accion(Tipo_accion::Fold), bote, motivo);                    // B
    ronda.aplicar(j, crear_accion(Tipo_accion::Fold), bote, motivo);                    // C
    comprobar(ronda.contar_en_mano(j) == 1, "solo queda 1 jugador en la mano");
    comprobar(ronda.terminada(j), "la ronda termina");

    cout << endl << "== Escenario 4: all-in corto ==" << endl;
    preparar_postflop(j, ronda, bote, 1000, 200, 1000);
    comprobar(ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Bet, 500), bote, motivo), "A apuesta 500");
    comprobar(!ronda.accion_posible(j, Tipo_accion::Call), "B no puede hacer Call (no le alcanza)");
    comprobar(ronda.accion_posible(j, Tipo_accion::All_in), "B puede ir All-in");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::All_in), bote, motivo), "B va All-in con 200");
    comprobar(j[1].estado() == Estado_jugador::All_in, "B queda en All_in");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::Call), bote, motivo), "C iguala 500");
    comprobar(ronda.terminada(j), "la ronda termina");
    comprobar(j[0].total_aportado() == 500 && j[1].total_aportado() == 200 && j[2].total_aportado() == 500, "aportes: 500, 200, 500");
    comprobar(bote.total() == 1200, "bote = 1200");

    cout << endl << "== Escenario 5: subida invalida ==" << endl;
    preparar_preflop(j, ronda, bote, 1000, 1000, 1000);
    ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 100), bote, motivo);    // A sube a 100 (subida de 80)
    comprobar(ronda.minimo_raise() == 180, "subida minima = 100 + 80 = 180");
    comprobar(!ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 150), bote, motivo), "B no puede subir a 150");
    comprobar(motivo != "", "se explica el motivo del rechazo");
    comprobar(ronda.turno() == 1 && j[1].fichas() == 990, "el rechazo no cambia nada (sigue B, mismas fichas)");
    comprobar(ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 180), bote, motivo), "B si puede subir a 180");

    cout << endl << "== Escenario 6: acciones prohibidas ==" << endl;
    preparar_preflop(j, ronda, bote, 1000, 1000, 1000);
    comprobar(!ronda.aplicar(j, crear_accion(Tipo_accion::Check), bote, motivo), "no se puede pasar con algo por igualar");
    comprobar(!ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Bet, 40), bote, motivo), "no hay Bet en pre-flop (ya hay apuesta)");
    comprobar(ronda.aplicar(j, crear_accion(Tipo_accion::Fold), bote, motivo), "Fold si se puede");

    cout << endl << "== Escenario 7: todos pasan ==" << endl;
    preparar_postflop(j, ronda, bote, 1000, 1000, 1000);
    comprobar(!ronda.accion_posible(j, Tipo_accion::Fold), "Fold no esta disponible si no hay nada que igualar");
    ronda.aplicar(j, crear_accion(Tipo_accion::Check), bote, motivo);
    ronda.aplicar(j, crear_accion(Tipo_accion::Check), bote, motivo);
    comprobar(!ronda.terminada(j), "falta que actue el ultimo");
    ronda.aplicar(j, crear_accion(Tipo_accion::Check), bote, motivo);
    comprobar(ronda.terminada(j) && bote.total() == 0, "ronda terminada con bote sin cambios");

    cout << endl << "== Escenario 8: apuesta minima ==" << endl;
    preparar_postflop(j, ronda, bote, 1000, 1000, 1000);
    comprobar(!ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Bet, 10), bote, motivo), "Bet menor a la ciega grande se rechaza");
    comprobar(!ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 100), bote, motivo), "Raise sin apuesta previa se rechaza");
    comprobar(ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Bet, 20), bote, motivo), "Bet de 20 (la ciega grande) si vale");

    cout << endl << "== Escenario 9: subida con apuesta previa propia (completar) ==" << endl;
    preparar_postflop(j, ronda, bote, 1000, 1000, 1000);
    ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Bet, 100), bote, motivo);      // A apuesta 100
    ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 300), bote, motivo);    // B sube a 300
    ronda.aplicar(j, crear_accion(Tipo_accion::Fold), bote, motivo);                    // C se retira
    comprobar(ronda.turno() == 0, "A vuelve a actuar");
    comprobar(ronda.falta_para_igualar(j) == 200, "a A le faltan 200 (no 300)");
    comprobar(ronda.aplicar(j, crear_accion_con_monto(Tipo_accion::Raise, 700), bote, motivo), "A sube a 700");
    comprobar(j[0].fichas() == 300 && j[0].apuesta_ronda() == 700, "A puso 600 mas: le quedan 300 y su apuesta es 700");

    return resumen();
}
