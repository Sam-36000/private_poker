// Pruebas del evaluador: manos FIJAS y DESORDENADAS.
#include <iostream>
#include "08_pruebas/ayuda_pruebas.h"
#include "02_core/evaluador.h"
using namespace std;

// Atajo para armar cartas: c(5,'P') = 5 de picas. Letras: T D C P
Carta c(int numero, char letra) {
    Palo palo = Palo::Treboles;
    if (letra == 'D') { palo = Palo::Diamantes; }
    if (letra == 'C') { palo = Palo::Corazones; }
    if (letra == 'P') { palo = Palo::Picas; }
    return crear_carta(numero, palo);
}

int main() {
    cout << "== Categorias de mano ==" << endl;

    Carta escalera[5] = { c(5,'P'), c(3,'D'), c(4,'T'), c(6,'C'), c(2,'P') };   // desordenada
    Resultado_mano r = identificar_mano(escalera);
    comprobar(r.tipo == Tipo_mano::Escalera && r.desempate[0] == 6, "5-3-4-6-2 desordenada = escalera (alta 6)");

    Carta rueda[5] = { c(14,'P'), c(3,'D'), c(5,'T'), c(2,'C'), c(4,'P') };      // A-2-3-4-5
    r = identificar_mano(rueda);
    comprobar(r.tipo == Tipo_mano::Escalera && r.desempate[0] == 5, "A-2-3-4-5 = escalera con carta alta 5 (no 14)");

    Carta par[5] = { c(5,'P'), c(5,'D'), c(6,'T'), c(8,'C'), c(9,'P') };
    r = identificar_mano(par);
    comprobar(r.tipo == Tipo_mano::Par, "5-5-6-8-9 = par (NO escalera)");
    comprobar(r.desempate[0] == 5 && r.desempate[1] == 9 && r.desempate[2] == 8 && r.desempate[3] == 6, "par de 5: desempate 5,9,8,6");

    Carta real[5] = { c(13,'C'), c(10,'C'), c(14,'C'), c(12,'C'), c(11,'C') };
    r = identificar_mano(real);
    comprobar(r.tipo == Tipo_mano::Escalera_color && r.desempate[0] == 14, "10-J-Q-K-A del mismo palo = escalera de color alta 14 (real)");

    Carta rueda_color[5] = { c(3,'T'), c(14,'T'), c(2,'T'), c(5,'T'), c(4,'T') };
    r = identificar_mano(rueda_color);
    comprobar(r.tipo == Tipo_mano::Escalera_color && r.desempate[0] == 5, "A-2-3-4-5 del mismo palo = escalera de color alta 5");

    Carta poker[5] = { c(13,'P'), c(2,'D'), c(13,'D'), c(13,'T'), c(13,'C') };
    r = identificar_mano(poker);
    comprobar(r.tipo == Tipo_mano::Poker && r.desempate[0] == 13 && r.desempate[1] == 2, "K-K-K-K-2 = poker, desempate 13,2");

    Carta full[5] = { c(3,'P'), c(8,'D'), c(3,'D'), c(8,'T'), c(8,'C') };
    r = identificar_mano(full);
    comprobar(r.tipo == Tipo_mano::Full && r.desempate[0] == 8 && r.desempate[1] == 3, "8-8-8-3-3 = full, desempate 8,3");

    Carta color[5] = { c(2,'C'), c(9,'C'), c(5,'C'), c(11,'C'), c(13,'C') };
    r = identificar_mano(color);
    comprobar(r.tipo == Tipo_mano::Color && r.desempate[0] == 13 && r.desempate[4] == 2, "cinco corazones sin consecutivas = color");

    Carta trio[5] = { c(7,'P'), c(13,'D'), c(7,'D'), c(2,'T'), c(7,'C') };
    r = identificar_mano(trio);
    comprobar(r.tipo == Tipo_mano::Trio && r.desempate[0] == 7 && r.desempate[1] == 13, "7-7-7-K-2 = trio");

    Carta doble[5] = { c(10,'P'), c(4,'D'), c(11,'D'), c(10,'T'), c(4,'C') };
    r = identificar_mano(doble);
    comprobar(r.tipo == Tipo_mano::Doble_par && r.desempate[0] == 10 && r.desempate[1] == 4 && r.desempate[2] == 11, "10-10-4-4-J = doble par, desempate 10,4,11");

    Carta alta[5] = { c(13,'P'), c(11,'D'), c(9,'T'), c(5,'C'), c(2,'P') };
    r = identificar_mano(alta);
    comprobar(r.tipo == Tipo_mano::Carta_alta && r.desempate[0] == 13 && r.n_desempate == 5, "K-J-9-5-2 = carta alta");

    cout << endl << "== Comparacion de manos ==" << endl;
    Carta m1[5] = { c(14,'P'), c(14,'D'), c(13,'T'), c(9,'C'), c(4,'P') };
    Carta m2[5] = { c(14,'T'), c(14,'C'), c(13,'D'), c(9,'P'), c(3,'P') };
    comprobar(comparar(identificar_mano(m1), identificar_mano(m2)) == 1, "par de A con kicker 4 gana a par de A con kicker 3");
    comprobar(comparar(identificar_mano(m2), identificar_mano(m1)) == -1, "... y al reves pierde");

    Carta k[5] = { c(13,'P'), c(13,'D'), c(5,'T'), c(3,'C'), c(2,'P') };
    Carta n9[5] = { c(9,'P'), c(9,'D'), c(14,'T'), c(8,'C'), c(7,'P') };
    comprobar(comparar(identificar_mano(k), identificar_mano(n9)) == 1, "par de K gana a par de 9");

    Carta f1[5] = { c(8,'P'), c(8,'D'), c(8,'T'), c(3,'C'), c(3,'P') };
    Carta f2[5] = { c(8,'C'), c(8,'D'), c(8,'T'), c(2,'C'), c(2,'P') };
    comprobar(comparar(identificar_mano(f1), identificar_mano(f2)) == 1, "full 8-3 gana a full 8-2");

    Carta e1[5] = { c(14,'P'), c(2,'D'), c(3,'T'), c(4,'C'), c(5,'P') };
    Carta e2[5] = { c(2,'P'), c(3,'D'), c(4,'T'), c(5,'C'), c(6,'P') };
    comprobar(comparar(identificar_mano(e1), identificar_mano(e2)) == -1, "escalera A-2-3-4-5 pierde contra 2-3-4-5-6");

    Carta t1[5] = { c(10,'P'), c(10,'D'), c(4,'T'), c(6,'C'), c(9,'P') };
    Carta t2[5] = { c(10,'T'), c(10,'C'), c(4,'D'), c(6,'P'), c(9,'D') };
    comprobar(comparar(identificar_mano(t1), identificar_mano(t2)) == 0, "misma mano con distintos palos = EMPATE");

    cout << endl << "== Orden de Tipo_mano ==" << endl;
    comprobar(Tipo_mano::Full > Tipo_mano::Trio, "Full > Trio");
    comprobar(Tipo_mano::Color > Tipo_mano::Escalera, "Color > Escalera");
    comprobar(Tipo_mano::Full > Tipo_mano::Color, "Full > Color");
    comprobar(Tipo_mano::Escalera_color > Tipo_mano::Poker, "Escalera_color > Poker");
    comprobar(Tipo_mano::Carta_alta < Tipo_mano::Par, "Carta_alta < Par");
    comprobar(mano_desde_codigo(codigo_mano(Tipo_mano::Full)) == Tipo_mano::Full, "codigo_mano / mano_desde_codigo son inversas");

    cout << endl << "== Mejor mano de 7 cartas ==" << endl;
    // 2 privadas + 5 comunitarias: hay un color escondido entre las 7
    Carta siete[7] = { c(2,'C'), c(9,'C'), c(13,'P'), c(5,'C'), c(11,'C'), c(13,'D'), c(7,'C') };
    r = mejor_mano(siete, 7);
    comprobar(r.tipo == Tipo_mano::Color && r.desempate[0] == 11, "7 cartas: elige el color (mejor que el par de K)");

    // la escalera esta repartida entre privadas y comunitarias
    Carta siete2[7] = { c(9,'P'), c(8,'D'), c(2,'T'), c(6,'C'), c(7,'P'), c(13,'D'), c(5,'T') };
    r = mejor_mano(siete2, 7);
    comprobar(r.tipo == Tipo_mano::Escalera && r.desempate[0] == 9, "7 cartas: escalera 5-6-7-8-9");

    return resumen();
}
