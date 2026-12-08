// ============================================================
// consola.h  -  UNICO lugar del proyecto que imprime y lee teclado
// ------------------------------------------------------------
// - Clase sin datos propios: solo agrupa funciones de entrada/salida.
// - El usuario escribe NUMEROS (menu fijo); la consola los traduce
//   a Tipo_accion UNA sola vez. De ahi en adelante nadie toca numeros.
// - Nunca se usa 'cin >> numero': siempre se lee la LINEA completa y
//   se convierte con texto_a_entero(). Asi, si el usuario escribe letras,
//   no se rompe cin.
//
// Menu fijo de acciones:
//   1 Fold   2 Check   3 Call   4 Bet   5 Raise   6 All-in
// ============================================================
#pragma once
#include <string>
#include "02_core/tipos.h"
#include "02_core/carta.h"
#include "02_core/resultado_mano.h"
#include "03_apuestas/accion.h"
#include "04_juego/mesa.h"
#include "05_cuentas/cuenta.h"
#include "05_cuentas/gestor_cuentas.h"

class Consola {
public:
    // ---- Entrada basica ----
    void limpiar_pantalla();
    std::string leer_linea(std::string mensaje);                   // lee una linea de texto
    int leer_entero(std::string mensaje, int minimo, int maximo);  // repite hasta que sea valido
    std::string leer_clave(std::string mensaje);                   // oculta lo escrito en Windows
    void esperar_enter(std::string mensaje);
    void mostrar_mensaje(std::string texto);

    // ---- Traduccion de enums a texto (SOLO aqui) ----
    std::string texto_palo(Palo p);
    std::string texto_carta(Carta c);
    std::string texto_mano(Tipo_mano t);
    std::string texto_resultado(Resultado_mano r);   // distingue "Escalera real"
    std::string texto_fase(Fase f);
    std::string texto_estado(Estado_jugador e);

    // ---- Pantallas ----
    int menu_principal();                                  // devuelve la opcion elegida (1 a 4)
    void turno_oculto(Mesa& mesa, int indice);             // limpia y pide pasar el teclado
    void mostrar_mesa(Mesa& mesa, int visible);            // 'visible' = jugador que ve sus cartas
    void anunciar_fase(Mesa& mesa);                        // "--- FLOP ---" y las comunitarias
    Accion pedir_accion(Mesa& mesa);                       // menu numerado -> Accion
    void mostrar_resultado_mano(Mesa& mesa);               // showdown y ganadores
    void mostrar_estadisticas(Cuenta& cuenta);
    void mostrar_ranking(Gestor_cuentas& gestor);
};
