// ============================================================
// utilidades.h  -  Funciones pequenas de texto que usan varios modulos
// ============================================================
#pragma once
#include <string>

// Quita espacios, tabuladores y '\r' al inicio y al final del texto.
std::string recortar(std::string texto);

// Convierte un texto como "123" o "-45" en un entero.
// Devuelve true si el texto era un numero valido (y lo guarda en 'valor').
// Devuelve false si habia letras, estaba vacio o era demasiado largo.
// Se usa en lugar de stoi() para no depender de excepciones.
bool texto_a_entero(std::string texto, int& valor);

// Devuelve el texto con las letras A-Z convertidas a minusculas.
std::string a_minusculas(std::string texto);
