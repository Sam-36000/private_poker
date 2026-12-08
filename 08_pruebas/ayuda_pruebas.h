// ============================================================
// ayuda_pruebas.h  -  Funciones comunes para todas las pruebas
// ------------------------------------------------------------
// Uso:
//   comprobar(condicion, "descripcion del caso");   // imprime OK o FALLO
//   return resumen();                               // al final de main()
// ============================================================
#pragma once
#include <string>

void comprobar(bool condicion, std::string nombre);
int resumen();          // imprime el total y devuelve 0 si todo paso, 1 si algo fallo
