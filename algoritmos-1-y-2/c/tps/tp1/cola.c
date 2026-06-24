#include "cola.h"
#include <stdlib.h>

typedef struct nodo {
    void* dato;
    struct nodo* prox;
}nodo_t;

nodo_t* nodo_crear(void* valor) {
    nodo_t* nodo_nuevo = malloc(sizeof(nodo_t));
    if (nodo_nuevo == NULL) return NULL;
    nodo_nuevo -> dato = valor;
    nodo_nuevo -> prox = NULL;
    return nodo_nuevo;
}

void nodo_destruir(nodo_t* nodo) {
    free(nodo);
}

struct cola {
    nodo_t* prim;
    nodo_t* ult;
};

/* *****************************************************************
 *                    PRIMITIVAS DE LA COLA
 * *****************************************************************/

cola_t* cola_crear(void) {
    cola_t* cola_nueva = malloc(sizeof(cola_t));
    if (cola_nueva == NULL) return NULL;
    cola_nueva -> prim = NULL;
    cola_nueva -> ult = NULL;
    return cola_nueva;
}

void cola_destruir(cola_t *cola, void (*funcion)(void*)) {
    while (!cola_esta_vacia(cola)) {
        void* nodo_a_destruir = cola_desencolar(cola);
        if (funcion != NULL) {
            funcion(nodo_a_destruir);
        };
    };
    free(cola);
}

bool cola_esta_vacia(const cola_t *cola) {
    return cola -> prim == NULL && cola -> ult == NULL;
}

bool cola_encolar(cola_t *cola, void* valor) {
    nodo_t* nuevo = nodo_crear(valor);
    if (nuevo == NULL) return false;

    if (cola_esta_vacia(cola)) {
        cola -> prim = nuevo;
    }else{
        cola -> ult -> prox = nuevo;
    };
    cola -> ult = nuevo;
    return true;
}

void* cola_ver_primero(const cola_t *cola) {
    if (cola_esta_vacia(cola)) return NULL;
    return cola -> prim -> dato;
}

void* cola_desencolar(cola_t *cola) {
    if (cola_esta_vacia(cola)) return NULL;
    nodo_t* nodo_a_destruir = cola -> prim;
    void* dato_a_devolver = cola -> prim -> dato;
    if (cola -> prim == cola -> ult) {
        cola -> ult = NULL;
    };
    cola -> prim = cola -> prim -> prox;
    nodo_destruir(nodo_a_destruir);
    return dato_a_devolver;
}


