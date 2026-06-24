#include "abb.h"
#include "testing.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int comparar(const char* clave1,const char* clave2) {
    int num1 = atoi(clave1);
    int num2 = atoi(clave2);
    if (num1 == num2) return 0;
    if (num1 < num2) return -1;
    return 1;
}

int comparar2(const char* clave1, const char* clave2) {
    return strcmp(clave1,clave2);
}


void pruebas_unitarias_abb(int (*cmp)(const char*,const char*), void (*destruir)(void*)) {
    printf("%s","pruebas unitarias abb\n");
    abb_t* arbol = abb_crear(cmp,destruir);
    print_test("el arbol fue creado", arbol);
    print_test("el arbol esta vacio",abb_cantidad(arbol) == 0);
    print_test("la clave A no pertenece al arbol", !abb_pertenece(arbol,"A"));
    print_test("no se puede obtener una clave que no pertenece", !abb_obtener(arbol,"A"));
    print_test("no se puede borrar una clave que no pertenece", !abb_borrar(arbol,"a"));

    abb_destruir(arbol);
    printf("\n");
}

void pruebas_unitarias_iter_abb(int (*cmp)(const char*,const char*), void (*destruir)(void*)) {
    printf("%s","pruebas unitarias iterador de abb\n");
    abb_t* arbol = abb_crear(cmp,destruir);
    abb_iter_t* iter = abb_iter_in_crear(arbol);
    print_test("crear iterador ", iter);
    print_test("iter esta al final", abb_iter_in_al_final(iter));
    print_test("iter avanzar es false", !abb_iter_in_avanzar(iter));
    print_test("iter ver actual es NULL", !abb_iter_in_ver_actual(iter));

    abb_iter_in_destruir(iter);
    abb_destruir(arbol);
    printf("\n");
}

void prueba_abb_insertar(int (*cmp)(const char*,const char*), void (*destruir)(void*)) {
    printf("%s","pruebas insertar en abb\n");
    abb_t* arbol = abb_crear(cmp,destruir);

    char *clave1 = "20", *valor1 = "guau";
    char *clave2 = "10", *valor2 = "miau";
    char *clave3 = "30", *valor3 = "mu";

    /* Inserta 1 valor y luego lo borra */
    print_test("insertar clave1", abb_guardar(arbol, clave1, valor1));
    print_test("la cantidad de elementos es 1", abb_cantidad(arbol) == 1);
    print_test("obtener clave1 es valor1", abb_obtener(arbol, clave1) == valor1);
    print_test("obtener clave1 es valor1", abb_obtener(arbol, clave1) == valor1);
    print_test("pertenece clave1, es true", abb_pertenece(arbol, clave1));
    print_test("borrar clave1, es valor1", abb_borrar(arbol, clave1) == valor1);
    print_test("la cantidad de elementos es 0", abb_cantidad(arbol) == 0);

    /* Inserta otros 2 valores y no los borra (se destruyen con el abb) */
    print_test("insertar clave2", abb_guardar(arbol, clave2, valor2));
    print_test("la cantidad de elementos es 1", abb_cantidad(arbol) == 1);
    print_test("obtener clave2 es valor2", abb_obtener(arbol, clave2) == valor2);
    print_test("obtener clave2 es valor2", abb_obtener(arbol, clave2) == valor2);
    print_test("pertenece clave2, es true", abb_pertenece(arbol, clave2));

    print_test("insertar clave3", abb_guardar(arbol, clave3, valor3));
    print_test("la cantidad de elementos es 2", abb_cantidad(arbol) == 2);
    print_test("obtener clave3 es valor3", abb_obtener(arbol, clave3) == valor3);
    print_test("obtener clave3 es valor3", abb_obtener(arbol, clave3) == valor3);
    print_test("pertenece clave3, es true", abb_pertenece(arbol, clave3));

    abb_destruir(arbol);
    printf("\n");
}

