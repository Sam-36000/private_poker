// Pruebas del reparto del bote: empates, all-in con pilas distintas, bote devuelto.
#include <iostream>
#include "08_pruebas/ayuda_pruebas.h"
#include "03_apuestas/bote.h"
using namespace std;

int suma(int v[], int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        s = s + v[i];
    }
    return s;
}

int main() {
    Jugador j[3];
    Resultado_mano r[3];
    int ganado[3];
    Bote bote;

    cout << "== Bote simple ==" << endl;
    j[0].inicializar("A", 1000); j[1].inicializar("B", 1000); j[2].inicializar("C", 1000);
    for (int i = 0; i < 3; i++) { bote.agregar(j[i].poner_hasta(100)); }
    r[0].tipo = Tipo_mano::Carta_alta;
    r[1].tipo = Tipo_mano::Par;
    r[2].tipo = Tipo_mano::Carta_alta;
    bote.repartir(j, 3, r, 0, ganado);
    comprobar(ganado[1] == 300 && ganado[0] == 0 && ganado[2] == 0, "gana B: se lleva las 300 fichas");
    comprobar(j[1].fichas() == 1200, "B termina con 1200");
    comprobar(bote.total() == 0, "el bote queda vacio");

    cout << endl << "== Empate con fichas sobrantes ==" << endl;
    // A y B empatan; C se retiro. Pozo de 101: 34 + 34 + 33
    j[0].inicializar("A", 1000); j[1].inicializar("B", 1000); j[2].inicializar("C", 1000);
    bote.agregar(j[0].poner_hasta(34));
    bote.agregar(j[1].poner_hasta(34));
    bote.agregar(j[2].poner_hasta(33));
    j[2].retirarse();
    r[0] = Resultado_mano(); r[1] = Resultado_mano();       // misma mano exacta
    r[0].tipo = Tipo_mano::Par; r[0].desempate[0] = 10; r[0].n_desempate = 1;
    r[1].tipo = Tipo_mano::Par; r[1].desempate[0] = 10; r[1].n_desempate = 1;
    bote.repartir(j, 3, r, 2, ganado);      // dealer = 2 -> la ficha sobrante va a A (indice 0)
    comprobar(ganado[0] == 51 && ganado[1] == 50 && ganado[2] == 0, "101 entre 2 ganadores: 51 y 50 (la sobrante al primero a la izquierda del dealer)");
    comprobar(suma(ganado, 3) == 101, "no se pierde ninguna ficha");

    cout << endl << "== All-in con pilas distintas (botes laterales) ==" << endl;
    // A tiene 100 y va all-in; B y C ponen 300. A tiene la mejor mano, luego B, luego C.
    j[0].inicializar("A", 100); j[1].inicializar("B", 1000); j[2].inicializar("C", 1000);
    bote.agregar(j[0].poner_hasta(100));
    bote.agregar(j[1].poner_hasta(300));
    bote.agregar(j[2].poner_hasta(300));
    comprobar(j[0].estado() == Estado_jugador::All_in, "A queda all-in");
    r[0] = Resultado_mano(); r[1] = Resultado_mano(); r[2] = Resultado_mano();
    r[0].tipo = Tipo_mano::Trio;
    r[1].tipo = Tipo_mano::Par;
    r[2].tipo = Tipo_mano::Carta_alta;
    bote.repartir(j, 3, r, 0, ganado);
    comprobar(ganado[0] == 300, "A gana solo el bote principal (100 x 3 = 300)");
    comprobar(ganado[1] == 400, "B gana el bote lateral (200 x 2 = 400)");
    comprobar(ganado[2] == 0, "C no gana nada");
    comprobar(suma(ganado, 3) == 700, "se reparten las 700 fichas completas");

    cout << endl << "== All-in corto que pierde: la apuesta no igualada se devuelve ==" << endl;
    // A puso 500, B (all-in) solo 200 y tiene la mejor mano.
    j[0].inicializar("A", 1000); j[1].inicializar("B", 200); j[2].inicializar("C", 1000);
    bote.agregar(j[0].poner_hasta(500));
    bote.agregar(j[1].poner_hasta(200));
    j[2].retirarse();
    r[0] = Resultado_mano(); r[1] = Resultado_mano();
    r[0].tipo = Tipo_mano::Par;
    r[1].tipo = Tipo_mano::Escalera; r[1].desempate[0] = 9; r[1].n_desempate = 1;
    bote.repartir(j, 3, r, 0, ganado);
    comprobar(ganado[1] == 400, "B gana 400 (200 de cada uno)");
    comprobar(ganado[0] == 300, "a A se le devuelven las 300 que nadie igualo");
    comprobar(suma(ganado, 3) == 700, "no se pierde ninguna ficha");

    cout << endl << "== Todos se retiran menos uno ==" << endl;
    j[0].inicializar("A", 1000); j[1].inicializar("B", 1000); j[2].inicializar("C", 1000);
    bote.agregar(j[0].poner_hasta(60));
    bote.agregar(j[1].poner_hasta(10));
    bote.agregar(j[2].poner_hasta(20));
    j[1].retirarse();
    j[2].retirarse();
    r[0] = Resultado_mano(); r[1] = Resultado_mano(); r[2] = Resultado_mano();
    bote.repartir(j, 3, r, 0, ganado);
    comprobar(ganado[0] == 90 && j[0].fichas() == 1030, "A se lleva las 90 fichas sin showdown");

    return resumen();
}
