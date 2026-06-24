#include "cola.h"
#include "testing.h"
#include <stddef.h>
#include <stdlib.h>


/* ******************************************************************
 *                   PRUEBAS UNITARIAS ALUMNO
 * *****************************************************************/
int* crear_vector_fijo(int x) {
    int* vector = malloc(sizeof(int) * x);
    for( int i = 0 ;i != x; i++) {
        vector[i] = i;
    };
    return vector;
}

void destruir_vector_fijo(void* vector) {
    free(vector);
}

void encolar_varios_elementos(cola_t* cola, int* vector,int largo) {
    for(size_t i = 0;i != largo; i++) {
        cola_encolar(cola,&vector[i]);
    };
}

void funcion_aux_prueba_volumen(cola_t* cola, int vec[]) {
    int i = 0;
    int contador_error_primero = 0;
    int contador_error_desencolar = 0;
    while (!cola_esta_vacia(cola)) {
        if (cola_ver_primero(cola) != &vec[i]) contador_error_primero++;
        void* x = cola_desencolar(cola);
        if (x != &vec[i]) contador_error_desencolar++;
        i++;
    };
    print_test("el primero de la cola coincide con el vector en todas las posiciones",!contador_error_primero);
    print_test("el elemento desencolado coincide con el orden en el que se encolaron en todas las pos",!contador_error_desencolar);  
}

void pruebas_unitarias() {
    int a = 10;

    cola_t* cola1 = cola_crear();
    print_test("se creo una cola correctamente", cola1 != NULL);
    print_test("la nueva cola esta vacia", cola_esta_vacia(cola1) == true);
    print_test("no se puede ver el primero de una cola vacia", cola_ver_primero(cola1) == NULL);
    print_test("no se puede deseconlar de una cola vacia", cola_desencolar(cola1) == NULL);

    cola_encolar(cola1,&a);
    print_test("la cola contiene un elemento", cola_esta_vacia(cola1) == false);
    print_test("se puede ver primero y coincide con el primer elemento encolado", cola_ver_primero(cola1) == &a);

    void* y = cola_desencolar(cola1);
    print_test("desencolar devuelve el primer elemento", y == &a);
    print_test("la cola vuelve a estar vacia", cola_esta_vacia(cola1) == true);

    cola_destruir(cola1,NULL);
    print_test("se destruyo la cola", true);
}

void prueblas_con_null() {
    /*pruebo apilar el elemento null*/
    cola_t* cola3 = cola_crear();
    void* puntero_null = NULL;
    cola_encolar(cola3,&puntero_null);
    print_test("se puede encolar el elemento NULL", cola_ver_primero(cola3) == &puntero_null);
    cola_destruir(cola3,NULL);
    print_test("Se destruyo la cola",true);
}

void pruebas_de_volumen() {

    /*crea un vector de 1000 elementos, cada uno con un valor distinto int y crea una cola*/
    int x = 1000;
    int largo = 1000;
    int* vector = crear_vector_fijo(x);
    cola_t* cola2 = cola_crear();
    /*se encolan las direcciones de memoria a cada uno de los elementos del vector*/
    encolar_varios_elementos(cola2,vector,largo);

    funcion_aux_prueba_volumen(cola2, vector);
    print_test("la cola vuelve a estar vacia", cola_esta_vacia(cola2));
    cola_destruir(cola2,NULL);
    free(vector);
    print_test("se destruyo la cola",true);
}

void pruebas_liberar_memoria() {
    /*pruebo liberar la memoria de la cola pasandole una funcion a cola_destruir();*/
    int z = 1000;
    cola_t* cola4 = cola_crear();
    int* vector2 = crear_vector_fijo(z);
    cola_encolar(cola4,vector2);
    print_test("se encolo correctamente el vector",cola_ver_primero(cola4) == vector2);
    cola_destruir(cola4,destruir_vector_fijo);
}


void pruebas_cola_alumno() {

    pruebas_unitarias();
    prueblas_con_null();
    pruebas_de_volumen();
    pruebas_liberar_memoria();

}