#include "lista.h"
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

bool duplicar ( void* numero, void* extra) {
    if (*(int*)extra < 5) return false;
    *(int*)numero = *(int*)numero * 2;
    return true;
}

bool avanzar_y_verificar(lista_iter_t* iter, int vector[], int x) {
    int errores = 0;
    int contador = 0;
    while (contador < x && !lista_iter_al_final(iter)) {
        if (lista_iter_ver_actual(iter) != &vector[contador]) errores++;
        lista_iter_avanzar(iter);
        contador++;
    };
    return !errores;
}

void agregar_al_final_y_verificar(lista_t* lista, int* vector,int largo) {
    int error_al_enlistar = 0;
    int error_largo = 0;
    for(size_t i = 0;i != largo; i++) {
        if (lista_largo(lista) != i) error_largo++;
        lista_insertar_ultimo(lista,&vector[i]);
        if (lista_ver_ultimo(lista) != &vector[i]) error_al_enlistar++;
    };
    print_test("el ultimo coincide con el ultimo agregado en todas las pos",!error_al_enlistar);
    print_test("el largo de la lista coincide con la cantidad de elementos siempre", !error_largo);
}


void agregar_al_inicio_y_verificar(lista_t* lista, int* vector,int largo) {
    int error_al_enlistar = 0;
    int error_largo = 0;
    for(size_t i = 0;i != largo; i++) {
        if (lista_largo(lista) != i) error_largo++;
        lista_insertar_primero(lista,&vector[i]);
        if (lista_ver_primero(lista) != &vector[i]) error_al_enlistar++;
    };
    print_test("el primero coincide con el ultimo agregado en todas las pos",!error_al_enlistar);
    print_test("el largo de la lista coincide con la cantidad de elementos siempre", !error_largo);
}

void borrar_primero_y_verificar(lista_t* lista, int vec[],int largo_vec) {
    int i = 0;
    int contador_error_primero = 0;
    int contador_error_desenlistar = 0;
    int contador_error_largo = 0;
    while (!lista_esta_vacia(lista)) {
        if (lista_ver_primero(lista) != &vec[i]) contador_error_primero++;
        if (lista_largo(lista) != (largo_vec - i)) contador_error_largo++;
        void* x = lista_borrar_primero(lista);
        if (x != &vec[i]) contador_error_desenlistar++;
        i++;
    };
    print_test("el largo de la lista coincide con la cantidad de elementos siempre", !contador_error_largo);
    print_test("el primero de la lista coincide con el vector en todas las posiciones",!contador_error_primero);
    print_test("el elemento borrado coincide con el orden en el que se enlistaron en todas las pos",!contador_error_desenlistar);  
}

void borrar_prim_y_verificar_al_revez(lista_t* lista, int vec[],int largo_vec) {
    int i = 0;
    int contador_error_primero = 0;
    int contador_error_desenlistar = 0;
    int contador_error_largo = 0;
    while (!lista_esta_vacia(lista)) {
        if (lista_ver_primero(lista) != &vec[largo_vec - i-1]) contador_error_primero++;
        if (lista_largo(lista) != (largo_vec - i)) contador_error_largo++;
        void* x = lista_borrar_primero(lista);
        if (x != &vec[largo_vec - i - 1]) contador_error_desenlistar++;
        i++;
    };
    print_test("el largo de la lista coincide con la cantidad de elementos siempre", !contador_error_largo);
    print_test("el primero de la lista coincide con el vector en todas las posiciones",!contador_error_primero);
    print_test("el elemento borrado coincide con el orden en el que se enlistaron en todas las pos",!contador_error_desenlistar);  
}

void pruebas_unitarias() {
    int a = 10;

    lista_t* lista1 = lista_crear();
    print_test("se creo una lista correctamente", lista1 != NULL);
    print_test("la nueva lista esta vacia", lista_esta_vacia(lista1) == true);
    print_test("no se puede ver el primero de una lista vacia", lista_ver_primero(lista1) == NULL);
    print_test("no se puede deseconlar de una lista vacia", lista_borrar_primero(lista1) == NULL);

    lista_insertar_ultimo(lista1,&a);
    print_test("la lista contiene un elemento", lista_esta_vacia(lista1) == false);
    print_test("se puede ver primero y coincide con el primer elemento enlistado", lista_ver_primero(lista1) == &a);

    void* y = lista_borrar_primero(lista1);
    print_test("desenlistar devuelve el primer elemento", y == &a);
    print_test("la lista vuelve a estar vacia", lista_esta_vacia(lista1) == true);

    lista_destruir(lista1,NULL);
    print_test("se destruyo la lista", true);
}

void prueblas_con_null() {
    /*pruebo apilar el elemento null*/
    lista_t* lista3 = lista_crear();
    void* puntero_null = NULL;
    lista_insertar_ultimo(lista3,&puntero_null);
    print_test("se puede enlistar el elemento NULL", lista_ver_primero(lista3) == &puntero_null);
    lista_destruir(lista3,NULL);
    print_test("Se destruyo la lista",true);
}

