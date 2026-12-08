// ============================================================
// hash_clave.h  -  Sal + hash de la contrasena
// ------------------------------------------------------------
// !!! AVISO DE SEGURIDAD (debe decirse tambien en el README) !!!
// Este hash esta hecho a mano para APRENDER el concepto
// (sal + hash, nunca contrasena en texto plano). NO es seguro
// para un sistema real. En un proyecto real se usaria una
// biblioteca con un algoritmo disenado para contrasenas
// (bcrypt, Argon2, PBKDF2).
// ============================================================
#pragma once
#include <string>

// Genera una sal aleatoria de 8 caracteres (letras y numeros).
// Requiere que main haya llamado a srand() una vez.
std::string generar_sal();

// Calcula el hash de (sal + clave). Misma sal y misma clave -> mismo hash.
std::string calcular_hash(std::string sal, std::string clave);
