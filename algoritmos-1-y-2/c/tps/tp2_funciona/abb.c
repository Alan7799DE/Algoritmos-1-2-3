#define _POSIX_C_SOURCE 200809L
#include "abb.h"
#include "lista.h"
#include "pila.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nodo_abb {
    struct nodo_abb* der;
    struct nodo_abb* izq;
    char* clave;
    void* valor;
}nodo_abb_t;

struct abb {
    nodo_abb_t* raiz;
    size_t abb_cantidad;
    abb_destruir_dato_t destruir;
    abb_comparar_clave_t comparar;
};

struct abb_iter {
    pila_t* pila;
};


nodo_abb_t* nodo_abb_crear(const char* clave, void* valor) {
    nodo_abb_t* nuevo = malloc(sizeof(nodo_abb_t));
    nuevo -> der = NULL;
    nuevo -> izq = NULL;
    nuevo -> clave = strdup(clave);
    nuevo -> valor = valor;
    return nuevo;
}

void destruir_nodo_abb(nodo_abb_t* nodo) {
    free(nodo -> clave);
    free(nodo);
}

nodo_abb_t* buscar_nodos_abb(const abb_t* arbol, lista_t* lista, nodo_abb_t* actual, const char* clave) {
    if (actual == NULL) return NULL;
    int resultado = arbol -> comparar(clave,actual -> clave);
    if (!resultado) return actual;
    lista_insertar_primero(lista,actual);
    if (resultado < 0) {
        return buscar_nodos_abb(arbol,lista,actual -> izq,clave);
    } else {
        return buscar_nodos_abb(arbol,lista,actual -> der, clave);
    }
}

bool sin_hijos(nodo_abb_t* padre) {
    return !padre -> izq && !padre -> der;
}

bool un_hijo(nodo_abb_t* padre) {
    return !padre -> izq || !padre -> der;
}

bool dos_hijos(nodo_abb_t* padre) {
    return padre -> izq && padre -> der;
}

nodo_abb_t* menor_lado_derecho(nodo_abb_t* actual) {
    if (actual -> izq == NULL) return actual;
    return menor_lado_derecho(actual -> izq);
}

abb_t* abb_crear(abb_comparar_clave_t cmp, abb_destruir_dato_t destruir_dato) {
    abb_t* abb_nuevo = malloc(sizeof(abb_t));
    if(!abb_nuevo || !cmp) return NULL;
    abb_nuevo -> raiz = NULL;
    abb_nuevo -> abb_cantidad = 0;
    abb_nuevo -> destruir = destruir_dato;
    abb_nuevo -> comparar = cmp;
    return abb_nuevo;
}

bool abb_guardar(abb_t *arbol, const char *clave, void *dato) {
    if (!arbol) return false;
    lista_t* lista_nodos = lista_crear();
    nodo_abb_t* hijo = buscar_nodos_abb(arbol,lista_nodos,arbol -> raiz,clave);
    nodo_abb_t* padre = lista_borrar_primero(lista_nodos);
    if (hijo != NULL) {
        if (arbol -> destruir != NULL) arbol -> destruir(hijo -> valor);
        hijo -> valor = dato;
        lista_destruir(lista_nodos,NULL);
        return true;
    }
    if (padre == NULL && hijo == NULL) {
        arbol -> raiz = nodo_abb_crear(clave,dato);
    }else {
        int resultado = arbol -> comparar(clave,padre -> clave);
        if (resultado < 0) {
            padre -> izq = nodo_abb_crear(clave,dato);
        }else {
            padre -> der = nodo_abb_crear(clave,dato);
        }
    }
    lista_destruir(lista_nodos,NULL);
    arbol -> abb_cantidad++;
    return true;
}

void *abb_borrar(abb_t *arbol, const char *clave) {
    if (!arbol) return NULL;
    if (!arbol -> raiz) return NULL;
    lista_t* lista_nodos = lista_crear();
    nodo_abb_t* hijo = buscar_nodos_abb(arbol,lista_nodos,arbol -> raiz,clave);
    nodo_abb_t* padre = lista_borrar_primero(lista_nodos);
    if (hijo == NULL) {
        lista_destruir(lista_nodos,NULL);
        return NULL;
    }
    void* dato = NULL;
    if (dos_hijos(hijo)) {
        nodo_abb_t* menor = menor_lado_derecho(hijo -> der);
        char* clave_menor = strdup(menor -> clave);
        void* dato_menor = abb_borrar(arbol,clave_menor);
        dato = hijo -> valor;
        free(hijo -> clave);
        hijo -> clave = clave_menor;
        hijo -> valor = dato_menor;
    }else {
        arbol -> abb_cantidad--;
        if (padre == NULL) {
            if (hijo -> der == NULL) {
                arbol -> raiz = hijo -> izq;
            } else {
                arbol -> raiz = hijo -> der;
            }
        }else if (padre -> izq != NULL && arbol -> comparar(clave,padre -> izq -> clave) == 0) {
            if (hijo -> der == NULL) {
                padre -> izq = hijo -> izq;
            }else {
                padre -> izq = hijo -> der;
            }
        }else {
            if (hijo -> izq == NULL) {
                padre -> der = hijo -> der;
            }else {
                padre -> der = hijo -> izq;
            }
        }
        dato = hijo -> valor;
        destruir_nodo_abb(hijo);
    }
    lista_destruir(lista_nodos,NULL);
    return dato;
}

