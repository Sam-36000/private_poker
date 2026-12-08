# ============================================================
# Makefile - compila el juego y las pruebas
#   make          -> compila el juego (ejecutable: poker)
#   make pruebas  -> compila y ejecuta TODAS las pruebas
#   make limpiar  -> borra los ejecutables
# En Windows (MinGW) usar: mingw32-make   (o usar compilar.bat)
# ============================================================
CXX = g++
FLAGS = -std=c++11 -Wall -Wextra -I.

CORE = 02_core/carta.cpp 02_core/mazo.cpp 02_core/resultado_mano.cpp 02_core/evaluador.cpp 02_core/jugador.cpp 02_core/utilidades.cpp
APUESTAS = 03_apuestas/accion.cpp 03_apuestas/estado_ronda.cpp 03_apuestas/ronda_apuestas.cpp 03_apuestas/bote.cpp
JUEGO = 04_juego/mesa.cpp
CUENTAS = 05_cuentas/estadisticas.cpp 05_cuentas/hash_clave.cpp 05_cuentas/cuenta.cpp 05_cuentas/gestor_cuentas.cpp 05_cuentas/almacen.cpp
INTERFAZ = 06_interfaz/consola.cpp
AYUDA = 08_pruebas/ayuda_pruebas.cpp
TODO = $(CORE) $(APUESTAS) $(JUEGO) $(CUENTAS)

poker:
	$(CXX) $(FLAGS) 07_integracion/main.cpp $(TODO) $(INTERFAZ) -o poker

pruebas:
	$(CXX) $(FLAGS) 08_pruebas/test_evaluador.cpp $(AYUDA) $(TODO) -o test_evaluador
	$(CXX) $(FLAGS) 08_pruebas/test_mazo.cpp $(AYUDA) $(TODO) -o test_mazo
	$(CXX) $(FLAGS) 08_pruebas/test_apuestas.cpp $(AYUDA) $(TODO) -o test_apuestas
	$(CXX) $(FLAGS) 08_pruebas/test_bote.cpp $(AYUDA) $(TODO) -o test_bote
	$(CXX) $(FLAGS) 08_pruebas/test_cuentas.cpp $(AYUDA) $(TODO) -o test_cuentas
	$(CXX) $(FLAGS) 08_pruebas/test_mano_completa.cpp $(AYUDA) $(TODO) -o test_mano_completa
	./test_evaluador
	./test_mazo
	./test_apuestas
	./test_bote
	./test_cuentas
	./test_mano_completa

limpiar:
	rm -f poker test_evaluador test_mazo test_apuestas test_bote test_cuentas test_mano_completa
