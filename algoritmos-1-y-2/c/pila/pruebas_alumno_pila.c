#include "pila.h"
#include "testing.h"
#include <stddef.h>
#include <stdlib.h>

/* ******************************************************************
 *                   PRUEBAS UNITARIAS ALUMNO
 * *****************************************************************/
/*crea un vector de 1000 elementos, cada uno con un valor distinto int*/
int* crear_vector_y_guardar_posiciones(int largo) {
    int* vector = malloc(sizeof(int)*largo);
    for( int i = 0;i != largo; i++) {
        vector[i] = i;
    };
    return vector;
}

void apilar_elementos_y_verificar_tope(pila_t* pila, int* vector,int largo) {
    int contador_errores = 0;
    for (int i = 0; i != largo; i++ ) {
        pila_apilar(pila,&vector[i]);
        if (pila_ver_tope(pila) != &vector[i]) contador_errores++;
    };
    print_test("el tope coincide con el ultimo elemento apilado cada vez que se apilo", !contador_errores);
}

void verificar_desapilar_y_nuevo_tope(pila_t* pila, int* vector,int largo) {
    int contador = 1;
    int contador_errores_tope = 0;
    int contador_errores_desapilar = 0;
    while (!pila_esta_vacia(pila)) {
        if (pila_ver_tope(pila) != &vector[largo-contador]) contador_errores_tope++;
        void* dato_desapilado = pila_desapilar(pila);
        if (dato_desapilado != &vector[largo-contador]) contador_errores_desapilar++;
        contador++;
    };
    print_test("el primero de la pila coincide con el vector en todas las posiciones",!contador_errores_tope);
    print_test("el elemento desencolado coincide con el orden en el que se encolaron en todas las pos",!contador_errores_desapilar);  
}

void pruebas_unitarias() {

    int a = 2;

    pila_t* pila1 = pila_crear();
    print_test("se creo una pila correctamente", pila1 != NULL);
    print_test("la nueva pila esta vacia", pila_esta_vacia(pila1) == true);
    print_test("no se puede ver tope de una pila vacia", pila_ver_tope(pila1) == NULL);
    print_test("no se puede desapilar de una pila vacia", pila_desapilar(pila1) == NULL);

    pila_apilar(pila1,&a);
    print_test("la pila contiene un elemento", pila_esta_vacia(pila1) == false);
    print_test("se puede ver tope y coincide con el primer elemento", pila_ver_tope(pila1) == &a);

    void* y = pila_desapilar(pila1);
    print_test("desapilar devuelve el primer elemento", y == &a);
    print_test("la pila vuelve a estar vacia", pila_esta_vacia(pila1) == true);

    pila_destruir(pila1);
    print_test("se destruyo la pila", true);
}

void pruebas_de_volumen() {

    int largo = 1000;
    int* vector = crear_vector_y_guardar_posiciones(largo);
    pila_t* pila2 = pila_crear();
    print_test("se creo una pila correctamente", pila2 != NULL);
    apilar_elementos_y_verificar_tope(pila2,vector,largo);
    verificar_desapilar_y_nuevo_tope(pila2,vector,largo);
    print_test("la pila vuelve a estar vacia", pila_esta_vacia(pila2) == true);
    print_test("no se puede ver el tope al estar vacia", pila_ver_tope(pila2) == NULL);
    pila_destruir(pila2);
    print_test("se destruyo la pila", true);
    free(vector);
}

void pruebas_con_null() {
    /*pruebo apilar el elemento null*/
    pila_t* pila3 = pila_crear();
    print_test("se creo una pila correctamente", pila3 != NULL);
    void* puntero_null = NULL;
    pila_apilar(pila3,&puntero_null);
    print_test("se puede apilar el elemento NULL", pila_ver_tope(pila3) == &puntero_null);
    pila_destruir(pila3);
    print_test("se destruyo la pila", true);

}

void pruebas_pila_alumno() {

    pruebas_unitarias();
    pruebas_de_volumen();
    pruebas_con_null();

}