// Pruebas del mazo: 52 cartas distintas, sin repetidas, siempre.
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "08_pruebas/ayuda_pruebas.h"
#include "02_core/mazo.h"
using namespace std;

// true si en 'cartas' hay dos cartas iguales
bool hay_repetidas(Carta cartas[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (cartas[i].numero == cartas[j].numero && cartas[i].palo == cartas[j].palo) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    srand(time(NULL));
    cout << "== Mazo ==" << endl;

    Mazo mazo;
    comprobar(mazo.cartas_restantes() == 52, "un mazo nuevo tiene 52 cartas");

    Carta todas[52];
    for (int i = 0; i < 52; i++) {
        todas[i] = mazo.repartir();
    }
    comprobar(!hay_repetidas(todas, 52), "mazo ordenado: 52 cartas sin repetidas");
    comprobar(mazo.cartas_restantes() == 0, "tras repartir 52 no quedan cartas");
    comprobar(mazo.repartir().numero == 0, "repartir sin cartas devuelve una carta vacia (numero 0)");

    // barajar muchas veces: nunca debe haber repetidas
    bool siempre_bien = true;
    for (int vuelta = 0; vuelta < 200; vuelta++) {
        mazo.barajar();
        for (int i = 0; i < 52; i++) {
            todas[i] = mazo.repartir();
        }
        if (hay_repetidas(todas, 52)) {
            siempre_bien = false;
        }
    }
    comprobar(siempre_bien, "200 barajadas: nunca aparecen cartas repetidas");

    // el orden debe cambiar
    Mazo a;
    Mazo b;
    a.barajar();
    Carta ca[52];
    Carta cb[52];
    for (int i = 0; i < 52; i++) {
        ca[i] = a.repartir();
        cb[i] = b.repartir();
    }
    bool igual = true;
    for (int i = 0; i < 52; i++) {
        if (ca[i].numero != cb[i].numero || ca[i].palo != cb[i].palo) {
            igual = false;
        }
    }
    comprobar(!igual, "barajar cambia el orden del mazo");

    return resumen();
}
