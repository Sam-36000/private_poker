// ============================================================
// main.cpp  -  Conecta todas las piezas. SIN reglas de poker aqui.
// ------------------------------------------------------------
// Flujo del programa:
//   1. Cargar las cuentas del archivo.
//   2. Menu principal: registrar / jugar / ranking y estadisticas / salir.
//   3. Jugar: login de cada jugador, buy-in, manos hasta que
//      se levanten, devolver fichas y guardar.
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>    // srand
#include <ctime>      // time
#include "02_core/tipos.h"
#include "02_core/resultado_mano.h"
#include "04_juego/mesa.h"
#include "05_cuentas/gestor_cuentas.h"
#include "05_cuentas/almacen.h"
#include "05_cuentas/estadisticas.h"
#include "06_interfaz/consola.h"
using namespace std;

const string RUTA_CUENTAS = "datos/cuentas.csv";   // ruta RELATIVA: ejecutar desde la raiz del proyecto
const int CIEGA_PEQUENA = 10;
const int CIEGA_GRANDE = 20;
const int BUYIN_MINIMO = 200;                      // fichas minimas para sentarse

// Guarda las cuentas y avisa si falla.
void guardar(Gestor_cuentas& gestor, Consola& consola) {
    if (!guardar_cuentas(gestor, RUTA_CUENTAS)) {
        consola.mostrar_mensaje("AVISO: no se pudieron guardar las cuentas. Existe la carpeta 'datos'?");
    }
}

// ---------------- Registrar una cuenta ----------------
void registrar_cuenta(Gestor_cuentas& gestor, Consola& consola) {
    string usuario = consola.leer_linea("Nuevo usuario: ");
    string clave = consola.leer_clave("Contrasena: ");
    string repetida = consola.leer_clave("Repite la contrasena: ");
    if (clave != repetida) {
        consola.mostrar_mensaje("Las contrasenas no coinciden.");
        return;
    }
    string motivo;
    if (gestor.registrar(usuario, clave, motivo)) {
        consola.mostrar_mensaje("Cuenta creada con " + to_string(SALDO_INICIAL) + " fichas de saldo.");
        guardar(gestor, consola);
    } else {
        consola.mostrar_mensaje("No se pudo registrar: " + motivo);
    }
}

