// ============================================================
// almacen.h  -  Leer y escribir las cuentas en un archivo CSV
// ------------------------------------------------------------
// Formato: una cuenta por linea, campos separados por comas.
//   usuario,sal,hash,saldo,manos_jugadas,manos_ganadas,partidas_jugadas,
//   partidas_ganadas,mayor_bote,mejor_mano,balance
// (la primera linea es el encabezado)
//
// Ruta recomendada: RELATIVA ("datos/cuentas.csv"), nunca "D:/...",
// para que funcione en cualquier computador del equipo.
// La carpeta datos/ esta en el .gitignore: NUNCA se sube al repositorio.
// ============================================================
#pragma once
#include <string>
#include "05_cuentas/gestor_cuentas.h"

// Guarda TODAS las cuentas. Para no corromper el archivo si algo falla a medias,
// escribe primero en un archivo temporal y despues lo renombra.
// Devuelve false si no se pudo escribir (por ejemplo, si no existe la carpeta).
bool guardar_cuentas(Gestor_cuentas& gestor, std::string ruta);

// Carga las cuentas del archivo en el gestor.
//   - Si el archivo NO existe (primer arranque) devuelve true con cero cuentas.
//   - Las lineas danadas se saltan y se cuentan en 'lineas_danadas'.
bool cargar_cuentas(Gestor_cuentas& gestor, std::string ruta, int& lineas_danadas);
