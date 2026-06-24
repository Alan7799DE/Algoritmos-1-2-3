#include "heap.h"
#include "testing.h"
#include <stdlib.h>
#include <string.h>


int comparar(const void* clave1,const void* clave2) {
    int num1 = atoi(clave1);
    int num2 = atoi(clave2);
    if (num1 == num2) return 0;
    if (num1 < num2) return -1;
    return 1;
}

void pruebas_unitarias() {

    heap_t* heap = heap_crear(comparar);

    print_test("el heap fue creado",heap);
    print_test("el heap esta vacio",heap_esta_vacio(heap));
    print_test("el heap contiene 0 elementos", !heap_cantidad(heap));
    print_test("ver maximo de un heap vacio devuelve NULL",!heap_ver_max(heap));
    print_test("desencolar de un heap vacio devuelve NULL",!heap_desencolar(heap));

    heap_destruir(heap,NULL);
    print_test("se destruyo el heap",true);

}

void pruebas_heap_insertar() {

    char *clave1 = "20";
    char *clave2 = "10";
    char *clave3 = "30";

    heap_t* heap = heap_crear(comparar);

    print_test("se encolo clave1",heap_encolar(heap,clave1));
    print_test("el heap tiene 1 elemento",heap_cantidad(heap) == 1);
    print_test("clave1 es el mayor elementos", !strcmp(heap_ver_max(heap),clave1));
    print_test("se encolo clave2",heap_encolar(heap,clave2));
    print_test("el heap tiene 2 elementos",heap_cantidad(heap) == 2);
    print_test("clave1 sigue siendo el mayor elemento", !strcmp(heap_ver_max(heap),clave1));
    print_test("se encolo clave3",heap_encolar(heap,clave3));
    print_test("el heap tiene 3 elementos",heap_cantidad(heap) == 3);
    print_test("clave3 es el nuevo maximo", !strcmp(heap_ver_max(heap),clave3));
    heap_destruir(heap,NULL);

    print_test("se destruyo el heap",true);

}


void prueba_heap_desencolar() {

    int error_encolar = 0;
    int error_maximo = 0;
    int error_cant = 0;

    int largo = 7;
    char* claves[] = {"10","20","30","40","50","60","70"};

    heap_t* heap = heap_crear(comparar);

    for (int i = 0; i < largo; i++){
        heap_encolar(heap,claves[i]);
    }

    for (int i = 0; i < largo - 1; i++) {
        if (strcmp(heap_desencolar(heap),claves[largo - 1- i]))error_encolar++;
        if (strcmp(heap_ver_max(heap),claves[largo - i - 2]))error_maximo++;
        if (heap_cantidad(heap) != largo - i - 1) error_cant++;
    }
    print_test("se desencolaron correctamente todos los elementos",!error_encolar);
    print_test("el maximo tras desencolar es siempre el correcto",!error_maximo);
    print_test("la cantidad de elementos es siempre la correcta",!error_cant);
    heap_destruir(heap,NULL);
}

void prueba_heap_crear_arr() {
    size_t largo = 7;
    char* claves[] = {"10","20","30","40","50","60","70"};
    heap_t* heap = heap_crear_arr((void**)claves,largo,comparar);

    size_t errores = 0;

    for (int i = 0; !heap_esta_vacio(heap); i++) {
        if (strcmp(heap_desencolar(heap),claves[largo - 1 - i])) errores++;
    }
    print_test("crear heap con array cumple con propiedad de heap",!errores);
    heap_destruir(heap,NULL);
}

void prueba_heap_sort() {
    size_t largo = 7;
    char* claves[] = {"70","60","50","40","30","20","10"};
    char* claves_ordenadas[] = {"10","20","30","40","50","60","70"};

    heap_sort((void**)claves,largo,comparar);

    size_t errores = 0;

    for (int i = 0; i < largo; i++) {
        if (strcmp(claves[i],claves_ordenadas[i])) errores++;
    }
    print_test("heap_sort ordena correctamente",!errores);
}


void pruebas_heap_alumno() {
    pruebas_unitarias();
    pruebas_heap_insertar();
    prueba_heap_desencolar();
    prueba_heap_crear_arr();
    prueba_heap_sort();
}
