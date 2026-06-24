#include "heap.h"
#include <stdlib.h>
#include <string.h>
#define MIN_TAM 2
#define FACTOR 2

struct heap {
    void** datos;
    size_t tam;
    size_t cant;
    cmp_func_t comparar;
};

bool es_mayor(void** datos, int(*cmp)(const void*,const void*),size_t pos1 ,size_t pos2) {
    return cmp(datos[pos1],datos[pos2]) > 0;
}

void swap(void** datos, size_t pos1, size_t pos2) {
    void* aux = datos[pos1];
    datos[pos1] = datos[pos2];
    datos[pos2] = aux;
}

size_t calcular_mayor(void** datos,int(*cmp)(const void*,const void*), size_t padre, size_t hijo_izq, size_t hijo_der, size_t cant) {
    if (hijo_izq >= cant) return padre;
    if (hijo_der < cant) {
        if (es_mayor(datos,cmp,hijo_izq,padre) || es_mayor(datos,cmp,hijo_der,padre)) {
        if (es_mayor(datos,cmp,hijo_izq,hijo_der)) return hijo_izq;
        return hijo_der; 
        }
    }
    if (es_mayor(datos,cmp,padre,hijo_izq)) return padre;
    return hijo_izq;
}

bool down_heap(void** datos, int (*cmp)(const void*,const void*), size_t pos, size_t cant) {
    if (pos >= cant) return true;
    size_t hijo_izq = (2*pos) + 1;
    size_t hijo_der = hijo_izq + 1;
    size_t mayor = calcular_mayor(datos,cmp,pos,hijo_izq,hijo_der,cant);
    if (mayor == pos) return true;
    swap(datos,pos,mayor);
    return down_heap(datos,cmp,mayor,cant);
}


void heap_sort(void *elementos[], size_t cant, cmp_func_t cmp) {
    for (size_t i = 0; i < cant; i++) {
        down_heap(elementos, cmp, cant - 1 - i, cant);
    }
    for (size_t j = 0; j < cant; j++) {
        swap(elementos,0,cant - 1 - j);
        down_heap(elementos, cmp, 0, cant - 1 -j);
    }
}

heap_t *heap_crear(cmp_func_t cmp) {
    if (!cmp) return NULL;
    heap_t* heap_nuevo = malloc(sizeof(heap_t));
    if (!heap_nuevo) return NULL;
    heap_nuevo -> datos = malloc(sizeof(void*) * MIN_TAM);
    if (!heap_nuevo -> datos) return NULL;
    heap_nuevo -> tam = MIN_TAM;
    heap_nuevo -> cant = 0;
    heap_nuevo -> comparar = cmp;
    return heap_nuevo;
}

heap_t *heap_crear_arr(void *arreglo[], size_t n, cmp_func_t cmp) {
    if (!cmp) return NULL;
    heap_t* heap_nuevo = malloc(sizeof(heap_t));
    if(!heap_nuevo) return NULL;
    heap_nuevo -> datos = malloc(sizeof(void*) * n);
    if(!heap_nuevo -> datos) return NULL;
    memcpy(heap_nuevo -> datos,arreglo,sizeof(void*) * n);
    heap_nuevo -> cant = n;
    heap_nuevo -> tam = n;
    heap_nuevo -> comparar = cmp;
    for (size_t i = 0; i < n; i++) {
        down_heap(heap_nuevo -> datos, heap_nuevo -> comparar,n - 1 - i, heap_nuevo -> cant);
    }
    return heap_nuevo;
}

bool redimension(heap_t* heap) {
    size_t nuevo_tam = 0;
    if (heap -> cant == heap -> tam) nuevo_tam = heap -> tam * FACTOR;
    if (heap -> tam > MIN_TAM && heap -> cant < (heap -> tam / (FACTOR * FACTOR))) nuevo_tam = heap -> tam / FACTOR;
    if (!nuevo_tam) return true;
    void** datos_nuevos = realloc(heap -> datos, sizeof(void*) * nuevo_tam);
    if (datos_nuevos == NULL) return false;
    heap -> datos = datos_nuevos;
    heap -> tam = nuevo_tam;
    return true;
}

bool up_heap(heap_t* heap, size_t pos) {
    if (pos == 0) return true;
    size_t padre = (pos - 1) / 2;;
    if (!es_mayor(heap -> datos,heap -> comparar,pos,padre)) return true;
    swap(heap -> datos,pos,padre);
    return up_heap(heap,padre);
}

bool heap_encolar(heap_t *heap, void *elem) {
    if (!redimension(heap)) return false;
    heap -> datos[heap -> cant] = elem;
    heap -> cant++;
    up_heap(heap, heap -> cant - 1);
    return true;
}

void *heap_desencolar(heap_t *heap) {
    redimension(heap);
    if(!heap -> cant) return NULL;
    swap(heap -> datos, 0, heap -> cant - 1);
    heap -> cant--;
    down_heap(heap -> datos, heap -> comparar, 0, heap -> cant);
    return heap -> datos[heap -> cant];
}

size_t heap_cantidad(const heap_t *heap) {
    return heap -> cant;
}

bool heap_esta_vacio(const heap_t *heap) {
    return !heap -> cant;
}

void* heap_ver_max(const heap_t* heap) {
    if (!heap -> cant) return NULL;
    return heap -> datos[0];
}

void heap_destruir(heap_t *heap, void (*destruir_elemento)(void *e)) {
    if (destruir_elemento != NULL) {
        for (int i = 0; i < heap -> cant; i++) {
            destruir_elemento(heap -> datos[i]);
        }
    }
    free(heap -> datos);
    free(heap);
}