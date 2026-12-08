#include "06_interfaz/consola.h"
#include "02_core/utilidades.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>      // system() y exit()
#ifdef _WIN32
#include <conio.h>      // _getch(): leer una tecla sin mostrarla (solo Windows)
#endif
using namespace std;

// ---------------------------------------------------------------
// Auxiliar: traduce el numero del menu a Tipo_accion (la UNICA vez
// que un numero se convierte en enum).
// ---------------------------------------------------------------
Tipo_accion tipo_desde_opcion(int opcion) {
    switch (opcion) {
        case 1: return Tipo_accion::Fold;
        case 2: return Tipo_accion::Check;
        case 3: return Tipo_accion::Call;
        case 4: return Tipo_accion::Bet;
        case 5: return Tipo_accion::Raise;
        default: return Tipo_accion::All_in;   // 6
    }
}

// ================= Entrada basica =================

void Consola::limpiar_pantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

string Consola::leer_linea(string mensaje) {
    cout << mensaje;
    string linea;
    if (!getline(cin, linea)) {
        // Si la entrada se cierra (Ctrl+Z / Ctrl+D) salimos para no quedar en un bucle infinito
        cout << endl << "Entrada cerrada. Saliendo del programa." << endl;
        exit(0);
    }
    return recortar(linea);
}

