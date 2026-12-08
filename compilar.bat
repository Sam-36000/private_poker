@echo off
REM ============================================================
REM compilar.bat - Compila el juego en Windows (PowerShell o CMD)
REM Uso:   .\compilar.bat          -> genera poker.exe
REM        .\compilar.bat pruebas  -> compila y ejecuta las pruebas
REM Ejecutar SIEMPRE desde la carpeta raiz del proyecto.
REM ============================================================
set FLAGS=-std=c++11 -Wall -Wextra -I.
set CORE=02_core/carta.cpp 02_core/mazo.cpp 02_core/resultado_mano.cpp 02_core/evaluador.cpp 02_core/jugador.cpp 02_core/utilidades.cpp
set APUESTAS=03_apuestas/accion.cpp 03_apuestas/estado_ronda.cpp 03_apuestas/ronda_apuestas.cpp 03_apuestas/bote.cpp
set JUEGO=04_juego/mesa.cpp
set CUENTAS=05_cuentas/estadisticas.cpp 05_cuentas/hash_clave.cpp 05_cuentas/cuenta.cpp 05_cuentas/gestor_cuentas.cpp 05_cuentas/almacen.cpp
set TODO=%CORE% %APUESTAS% %JUEGO% %CUENTAS%

if "%1"=="pruebas" goto pruebas

g++ %FLAGS% 07_integracion/main.cpp %TODO% 06_interfaz/consola.cpp -o poker.exe
goto fin

:pruebas
for %%t in (evaluador mazo apuestas bote cuentas mano_completa) do (
    g++ %FLAGS% 08_pruebas/test_%%t.cpp 08_pruebas/ayuda_pruebas.cpp %TODO% -o test_%%t.exe
    test_%%t.exe
)

:fin
