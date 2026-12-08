#include "03_apuestas/accion.h"

Accion crear_accion(Tipo_accion tipo) {
    Accion a;
    a.tipo = tipo;
    a.monto = 0;
    return a;
}

Accion crear_accion_con_monto(Tipo_accion tipo, int monto) {
    Accion a;
    a.tipo = tipo;
    a.monto = monto;
    return a;
}