// ---------------- Jugar una partida ----------------
void jugar_partida(Gestor_cuentas& gestor, Consola& consola) {
    Mesa mesa;
    int cuenta_de[MAX_JUGADORES];   // cuenta_de[i] = indice de la cuenta del jugador i de la mesa
    int buyin[MAX_JUGADORES];       // fichas con las que se sento cada uno

    int n = consola.leer_entero("Cuantos jugadores (2 a 9): ", MIN_JUGADORES, MAX_JUGADORES);
    int sentados = 0;

    // ---- Login y buy-in de cada jugador ----
    while (sentados < n) {
        consola.mostrar_mensaje("--- Jugador " + to_string(sentados + 1) + " de " + to_string(n) + " (usuario vacio = cancelar) ---");
        string usuario = consola.leer_linea("Usuario: ");
        if (usuario == "") {
            // Cancelar: devolver las fichas a quienes ya se habian sentado
            for (int k = 0; k < sentados; k++) {
                gestor.cuenta(cuenta_de[k]).depositar(mesa.jugador(k).fichas());
            }
            guardar(gestor, consola);
            return;
        }
        string clave = consola.leer_clave("Contrasena: ");
        int indice = gestor.iniciar_sesion(usuario, clave);
        if (indice == -1) {
            consola.mostrar_mensaje("Usuario o contrasena incorrectos.");
            continue;
        }
        bool repetido = false;
        for (int k = 0; k < sentados; k++) {
            if (cuenta_de[k] == indice) {
                repetido = true;
            }
        }
        if (repetido) {
            consola.mostrar_mensaje("Esa cuenta ya esta sentada en la mesa.");
            continue;
        }
        int saldo = gestor.cuenta(indice).saldo();
        if (saldo < BUYIN_MINIMO) {
            consola.mostrar_mensaje("Saldo insuficiente (minimo " + to_string(BUYIN_MINIMO) + ").");
            continue;
        }
        int fichas = consola.leer_entero("Buy-in (" + to_string(BUYIN_MINIMO) + " a " + to_string(saldo) + "): ", BUYIN_MINIMO, saldo);
        gestor.cuenta(indice).retirar_saldo(fichas);       // las fichas salen de la cuenta
        mesa.agregar_jugador(gestor.cuenta(indice).usuario(), fichas);
        cuenta_de[sentados] = indice;
        buyin[sentados] = fichas;
        sentados++;
    }
    guardar(gestor, consola);
    mesa.configurar_ciegas(CIEGA_PEQUENA, CIEGA_GRANDE);

    // ---- Manos ----
    bool seguir = true;
    while (seguir && mesa.iniciar_mano()) {
        while (!mesa.mano_terminada()) {

            // Una ronda de apuestas: cada jugador actua cuando le toca
            while (!mesa.ronda_terminada()) {
                int turno = mesa.turno();
                consola.turno_oculto(mesa, turno);
                consola.mostrar_mesa(mesa, turno);
                Accion accion = consola.pedir_accion(mesa);
                string motivo;
                while (!mesa.aplicar_accion(accion, motivo)) {
                    consola.mostrar_mensaje("Accion invalida: " + motivo);
                    accion = consola.pedir_accion(mesa);
                }
            }

            mesa.terminar_ronda();          // siguiente fase o resolver la mano
            if (!mesa.mano_terminada()) {
                consola.limpiar_pantalla();   // borra la pantalla del ultimo jugador (tenia sus cartas privadas)
                consola.anunciar_fase(mesa);
                consola.esperar_enter("Presionen Enter para continuar... ");
            }
        }

        consola.limpiar_pantalla();
        consola.mostrar_resultado_mano(mesa);

        // ---- Actualizar estadisticas de cada jugador ----
        for (int i = 0; i < n; i++) {
            if (mesa.jugo_la_mano(i)) {
                int codigo = -1;
                if (mesa.llego_a_showdown(i)) {
                    codigo = codigo_mano(mesa.resultado(i).tipo);
                }
                registrar_mano(gestor.cuenta(cuenta_de[i]).estadisticas(), mesa.ganado(i),
                               mesa.jugador(i).total_aportado(), mesa.llego_a_showdown(i), codigo);
            }
        }
        guardar(gestor, consola);

        if (mesa.jugadores_con_fichas() >= MIN_JUGADORES) {
            int opcion = consola.leer_entero("1 = otra mano, 2 = terminar la partida: ", 1, 2);
            if (opcion == 2) {
                seguir = false;
            }
        }
    }

    // ---- Fin de la partida: las fichas vuelven al saldo ----
    int mas_fichas = 0;
    int ganador = -1;
    for (int i = 0; i < n; i++) {
        if (mesa.jugador(i).fichas() > mas_fichas) {
            mas_fichas = mesa.jugador(i).fichas();
            ganador = i;
        }
    }
    consola.mostrar_mensaje("");
    consola.mostrar_mensaje("===== FIN DE LA PARTIDA =====");
    for (int i = 0; i < n; i++) {
        Cuenta& c = gestor.cuenta(cuenta_de[i]);
        c.depositar(mesa.jugador(i).fichas());
        registrar_partida(c.estadisticas(), i == ganador);
        consola.mostrar_mensaje(c.usuario() + ": entro con " + to_string(buyin[i]) +
                                " y sale con " + to_string(mesa.jugador(i).fichas()) + " fichas.");
    }
    if (ganador != -1) {
        consola.mostrar_mensaje("Gana la partida: " + mesa.jugador(ganador).nombre());
    }
    guardar(gestor, consola);
}

// ---------------- Ver estadisticas de un usuario ----------------
// Se usa justo despues del ranking. Enter vacio = volver al menu.
void ver_estadisticas(Gestor_cuentas& gestor, Consola& consola) {
    if (gestor.cantidad() == 0) {
        return;
    }
    while (true) {
        string usuario = consola.leer_linea("Ver estadisticas de (usuario, Enter = volver): ");
        if (usuario == "") {
            return;
        }
        int indice = gestor.buscar(usuario);
        if (indice == -1) {
            consola.mostrar_mensaje("No existe ese usuario.");
        } else {
            consola.mostrar_estadisticas(gestor.cuenta(indice));
        }
    }
}

// ---------------- Programa principal ----------------
int main() {
    srand(time(NULL));          // UNA sola vez en todo el programa

    Gestor_cuentas gestor;
    Consola consola;

    int danadas = 0;
    cargar_cuentas(gestor, RUTA_CUENTAS, danadas);
    if (danadas > 0) {
        consola.mostrar_mensaje("AVISO: " + to_string(danadas) + " linea(s) danada(s) del archivo se ignoraron.");
    }

    bool salir = false;
    while (!salir) {
        int opcion = consola.menu_principal();
        if (opcion == 1) {
            registrar_cuenta(gestor, consola);
        } else if (opcion == 2) {
            jugar_partida(gestor, consola);
        } else if (opcion == 3) {
            consola.mostrar_ranking(gestor);
            ver_estadisticas(gestor, consola);
        } else {
            salir = true;
        }
    }
    guardar(gestor, consola);
    consola.mostrar_mensaje("Hasta pronto!");
    return 0;
}
