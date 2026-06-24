#include "lista.h"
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


struct lista {
    nodo_t* prim;
    nodo_t* ult;
    size_t largo;
};


struct lista_iter {
    lista_t* lista;
    nodo_t* anterior;
    nodo_t* actual;
};


lista_t *lista_crear(void) {
    lista_t* lista_nueva = malloc(sizeof(lista_t));
    if (!lista_nueva) return NULL;
    lista_nueva -> prim = NULL;
    lista_nueva -> ult = NULL;
    lista_nueva -> largo = 0;
    return lista_nueva;
}

bool lista_esta_vacia(const lista_t *lista) {
    return lista -> largo == 0;
}

bool lista_insertar_primero(lista_t *lista, void *dato) {
    nodo_t* nodo_nuevo = nodo_crear(dato);
    if (!nodo_nuevo) return false;
    if (lista_esta_vacia(lista)) {
        lista -> ult = nodo_nuevo;
    }else { nodo_nuevo -> prox = lista -> prim;};
    lista -> prim = nodo_nuevo;
    lista -> largo ++;
    return true;
}

bool lista_insertar_ultimo(lista_t *lista, void *dato) {
    nodo_t* nodo_nuevo = nodo_crear(dato);
    if (!nodo_nuevo) return false;
    if (lista_esta_vacia(lista)){
        lista -> prim = nodo_nuevo;
    }else {lista -> ult -> prox = nodo_nuevo;};
    lista -> ult = nodo_nuevo;
    lista -> largo++;
    return true;
}

void *lista_borrar_primero(lista_t *lista) {
    if(lista_esta_vacia(lista)) return NULL;
    if(lista -> largo == 1) lista -> ult = NULL;
    nodo_t* nodo_a_destruir = lista -> prim;
    void* dato = nodo_a_destruir -> dato;
    lista -> prim = lista -> prim -> prox;
    nodo_destruir(nodo_a_destruir);
    lista -> largo--;
    return dato;
}

void *lista_ver_primero(const lista_t *lista) {
    if(lista_esta_vacia(lista)) return NULL;
    return lista -> prim -> dato;
}

void *lista_ver_ultimo(const lista_t* lista) {
    if(lista_esta_vacia(lista)) return NULL;
    return lista -> ult -> dato;
}

size_t lista_largo(const lista_t *lista) {
    return lista -> largo;
}

void lista_destruir(lista_t *lista, void (*destruir_dato)(void *)) {
    while (!lista_esta_vacia(lista)) {
        if (destruir_dato != NULL) {
            destruir_dato(lista -> prim -> dato);
        };
        lista_borrar_primero(lista);
    };
    free(lista);
}

void lista_iterar(lista_t *lista, bool (*visitar)(void *dato, void *extra), void *extra) {
    nodo_t* actual = lista -> prim;
    while (actual != NULL && visitar(actual-> dato,extra)) {
        actual = actual -> prox;
    };
}

lista_iter_t *lista_iter_crear(lista_t *lista) {
    if (!lista) return NULL;
    lista_iter_t* iterador_nuevo = malloc(sizeof(lista_iter_t));
    if (!iterador_nuevo) return NULL;
    iterador_nuevo -> lista = lista;
    iterador_nuevo -> anterior = NULL;
    iterador_nuevo -> actual = lista -> prim;
    return iterador_nuevo;
}

bool lista_iter_avanzar(lista_iter_t *iter) {
    if (iter -> actual == NULL) return false;
    iter -> anterior = iter -> actual;
    iter -> actual = iter -> actual -> prox;
    return true;
}

void *lista_iter_ver_actual(const lista_iter_t *iter) {
    if (iter -> actual == NULL) return NULL;
    return iter -> actual -> dato;
}

bool lista_iter_al_final(const lista_iter_t *iter) {
    return iter -> actual == NULL;
}

void lista_iter_destruir(lista_iter_t *iter) {
    free(iter);
}

bool lista_iter_insertar(lista_iter_t *iter, void *dato) {
    if (iter -> anterior == NULL) {
        if(!lista_insertar_primero(iter -> lista,dato)) return false;
        iter -> actual = iter -> lista -> prim;
        return true;
    } if (lista_iter_al_final(iter)) {
        if (!lista_insertar_ultimo(iter -> lista,dato)) return false;
        iter -> actual = iter -> lista -> ult;
        return true;
    } else {
        nodo_t* nodo_nuevo = nodo_crear(dato);
        if (!nodo_nuevo) return false;
        iter -> anterior -> prox = nodo_nuevo;
        nodo_nuevo -> prox = iter -> actual;
        iter -> actual = nodo_nuevo;
        iter -> lista -> largo++;
        return true;
    };
}

void *lista_iter_borrar(lista_iter_t *iter) {
    if (iter -> actual == NULL) return NULL;
    void* dato = iter -> actual -> dato;
    if (iter -> anterior == NULL) {
        dato = lista_borrar_primero(iter -> lista);
        iter -> actual = iter -> lista -> prim;
    } else if (iter -> actual == iter -> lista -> ult) {
        iter -> anterior -> prox = NULL;
        nodo_destruir(iter -> actual);
        iter -> actual = NULL;
        iter -> lista -> ult = iter -> anterior;
        iter -> lista -> largo--;
    } else {
    iter -> anterior -> prox = iter -> actual -> prox;
    nodo_destruir(iter -> actual);
    iter -> actual = iter -> anterior -> prox;
    iter -> lista -> largo--;
    };
    return dato;
}
    
