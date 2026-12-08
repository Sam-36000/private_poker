#include "02_core/utilidades.h"
using namespace std;

string recortar(string texto) {
    int largo = texto.size();
    int inicio = 0;
    int fin = largo - 1;
    // avanzar mientras haya espacios al principio
    while (inicio <= fin && (texto[inicio] == ' ' || texto[inicio] == '\t' || texto[inicio] == '\r')) {
        inicio++;
    }
    // retroceder mientras haya espacios al final
    while (fin >= inicio && (texto[fin] == ' ' || texto[fin] == '\t' || texto[fin] == '\r')) {
        fin--;
    }
    if (inicio > fin) {
        return "";
    }
    return texto.substr(inicio, fin - inicio + 1);
}

bool texto_a_entero(string texto, int& valor) {
    texto = recortar(texto);
    int largo = texto.size();
    if (largo == 0) {
        return false;
    }
    int inicio = 0;
    bool negativo = false;
    if (texto[0] == '-') {
        negativo = true;
        inicio = 1;
    }
    if (inicio >= largo) {
        return false;            // solo habia un '-'
    }
    if (largo - inicio > 9) {
        return false;            // demasiados digitos: evita desbordar un int
    }
    int resultado = 0;
    for (int i = inicio; i < largo; i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;        // aparecio algo que no es digito
        }
        resultado = resultado * 10 + (texto[i] - '0');
    }
    if (negativo) {
        resultado = -resultado;
    }
    valor = resultado;
    return true;
}

string a_minusculas(string texto) {
    int largo = texto.size();
    for (int i = 0; i < largo; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] + 32;   // diferencia entre mayuscula y minuscula en ASCII
        }
    }
    return texto;
}