void *abb_obtener(const abb_t *arbol, const char *clave) {
    if(!arbol) return NULL;
    if(!arbol || !arbol -> raiz) return false;
    lista_t* lista_nodos = lista_crear();
    nodo_abb_t* nodo_buscado = buscar_nodos_abb(arbol,lista_nodos,arbol -> raiz,clave);
    lista_destruir(lista_nodos,NULL);
    if(nodo_buscado != NULL) return nodo_buscado -> valor;
    return NULL;
}

bool abb_pertenece(const abb_t *arbol, const char *clave) {
    if(!arbol || !arbol -> raiz) return false;
    lista_t* lista_nodos = lista_crear();
    nodo_abb_t* nodo_buscado = buscar_nodos_abb(arbol,lista_nodos,arbol -> raiz,clave);
    lista_destruir(lista_nodos,NULL);
    return nodo_buscado != NULL;
}

size_t abb_cantidad(abb_t *arbol) {
    return arbol -> abb_cantidad;
}

void _abb_destruir(abb_t* arbol, nodo_abb_t* padre) {
    if (padre == NULL) return;
    if (padre -> izq != NULL) _abb_destruir(arbol,padre -> izq);
    if (padre -> der != NULL) _abb_destruir(arbol,padre-> der);
    if (arbol -> destruir != NULL) arbol -> destruir(padre -> valor);
    destruir_nodo_abb(padre);
} 

void abb_destruir(abb_t *arbol) {
    if (!arbol) return;
    _abb_destruir(arbol, arbol -> raiz);
    free(arbol);
}

void _abb_in_order(abb_t* arbol, nodo_abb_t* raiz,bool visitar(const char*, void*,void*), void* extra, bool* estado) {
    if (raiz != NULL && raiz -> izq != NULL) _abb_in_order(arbol,raiz -> izq, visitar,extra,estado);
    if (*estado == false) return;
    if (raiz != NULL) *estado = visitar(raiz -> clave,raiz -> valor,extra);
    if (raiz != NULL && raiz -> der != NULL) _abb_in_order(arbol,raiz -> der, visitar,extra,estado);
}

char* _abb_minimo(nodo_abb_t* actual) {
    if (!actual -> izq) return actual -> clave;
    return _abb_minimo(actual -> izq);
}

char* abb_minimo(abb_t* arbol) {
    return _abb_minimo(arbol -> raiz);
}

char* _abb_maximo(nodo_abb_t* actual) {
    if (!actual -> der) return actual -> clave;
    return _abb_maximo(actual -> der);
}

char* abb_maximo(abb_t* arbol) {
    return _abb_maximo(arbol -> raiz);
}

void _abb_in_rango(abb_t* arbol, nodo_abb_t* nodo, void* min, void* max,lista_t* lista) {
    if (nodo != NULL && arbol -> comparar(nodo -> clave ,min) > 0) {
        _abb_in_rango(arbol,nodo -> izq, min, max,lista);
    }
    if (nodo != NULL) {
        if (arbol -> comparar(nodo -> clave ,min) >= 0 && arbol -> comparar(nodo -> clave,max) <= 0) {
        lista_insertar_ultimo(lista,nodo -> valor);
        }
    }
    if (nodo != NULL && arbol -> comparar(nodo -> clave,max) < 0) {
        _abb_in_rango(arbol,nodo -> der, min, max,lista);
    }
}

lista_t* abb_in_rango(abb_t* arbol, char* min, char* max) {
    if (!arbol) return NULL;
    lista_t* resultado = lista_crear();
    if (!arbol -> raiz) return resultado;
    char* minimo = min;
    char* maximo = max;
    if (!min) minimo = abb_minimo(arbol);
    if (!max) maximo = abb_maximo(arbol);
    _abb_in_rango(arbol, arbol -> raiz, minimo, maximo,resultado);
    return resultado;
}

void abb_in_order(abb_t *arbol, bool visitar(const char *, void *, void *), void *extra){
    if (!arbol) return;
    bool estado = true;
    _abb_in_order(arbol,arbol -> raiz, visitar,extra,&estado);

}

void apilar_izquierda(pila_t* pila, nodo_abb_t* actual) {
    if (actual == NULL) return;
    pila_apilar(pila,actual);
    apilar_izquierda(pila,actual -> izq);
}

abb_iter_t *abb_iter_in_crear(const abb_t *arbol) {
    if (!arbol) return NULL;
    abb_iter_t* iter_nuevo = malloc(sizeof(abb_iter_t));
    iter_nuevo -> pila = pila_crear();
    apilar_izquierda(iter_nuevo -> pila, arbol -> raiz);
    return iter_nuevo;
}

bool abb_iter_in_avanzar(abb_iter_t *iter) {
    nodo_abb_t* actual = pila_desapilar(iter -> pila);
    if (!actual) return false;
    apilar_izquierda(iter -> pila,actual -> der);
    return true;
}

const char *abb_iter_in_ver_actual(const abb_iter_t *iter) {
    if (pila_esta_vacia(iter -> pila)) return NULL;
    nodo_abb_t* actual = pila_ver_tope(iter -> pila);
    return actual -> clave;
}

bool abb_iter_in_al_final(const abb_iter_t *iter) {
    return pila_esta_vacia(iter -> pila);
}

void abb_iter_in_destruir(abb_iter_t* iter) {
    pila_destruir(iter -> pila);
    free(iter);
}