void prueba_abb_reemplazar(int (*cmp)(const char*,const char*), void (*destruir)(void*)) {
    printf("%s","pruebas reemplazar valores\n");
    abb_t* arbol = abb_crear(cmp,destruir);

    char *clave1 = "20", *valor1a = "guau", *valor1b = "warf";
    char *clave2 = "10", *valor2a = "miau", *valor2b = "meaow";

    /* Inserta 2 valores y luego los reemplaza */
    print_test("insertar clave1", abb_guardar(arbol, clave1, valor1a));
    print_test("obtener clave1 es valor1a", abb_obtener(arbol, clave1) == valor1a);
    print_test("obtener clave1 es valor1a", abb_obtener(arbol, clave1) == valor1a);
    print_test("insertar clave2", abb_guardar(arbol, clave2, valor2a));
    print_test("obtener clave2 es valor2a", abb_obtener(arbol, clave2) == valor2a);
    print_test("obtener clave2 es valor2a", abb_obtener(arbol, clave2) == valor2a);
    print_test("la cantidad de elementos es 2", abb_cantidad(arbol) == 2);

    print_test("insertar clave1 con otro valor", abb_guardar(arbol, clave1, valor1b));
    print_test("obtener clave1 es valor1b", abb_obtener(arbol, clave1) == valor1b);
    print_test("obtener clave1 es valor1b", abb_obtener(arbol, clave1) == valor1b);
    print_test("insertar clave2 con otro valor", abb_guardar(arbol, clave2, valor2b));
    print_test("obtener clave2 es valor2b", abb_obtener(arbol, clave2) == valor2b);
    print_test("obtener clave2 es valor2b", abb_obtener(arbol, clave2) == valor2b);
    print_test("la cantidad de elementos es 2", abb_cantidad(arbol) == 2);

    abb_destruir(arbol);
    printf("\n");
}

void prueba_abb_borrar(int (*cmp)(const char*,const char*), void (*destruir)(void*)) {
    printf("%s","pruebas simples de borrado\n");
    abb_t* arbol = abb_crear(cmp,destruir);

    char *clave1 = "20", *valor1 = "guau";
    char *clave2 = "10", *valor2 = "miau";
    char *clave3 = "30", *valor3 = "mu";

    /* Inserta 3 valores y luego los borra */
    print_test("insertar clave1", abb_guardar(arbol, clave1, valor1));
    print_test("insertar clave2", abb_guardar(arbol, clave2, valor2));
    print_test("insertar clave3", abb_guardar(arbol, clave3, valor3));

    /* Al borrar cada elemento comprueba que ya no está pero los otros sí. */
    print_test("pertenece clave3, es verdadero", abb_pertenece(arbol, clave3));
    print_test("borrar clave3, es valor3", abb_borrar(arbol, clave3) == valor3);
    print_test("borrar clave3, es NULL", !abb_borrar(arbol, clave3));
    print_test("pertenece clave3, es falso", !abb_pertenece(arbol, clave3));
    print_test("obtener clave3, es NULL", !abb_obtener(arbol, clave3));
    print_test("la cantidad de elementos es 2", abb_cantidad(arbol) == 2);

    print_test("pertenece clave1, es verdadero", abb_pertenece(arbol, clave1));
    print_test("borrar clave1, es valor1", abb_borrar(arbol, clave1) == valor1);
    print_test("borrar clave1, es NULL", !abb_borrar(arbol, clave1));
    print_test("pertenece clave1, es falso", !abb_pertenece(arbol, clave1));
    print_test("obtener clave1, es NULL", !abb_obtener(arbol, clave1));
    print_test("la cantidad de elementos es 1", abb_cantidad(arbol) == 1);

    print_test("pertenece clave2, es verdadero", abb_pertenece(arbol, clave2));
    print_test("borrar clave2, es valor2", abb_borrar(arbol, clave2) == valor2);
    print_test("borrar clave2, es NULL", !abb_borrar(arbol, clave2));
    print_test("pertenece clave2, es falso", !abb_pertenece(arbol, clave2));
    print_test("obtener clave2, es NULL", !abb_obtener(arbol, clave2));
    print_test("la cantidad de elementos es 0", abb_cantidad(arbol) == 0);

    abb_destruir(arbol);
    printf("\n");
}