void pruebas_de_volumen() {

    /*crea un vector de 1000 elementos, cada uno con un valor distinto int y crea una lista*/
    int largo = 1000;
    int* vector = crear_vector_fijo(largo);
    lista_t* lista2 = lista_crear();
    /*se enlistan las direcciones de memoria a cada uno de los elementos del vector*/
    agregar_al_final_y_verificar(lista2,vector,largo);

    borrar_primero_y_verificar(lista2, vector,largo);
    print_test("la lista vuelve a estar vacia", lista_esta_vacia(lista2));
    lista_destruir(lista2,NULL);
    print_test("se destruyo la lista",true);

    lista_t* lista3 = lista_crear();
    /*se enlistan las direcciones de memoria a cada uno de los elementos del vector*/
    agregar_al_inicio_y_verificar(lista3,vector,largo);
    borrar_prim_y_verificar_al_revez(lista3,vector,largo);
    lista_destruir(lista3,NULL);
    print_test("se destruyo la lista",true);
    free(vector);
}

void pruebas_liberar_memoria() {
    /*pruebo liberar la memoria de la lista pasandole una funcion a lista_destruir();*/
    int z = 1000;
    lista_t* lista4 = lista_crear();
    int* vector2 = crear_vector_fijo(z);
    lista_insertar_ultimo(lista4,vector2);
    print_test("se encolo correctamente el vector",lista_ver_primero(lista4) == vector2);
    lista_destruir(lista4,destruir_vector_fijo);
    print_test("se destruyo la lista",true);
}

void prueba_iterador_interno() {
    int arreglo[] = {1,2,3,4,5,6,7,8,9,10};
    int largo = 10;
    int contador = 0;
    int contador_errores = 0;
    lista_t* lista5 = lista_crear();
    for(int i = 0; i < largo; i++) {
        lista_insertar_ultimo(lista5,&arreglo[i]);
        lista_iterar(lista5,duplicar,&contador);
    };
    for(int i = 0; i < contador; i++) {
        int dato = *(int*)lista_borrar_primero(lista5);
        if (dato == arreglo[i]*2) contador_errores++;
    };
    print_test("se modifico el valor de los datos correctamente en las pos pedidas",!contador_errores);
    lista_destruir(lista5,NULL);
}

void prueba_iterador_externo_unitarias() {

    int a = 10;
    lista_t* lista6 = lista_crear();
    lista_iter_t* iterador1 = lista_iter_crear(lista6);
    print_test("se creo correctamente el iterador", iterador1 != NULL);
    print_test("no puedo iterar una lista vacia", !lista_iter_avanzar(iterador1));
    print_test("no se puede borrar un elemento de una lista vacia", lista_iter_borrar(iterador1) == NULL);
    print_test("no se puede ver actual en una lista vacia", lista_iter_ver_actual(iterador1) == NULL);
    print_test("se esta al final de una lista vacia",lista_iter_al_final(iterador1));

    lista_iter_insertar(iterador1,&a);
    print_test("el primero es igual al elemento insertado", lista_ver_primero(lista6) == &a);
    print_test("el iterador no esta al final de la lista", !lista_iter_al_final(iterador1));
    print_test("el iterador esta sobre el nuevo elemento", lista_iter_ver_actual(iterador1) == &a);
    lista_iter_destruir(iterador1);
    print_test("se destruyo el iterador", true);

    lista_iter_t* iterador2 = lista_iter_crear(lista6);
    void* y = lista_iter_borrar(iterador2);
    print_test("borrar un elemento con iter devuelve el primer elemento", y == &a);
    print_test("el iterador vuelve a estar al final", lista_iter_al_final(iterador2));

    lista_iter_destruir(iterador2);
    print_test("se destruyo el iterador", true);
    lista_destruir(lista6,NULL);

}

void pruebas_iterador_en_medio() {
    int arreglo[] = {1,2,3,4,5,6,7,8,9,10};
    int largo = 10;
    lista_t* lista7 = lista_crear();
    int dato = 10;
    for(int i = 0; i < largo; i++) {
        lista_insertar_ultimo(lista7,&arreglo[i]);
    };
    lista_iter_t* iterador3 = lista_iter_crear(lista7);
    print_test("al avanzar se itera la lista en el orden correcto",avanzar_y_verificar(iterador3, arreglo, largo/2));
    lista_iter_insertar(iterador3, &dato);
    lista_iter_t* iterador4 = lista_iter_crear(lista7);
    avanzar_y_verificar(iterador4,arreglo,largo/2);
    print_test("el elemento insertado en el medio se encuentra en la pos correcta", lista_iter_ver_actual(iterador4)==&dato);
    lista_iter_borrar(iterador4);
    lista_iter_t* iterador5 = lista_iter_crear(lista7);
    print_test("se elimino el elemento nuevo y vuelve a estar como en el inicio" ,avanzar_y_verificar(iterador5,arreglo,largo));
    lista_iter_destruir(iterador3);
    lista_iter_destruir(iterador4);
    lista_iter_destruir(iterador5);
    lista_destruir(lista7,NULL);
}   

void pruebas_lista_alumno() {

    pruebas_unitarias();
    prueblas_con_null();
    pruebas_de_volumen();
    pruebas_liberar_memoria();
    prueba_iterador_interno();
    prueba_iterador_externo_unitarias();
    pruebas_iterador_en_medio();

}