int Consola::leer_entero(string mensaje, int minimo, int maximo) {
    while (true) {
        string texto = leer_linea(mensaje);
        int valor = 0;
        if (texto_a_entero(texto, valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        cout << "Entrada no valida. Escribe un numero entre " << minimo << " y " << maximo << "." << endl;
    }
}

string Consola::leer_clave(string mensaje) {
#ifdef _WIN32
    cout << mensaje;
    string clave = "";
    while (true) {
        int tecla = _getch();
        if (tecla == '\r' || tecla == '\n') {
            break;                              // Enter: termina
        }
        if (tecla == 8) {                       // Retroceso
            if (clave.size() > 0) {
                clave.erase(clave.size() - 1);
                cout << "\b \b";
            }
        } else {
            clave = clave + (char)tecla;
            cout << "*";                        // se muestra un asterisco por letra
        }
    }
    cout << endl;
    return clave;
#else
    // Fuera de Windows no ocultamos la clave (requeriria codigo mas avanzado).
    return leer_linea(mensaje);
#endif
}

void Consola::esperar_enter(string mensaje) {
    leer_linea(mensaje);
}

void Consola::mostrar_mensaje(string texto) {
    cout << texto << endl;
}

// ================= Traduccion a texto =================

string Consola::texto_palo(Palo p) {
    switch (p) {
        case Palo::Treboles:   return "T";
        case Palo::Diamantes:  return "D";
        case Palo::Corazones:  return "C";
        case Palo::Picas:      return "P";
    }
    return "?";
}

string Consola::texto_carta(Carta c) {
    string numero;
    if (c.numero == 11)      { numero = "J"; }
    else if (c.numero == 12) { numero = "Q"; }
    else if (c.numero == 13) { numero = "K"; }
    else if (c.numero == 14) { numero = "A"; }
    else                     { numero = to_string(c.numero); }
    return numero + texto_palo(c.palo);
}

string Consola::texto_mano(Tipo_mano t) {
    switch (t) {
        case Tipo_mano::Carta_alta:     return "Carta alta";
        case Tipo_mano::Par:            return "Par";
        case Tipo_mano::Doble_par:      return "Doble par";
        case Tipo_mano::Trio:           return "Trio";
        case Tipo_mano::Escalera:       return "Escalera";
        case Tipo_mano::Color:          return "Color";
        case Tipo_mano::Full:           return "Full house";
        case Tipo_mano::Poker:          return "Poker";
        case Tipo_mano::Escalera_color: return "Escalera de color";
    }
    return "?";
}

string Consola::texto_resultado(Resultado_mano r) {
    // La escalera real es una escalera de color cuya carta alta es el As
    if (r.tipo == Tipo_mano::Escalera_color && r.n_desempate > 0 && r.desempate[0] == 14) {
        return "Escalera real";
    }
    return texto_mano(r.tipo);
}

string Consola::texto_fase(Fase f) {
    switch (f) {
        case Fase::Pre_flop:  return "PRE-FLOP";
        case Fase::Flop:      return "FLOP";
        case Fase::Turn:      return "TURN";
        case Fase::River:     return "RIVER";
        case Fase::Showdown:  return "SHOWDOWN";
    }
    return "?";
}

string Consola::texto_estado(Estado_jugador e) {
    switch (e) {
        case Estado_jugador::Activo:    return "";
        case Estado_jugador::Retirado:  return "(retirado)";
        case Estado_jugador::All_in:    return "(ALL-IN)";
    }
    return "";
}

// ================= Pantallas =================

int Consola::menu_principal() {
    cout << endl;
    cout << "===== POKER TEXAS HOLD'EM =====" << endl;
    cout << "1. Registrar cuenta" << endl;
    cout << "2. Jugar" << endl;
    cout << "3. Ranking y estadisticas" << endl;
    cout << "4. Salir" << endl;
    return leer_entero("Elige una opcion: ", 1, 4);
}

void Consola::turno_oculto(Mesa& mesa, int indice) {
    limpiar_pantalla();
    cout << "Pasa el teclado a: " << mesa.jugador(indice).nombre() << endl;
    esperar_enter("(presiona Enter cuando estes listo) ");
}

void Consola::anunciar_fase(Mesa& mesa) {
    cout << endl << "--- " << texto_fase(mesa.fase()) << " ---" << endl;
    cout << "Cartas comunitarias: ";
    for (int i = 0; i < mesa.n_comunitarias(); i++) {
        cout << texto_carta(mesa.comunitaria(i)) << " ";
    }
    cout << endl;
}

void Consola::mostrar_mesa(Mesa& mesa, int visible) {
    cout << "=== " << texto_fase(mesa.fase()) << " ===   Bote: " << mesa.bote() << endl;
    cout << "Cartas comunitarias: ";
    if (mesa.n_comunitarias() == 0) {
        cout << "(ninguna todavia)";
    }
    for (int i = 0; i < mesa.n_comunitarias(); i++) {
        cout << texto_carta(mesa.comunitaria(i)) << " ";
    }
    cout << endl << endl;

    cout << left << "   " << setw(16) << "Jugador" << setw(10) << "Fichas"
         << setw(14) << "Apuesta ronda" << endl;
    for (int i = 0; i < mesa.n_jugadores(); i++) {
        Jugador& j = mesa.jugador(i);
        string marca = "   ";
        if (i == mesa.turno() && !mesa.mano_terminada()) {
            marca = "-> ";                       // flecha: a quien le toca
        }
        string dealer = "";
        if (i == mesa.dealer()) {
            dealer = " [D]";                     // [D] = dealer
        }
        cout << marca << setw(16) << j.nombre() << setw(10) << j.fichas()
             << setw(14) << j.apuesta_ronda() << texto_estado(j.estado()) << dealer << endl;
    }

    cout << endl << "Tus cartas (" << mesa.jugador(visible).nombre() << "): ";
    for (int k = 0; k < mesa.jugador(visible).n_cartas(); k++) {
        cout << texto_carta(mesa.jugador(visible).carta(k)) << " ";
    }
    cout << endl;
}

Accion Consola::pedir_accion(Mesa& mesa) {
    Jugador& j = mesa.jugador(mesa.turno());

    cout << endl << "Para igualar te faltan: " << mesa.falta_para_igualar() << " fichas." << endl;
    cout << "Acciones disponibles:" << endl;
    // La numeracion es FIJA: cada accion siempre tiene el mismo numero.
    if (mesa.accion_posible(Tipo_accion::Fold))  { cout << "  1) Fold (retirarse)" << endl; }
    if (mesa.accion_posible(Tipo_accion::Check)) { cout << "  2) Check (pasar)" << endl; }
    if (mesa.accion_posible(Tipo_accion::Call))  { cout << "  3) Call (igualar " << mesa.falta_para_igualar() << ")" << endl; }
    if (mesa.accion_posible(Tipo_accion::Bet))   { cout << "  4) Bet (apostar)" << endl; }
    if (mesa.accion_posible(Tipo_accion::Raise)) { cout << "  5) Raise (subir)" << endl; }
    if (mesa.accion_posible(Tipo_accion::All_in)){ cout << "  6) All-in (" << j.fichas() << " fichas)" << endl; }

    while (true) {
        int opcion = leer_entero("Elige una opcion: ", 1, 6);
        Tipo_accion tipo = tipo_desde_opcion(opcion);
        if (!mesa.accion_posible(tipo)) {
            cout << "Esa accion no esta disponible ahora." << endl;
            continue;
        }
        if (tipo == Tipo_accion::Bet) {
            int minimo = mesa.ciega_grande();
            int maximo = j.fichas();
            int monto = leer_entero("Total de tu apuesta (min " + to_string(minimo) + ", max " + to_string(maximo) + "): ", minimo, maximo);
            return crear_accion_con_monto(tipo, monto);
        }
        if (tipo == Tipo_accion::Raise) {
            int minimo = mesa.minimo_raise();
            int maximo = j.apuesta_ronda() + j.fichas();
            // OJO: el monto es el TOTAL al que queda tu apuesta en la ronda
            int monto = leer_entero("Subir hasta un total de (min " + to_string(minimo) + ", max " + to_string(maximo) + "): ", minimo, maximo);
            return crear_accion_con_monto(tipo, monto);
        }
        return crear_accion(tipo);
    }
}

void Consola::mostrar_resultado_mano(Mesa& mesa) {
    cout << endl << "========== FIN DE LA MANO ==========" << endl;
    cout << "Cartas comunitarias: ";
    for (int i = 0; i < mesa.n_comunitarias(); i++) {
        cout << texto_carta(mesa.comunitaria(i)) << " ";
    }
    cout << endl;

    if (mesa.hubo_showdown()) {
        for (int i = 0; i < mesa.n_jugadores(); i++) {
            if (mesa.llego_a_showdown(i)) {
                Jugador& j = mesa.jugador(i);
                cout << "  " << setw(16) << left << j.nombre() << " "
                     << texto_carta(j.carta(0)) << " " << texto_carta(j.carta(1))
                     << "  ->  " << texto_resultado(mesa.resultado(i)) << endl;
            }
        }
    } else {
        cout << "Todos se retiraron; el ganador no muestra sus cartas." << endl;
    }

    for (int i = 0; i < mesa.n_jugadores(); i++) {
        if (mesa.ganado(i) > 0) {
            cout << ">>> " << mesa.jugador(i).nombre() << " gana " << mesa.ganado(i) << " fichas." << endl;
        }
    }
    cout << "Fichas de cada jugador:" << endl;
    for (int i = 0; i < mesa.n_jugadores(); i++) {
        cout << "  " << setw(16) << left << mesa.jugador(i).nombre() << mesa.jugador(i).fichas() << endl;
    }
}

void Consola::mostrar_estadisticas(Cuenta& cuenta) {
    Estadisticas& e = cuenta.estadisticas();
    cout << "--- Estadisticas de " << cuenta.usuario() << " ---" << endl;
    cout << "Saldo: " << cuenta.saldo() << endl;
    cout << "Manos jugadas: " << e.manos_jugadas << "   ganadas: " << e.manos_ganadas << endl;
    cout << "Partidas jugadas: " << e.partidas_jugadas << "   ganadas: " << e.partidas_ganadas << endl;
    cout << "Mayor bote ganado: " << e.mayor_bote << endl;
    cout << "Mejor mano: ";
    if (e.mejor_mano < 0) {
        cout << "-";
    } else {
        cout << texto_mano(mano_desde_codigo(e.mejor_mano));
    }
    cout << endl << "Balance de fichas: " << e.balance << endl;
}

void Consola::mostrar_ranking(Gestor_cuentas& gestor) {
    int n = gestor.cantidad();
    if (n == 0) {
        cout << "Todavia no hay cuentas registradas." << endl;
        return;
    }
    // Ordenar los indices por saldo (de mayor a menor) con el metodo de la burbuja.
    // (No usamos <algorithm>: lo hacemos a mano.)
    int orden[MAX_CUENTAS];
    for (int i = 0; i < n; i++) {
        orden[i] = i;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (gestor.cuenta(orden[j]).saldo() < gestor.cuenta(orden[j + 1]).saldo()) {
                int temp = orden[j];
                orden[j] = orden[j + 1];
                orden[j + 1] = temp;
            }
        }
    }

    cout << endl << left << setw(5) << "#" << setw(16) << "Usuario" << setw(10) << "Saldo"
         << setw(8) << "Manos" << setw(10) << "Ganadas" << setw(20) << "Mejor mano"
         << setw(10) << "Balance" << endl;
    for (int i = 0; i < n; i++) {
        Cuenta& c = gestor.cuenta(orden[i]);
        Estadisticas& e = c.estadisticas();
        string mejor = "-";
        if (e.mejor_mano >= 0) {
            mejor = texto_mano(mano_desde_codigo(e.mejor_mano));
        }
        cout << left << setw(5) << (i + 1) << setw(16) << c.usuario() << setw(10) << c.saldo()
             << setw(8) << e.manos_jugadas << setw(10) << e.manos_ganadas << setw(20) << mejor
             << setw(10) << e.balance << endl;
    }
}
