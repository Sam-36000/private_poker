# Poker Texas Hold'em local (C++)

Juego de poker para 2 a 9 jugadores humanos en una misma consola, con cuentas de usuario
(saldo y estadisticas guardados en `datos/cuentas.csv`).

## Compilar y ejecutar
Siempre desde la carpeta raiz del proyecto (la rutas de `datos/` son relativas).

| Sistema | Compilar | Pruebas |
|---|---|---|
| Linux / Mac / MinGW con make | `make` | `make pruebas` |
| Windows (PowerShell) | `.\compilar.bat` | `.\compilar.bat pruebas` |
| A mano | `g++ -std=c++11 -Wall -Wextra -I. 07_integracion/main.cpp 02_core/*.cpp 03_apuestas/*.cpp 04_juego/*.cpp 05_cuentas/*.cpp 06_interfaz/*.cpp -o poker` | |

Luego: `./poker` (o `poker.exe` en Windows).

## Restricciones del curso
No se usan `vector`, `limits`, `algorithm` ni bibliotecas relacionadas: todo son
arreglos de tamano fijo con constantes en `02_core/tipos.h`. Tampoco hay punteros
propios ni `new`: los arreglos se pasan a las funciones y las cuentas se manejan por indice.
(`<cstdio>` solo se usa para `remove`/`rename` al guardar el archivo.)

## Estructura
```
02_core/      tipos.h, carta, mazo, resultado_mano, evaluador, jugador, utilidades
03_apuestas/  accion, estado_ronda, ronda_apuestas, bote
04_juego/     mesa
05_cuentas/   estadisticas, hash_clave, cuenta, gestor_cuentas, almacen
06_interfaz/  consola          (UNICO lugar que imprime y lee teclado)
07_integracion/ main.cpp
08_pruebas/   test_*.cpp
datos/        cuentas.csv (no se sube a git)
```
Dependencias: `06_interfaz -> 04_juego -> 03_apuestas / 05_cuentas -> 02_core` (nunca al reves).

## Reglas clave del equipo
1. `monto` en `Accion` = **total** al que queda la apuesta del jugador en la ronda (solo Bet y Raise).
2. Raise minimo = `apuesta_actual + ultima_subida`.
3. Las ciegas son las primeras apuestas del pre-flop (no se reinician).
4. La ronda termina cuando nadie esta pendiente; una subida vuelve a marcar pendientes a los demas.
5. `srand` se llama una sola vez, en `main`.

## Seguridad de las contrasenas
Se guarda **sal + hash**, nunca la clave en texto plano. El hash esta implementado a mano
con fines **didacticos** y NO es seguro para un sistema real (para eso se usaria bcrypt, Argon2 o PBKDF2).
En Windows la contrasena se oculta al escribirla; en otros sistemas se ve en pantalla.

## Limitaciones conocidas
- Un all-in menor a la subida minima no reabre la ronda, pero los jugadores que ya actuaron
  aun podrian volver a subir (simplificacion).
- No se "quema" carta antes del flop, turn y river (no afecta el juego).
- Si cierran el programa a mitad de partida, las fichas en mesa se pierden (ya salieron del saldo).

## Compilar en otros entornos

- **Requisito:** C++11 o superior. Verificado con g++ (GCC 13) en Linux; no se ha probado con MSVC.
- **VS Code con g++ / MinGW** (ejecutar desde la carpeta raiz del repositorio):

```
g++ -std=c++11 -Wall -Wextra -I. 07_integracion/main.cpp 02_core/carta.cpp 02_core/mazo.cpp 02_core/resultado_mano.cpp 02_core/evaluador.cpp 02_core/jugador.cpp 02_core/utilidades.cpp 03_apuestas/accion.cpp 03_apuestas/estado_ronda.cpp 03_apuestas/ronda_apuestas.cpp 03_apuestas/bote.cpp 04_juego/mesa.cpp 05_cuentas/estadisticas.cpp 05_cuentas/hash_clave.cpp 05_cuentas/cuenta.cpp 05_cuentas/gestor_cuentas.cpp 05_cuentas/almacen.cpp 06_interfaz/consola.cpp -o poker
```

- **Visual Studio (pasos orientativos):** proyecto de consola vacio, anadir todos los `.cpp` salvo los de `08_pruebas`, y en Propiedades > C/C++ > General > Directorios de inclusion adicionales agregar la carpeta raiz (la que contiene `02_core`, `03_apuestas`, etc.).
- **Ejecutar siempre desde la carpeta raiz**, porque los datos se guardan en `datos/cuentas.csv` (ruta relativa).
- **Pruebas:** `make pruebas` (o `compilar.bat pruebas`). La salida de referencia esta en `08_pruebas/resultado_pruebas.txt`.

## Cambios recientes

- Tras cada fase (flop, turn, river) se limpia la pantalla del ultimo jugador y se espera Enter, para que todos vean las cartas comunitarias sin exponer cartas privadas.
- Tras el ranking se pueden consultar las estadisticas completas de un usuario.
- Al guardar, si el temporal queda incompleto no se toca `cuentas.csv`; al cargar, si falta `cuentas.csv` pero existe el temporal (corte durante el guardado) se recupera desde el temporal.
- Al cargar se descartan lineas con usuarios repetidos, saldos o contadores negativos y `mejor_mano` fuera de rango.
- Pruebas nuevas en `08_pruebas/test_cuentas.cpp` para esas validaciones y la recuperacion.
