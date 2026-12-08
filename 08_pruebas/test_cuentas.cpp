// Pruebas de cuentas, hash y archivo.
#include <iostream>
#include <cstdio>
#include "08_pruebas/ayuda_pruebas.h"
#include "05_cuentas/gestor_cuentas.h"
#include "05_cuentas/almacen.h"
#include "05_cuentas/hash_clave.h"
using namespace std;

int main() {
    cout << "== Hash ==" << endl;
    comprobar(calcular_hash("abc", "clave") == calcular_hash("abc", "clave"), "misma sal y clave: mismo hash");
    comprobar(calcular_hash("abc", "clave") != calcular_hash("abc", "clavf"), "clave distinta: hash distinto");
    comprobar(calcular_hash("abc", "clave") != calcular_hash("abd", "clave"), "sal distinta: hash distinto");
    comprobar(generar_sal().size() == 8, "la sal tiene 8 caracteres");

    cout << endl << "== Cuenta ==" << endl;
    Cuenta c;
    c.crear("ana", "secreta1", 1000);
    comprobar(c.verificar_clave("secreta1"), "clave correcta");
    comprobar(!c.verificar_clave("otra"), "clave incorrecta se rechaza");
    comprobar(c.hash() != "secreta1", "el hash no es la clave en texto plano");
    comprobar(c.retirar_saldo(400) && c.saldo() == 600, "retirar 400 deja 600");
    comprobar(!c.retirar_saldo(700) && c.saldo() == 600, "no se puede retirar mas del saldo (no cambia nada)");
    c.depositar(50);
    comprobar(c.saldo() == 650, "depositar 50");

    cout << endl << "== Gestor de cuentas ==" << endl;
    Gestor_cuentas g;
    string motivo;
    comprobar(g.registrar("Ana", "clave123", motivo), "registrar Ana");
    comprobar(g.cuenta(0).saldo() == SALDO_INICIAL, "saldo inicial correcto");
    comprobar(!g.registrar("ana", "otraclave", motivo), "usuario repetido (sin distinguir mayusculas) se rechaza");
    comprobar(!g.registrar("a,b", "clave123", motivo), "usuario con coma se rechaza");
    comprobar(!g.registrar("ab", "clave123", motivo), "usuario muy corto se rechaza");
    comprobar(!g.registrar("luis", "123", motivo), "clave muy corta se rechaza");
    comprobar(g.registrar("luis", "clave456", motivo), "registrar luis");
    comprobar(g.iniciar_sesion("ANA", "clave123") == 0, "login correcto (sin distinguir mayusculas del usuario)");
    comprobar(g.iniciar_sesion("ana", "mala") == -1, "login con clave incorrecta falla");
    comprobar(g.iniciar_sesion("nadie", "clave123") == -1, "login con usuario inexistente falla");

    cout << endl << "== Guardar y cargar ==" << endl;
    g.cuenta(0).estadisticas().manos_jugadas = 12;
    g.cuenta(0).estadisticas().mejor_mano = 6;
    g.cuenta(0).estadisticas().balance = -250;       // balance negativo
    g.cuenta(1).retirar_saldo(1000);
    string ruta = "prueba_cuentas.tmp.csv";
    comprobar(guardar_cuentas(g, ruta), "guardar en archivo");

    Gestor_cuentas g2;
    int danadas = 0;
    comprobar(cargar_cuentas(g2, ruta, danadas), "cargar el archivo");
    comprobar(danadas == 0, "ninguna linea danada");
    comprobar(g2.cantidad() == 2, "se cargaron 2 cuentas");
    comprobar(g2.cuenta(0).usuario() == "Ana" && g2.cuenta(0).saldo() == SALDO_INICIAL, "usuario y saldo coinciden");
    comprobar(g2.cuenta(0).estadisticas().manos_jugadas == 12, "manos_jugadas coincide");
    comprobar(g2.cuenta(0).estadisticas().mejor_mano == 6, "mejor_mano coincide");
    comprobar(g2.cuenta(0).estadisticas().balance == -250, "balance negativo coincide");
    comprobar(g2.cuenta(1).saldo() == SALDO_INICIAL - 1000, "saldo de luis coincide");
    comprobar(g2.iniciar_sesion("ana", "clave123") == 0, "la clave sigue funcionando tras cargar (sal y hash guardados)");
    remove(ruta.c_str());

    cout << endl << "== Archivo ausente y archivo danado ==" << endl;
    Gestor_cuentas g3;
    comprobar(cargar_cuentas(g3, "no_existe_este_archivo.csv", danadas) && g3.cantidad() == 0, "archivo que no existe = primer arranque (cero cuentas)");

    // se escribe a mano un archivo con una linea buena y dos danadas
    string ruta2 = "prueba_danada.tmp.csv";
    FILE* f = fopen(ruta2.c_str(), "w");
    fputs("usuario,sal,hash,saldo,manos_jugadas,manos_ganadas,partidas_jugadas,partidas_ganadas,mayor_bote,mejor_mano,balance\n", f);
    fputs("bien,abcdefgh,12345,100,1,1,1,1,50,3,10\n", f);
    fputs("mal,solo,tres\n", f);
    fputs("peor,abcdefgh,12345,xx,1,1,1,1,50,3,10\n", f);
    fclose(f);
    Gestor_cuentas g4;
    cargar_cuentas(g4, ruta2, danadas);
    comprobar(g4.cantidad() == 1 && danadas == 2, "se carga la linea buena y se saltan las 2 danadas");
    remove(ruta2.c_str());

    cout << endl << "== Validaciones al cargar ==" << endl;
    const char* encabezado = "usuario,sal,hash,saldo,manos_jugadas,manos_ganadas,partidas_jugadas,partidas_ganadas,mayor_bote,mejor_mano,balance\n";
    string ruta3 = "prueba_validacion.tmp.csv";
    f = fopen(ruta3.c_str(), "w");
    fputs(encabezado, f);
    fputs("ana,abcdefgh,12345,100,1,1,1,1,50,3,10\n", f);     // buena
    fputs("ANA,abcdefgh,12345,100,1,1,1,1,50,3,10\n", f);     // repetida (sin distinguir mayusculas)
    fputs("neg,abcdefgh,12345,-5,1,1,1,1,50,3,10\n", f);      // saldo negativo
    fputs("raro,abcdefgh,12345,100,1,1,1,1,50,99,10\n", f);   // mejor_mano fuera de rango
    fputs("sinsal,,12345,100,1,1,1,1,50,3,10\n", f);          // sal vacia
    fputs("ok2,abcdefgh,12345,100,1,1,1,1,50,-1,-30\n", f);   // buena: sin mejor mano y balance negativo
    fclose(f);
    Gestor_cuentas g5;
    cargar_cuentas(g5, ruta3, danadas);
    comprobar(g5.cantidad() == 2 && danadas == 4, "se cargan 2 cuentas validas y se saltan 4 con datos invalidos");
    comprobar(g5.cuenta(1).usuario() == "ok2" && g5.cuenta(1).estadisticas().balance == -30,
              "balance negativo y mejor_mano = -1 SI son validos");
    remove(ruta3.c_str());

    cout << endl << "== Recuperacion desde el temporal ==" << endl;
    string ruta4 = "prueba_recuperacion.tmp.csv";
    remove(ruta4.c_str());
    f = fopen((ruta4 + ".tmp").c_str(), "w");          // simula un corte entre remove() y rename()
    fputs(encabezado, f);
    fputs("luis,abcdefgh,12345,300,2,1,1,0,40,2,-5\n", f);
    fclose(f);
    Gestor_cuentas g6;
    comprobar(cargar_cuentas(g6, ruta4, danadas) && g6.cantidad() == 1 && g6.cuenta(0).saldo() == 300,
              "sin archivo real, se recupera desde el temporal");
    f = fopen(ruta4.c_str(), "w");                     // ahora SI existe el archivo real
    fputs(encabezado, f);
    fputs("ana,abcdefgh,12345,100,1,1,1,1,50,3,10\n", f);
    fclose(f);
    Gestor_cuentas g7;
    cargar_cuentas(g7, ruta4, danadas);
    comprobar(g7.cantidad() == 1 && g7.cuenta(0).usuario() == "ana", "si existe el archivo real, se ignora el temporal");
    remove(ruta4.c_str());
    remove((ruta4 + ".tmp").c_str());

    comprobar(!guardar_cuentas(g, "carpeta_que_no_existe/x.csv"), "guardar en una carpeta inexistente devuelve false");

    return resumen();
}