void pruebas_de_borrad_raiz_y_dos_hijos (int (*cmp)(const char*, const char*), void (*destruir)(void*)) {
    printf("%s","pruebas de borrado de raiz y nodos con 2 hijos\n");

    abb_t* arbol = abb_crear(cmp,destruir);

    char* claves[] = {"20","10","30","5","15","25","40"};
    char* valores[] = {"A","B","C","D","E","F","G"};

    for (size_t i = 0; i < 7; i++) {
        abb_guardar(arbol,claves[i],valores[i]);
    }

    // claves "10" y "30" tienen 2 hijos"
    print_test("se borro clave 30", !cmp(abb_borrar(arbol,claves[2]),valores[2]));
    print_test("la clave 30 ya no pertenece", !abb_pertenece(arbol,claves[2]));
    print_test("se borro clave 10", !cmp(abb_borrar(arbol,claves[1]),valores[1]));
    print_test("la clave 30 ya no pertenece", !abb_pertenece(arbol,claves[1]));

    // clave "20" es la actual raiz
    print_test("se borro la raiz",!cmp(abb_borrar(arbol,claves[0]),valores[0]));
    print_test("la raiz ya no pertenece", !abb_pertenece(arbol,claves[0]));
    abb_destruir(arbol);
    printf("\n");
}

void prueba_abb_valor_null(int (*cmp)(const char*, const char*), void (*destruir)(void*)) {
    printf("%s", "pruebas abb con valor null\n");
    abb_t* arbol = abb_crear(cmp,destruir);

    char *clave = "20", *valor = NULL;

    /* Inserta 1 valor y luego lo borra */
    print_test("insertar clave vacia valor NULL", abb_guardar(arbol, clave, valor));
    print_test("la cantidad de elementos es 1", abb_cantidad(arbol) == 1);
    print_test("obtener clave vacia es valor NULL", abb_obtener(arbol, clave) == valor);
    print_test("pertenece clave vacia, es true", abb_pertenece(arbol, clave));
    print_test("borrar clave vacia, es valor NULL", abb_borrar(arbol, clave) == valor);
    print_test("la cantidad de elementos es 0", abb_cantidad(arbol) == 0);

    abb_destruir(arbol);
    printf("\n");
}

void prueba_iterar_abb(int (*cmp)(const char*, const char*), void (*destruir)(void*)) {

    printf("%s", "pruebas iterar abb con elementos\n");

    size_t contador_ver_actual = 0;
    size_t contador_avanzar = 0;

    abb_t* arbol = abb_crear(cmp,destruir);

    char* claves[] = {"20","10","30","5","15","25","40"};
    char* valores[] = {"A","B","C","D","E","F","G"};

    char* claves_ordenadas[] = {"5","10","15","20","25","30","40"};
    for (size_t i = 0; i < 7; i++) {
        abb_guardar(arbol,claves[i],valores[i]);
    }

    abb_iter_t* iter = abb_iter_in_crear(arbol);

    for (size_t i = 0; i < 7; i++) {
        if(strcmp(abb_iter_in_ver_actual(iter),claves_ordenadas[i])) contador_ver_actual++;
        if(!abb_iter_in_avanzar(iter)) contador_avanzar++;
    }

    abb_iter_in_avanzar(iter);

    print_test("el iterador recorre en el orden correcto", !contador_ver_actual);
    print_test("el iterador logro recorrer todos los elementos",!contador_avanzar);
    print_test("el iterador esta situado al final del arbol", abb_iter_in_al_final(iter));

    abb_iter_in_destruir(iter);
    abb_destruir(arbol);

}

void pruebas_iter_in_rango(int (*cmp)(const char*, const char*)) {

    abb_t* arbol = abb_crear(cmp,NULL);

    char* valores[] = {"D","B","F","A","C","E","G"};
    char* claves[] = {"DD_D","DD_B","DD_F","DD_A","DD_C","DD_E","DD_G"};

    for (size_t i = 0; i < 7; i++) {
        abb_guardar(arbol,claves[i],valores[i]);
    }

    lista_t* lista = abb_in_rango(arbol,NULL,NULL);

    while(!lista_esta_vacia(lista)) {
        char* actual = lista_borrar_primero(lista);
        printf("%s",actual);
    }
    lista_destruir(lista,NULL);
    abb_destruir(arbol);
}

void pruebas_abb_alumno() {
    pruebas_unitarias_abb(comparar,NULL);
    pruebas_unitarias_iter_abb(comparar,NULL);
    prueba_abb_insertar(comparar,NULL);
    prueba_abb_reemplazar(comparar,NULL);
    prueba_abb_borrar(comparar,NULL);
    pruebas_de_borrad_raiz_y_dos_hijos(comparar,NULL);
    prueba_abb_valor_null(comparar,NULL);
    prueba_iterar_abb(comparar,NULL);
    pruebas_iter_in_rango(comparar2);
}
