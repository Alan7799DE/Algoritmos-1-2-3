#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include "hash.h"
#include "lista.h"
#include <stdlib.h>
#include <string.h>
#define TAM 107
#define MIN_CARGA 1
#define MAX_CARGA 4
#define FACTOR 4

struct hash{
    lista_t** tabla;
    size_t tam;
    size_t cant;
    hash_destruir_dato_t destruir_dato;
};

typedef struct campo_hash{
    const char* clave;
    void* dato;
}campo_hash_t;

campo_hash_t *campo_hash_crear(const char* clave, void* dato){
    campo_hash_t *campo_hash = malloc(sizeof(campo_hash_t));
    if(!campo_hash) return NULL;
    campo_hash->clave = strdup(clave);
    campo_hash->dato = dato;
    return campo_hash;
}

void destruir_campo_hash(void* campo) {
    campo_hash_t* campo_hash = (campo_hash_t*)campo;
    free((void*)campo_hash -> clave);
    free(campo_hash);
}

size_t hashing(const char *key,size_t x)
{   size_t tam = strlen(key);
    int hash, i;
    for(hash = i = 0; i < tam; ++i)
    {
        hash += key[i];
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }
    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);
    return hash % x;
}

hash_t *hash_crear(hash_destruir_dato_t destruir_dato){
    hash_t *hash = malloc(sizeof(hash_t));
    if (!hash) return NULL;
    hash->tabla = malloc(TAM * sizeof(lista_t*));
    if(!hash->tabla){
        free(hash);
        return NULL;
    }
    hash->cant = 0;
    hash->tam = TAM;
    hash->destruir_dato = destruir_dato;
    for(size_t i = 0; i < hash->tam; i++){
        hash->tabla[i] = lista_crear();
    }
    return hash;
}

campo_hash_t* buscar_clave(lista_iter_t* iter, const char* clave){
    while(!lista_iter_al_final(iter)){
        campo_hash_t* actual = lista_iter_ver_actual(iter);
        if(!strcmp(actual->clave, clave)) return actual;
        lista_iter_avanzar(iter);
    }
    return NULL;
}

void vaciar_tabla (lista_t** tabla, size_t tam) {
    for(size_t i = 0; i < tam; i++){
        lista_destruir(tabla[i],destruir_campo_hash);
    }
    free(tabla);
}

void restaurar_hash(hash_t* hash,lista_t** tabla_nueva,size_t nuevo_tam) {
    for (int i = 0; i < nuevo_tam; i++) {
        while (!lista_esta_vacia(tabla_nueva[i])) {
            campo_hash_t* nuevo = lista_borrar_primero(tabla_nueva[i]);
            size_t pos = hashing(nuevo -> clave, hash -> tam);
            lista_insertar_primero(hash -> tabla[pos], nuevo);
        }
    }
    vaciar_tabla(tabla_nueva,nuevo_tam);
}

void redimensionar(hash_t* hash) {
    size_t nuevo_tam = 0;
    if (hash->cant > hash->tam * MAX_CARGA) nuevo_tam = hash -> tam * FACTOR;
    if (hash->cant < hash->tam * MIN_CARGA  && hash -> tam > TAM) nuevo_tam = hash -> tam / FACTOR;
    if (nuevo_tam == 0) return;
    lista_t** tabla_nueva = malloc(sizeof(lista_t*) * nuevo_tam);
    if(!tabla_nueva) return;
    for(size_t i = 0; i < nuevo_tam; i++){
        tabla_nueva[i] = lista_crear();
    }
    for (int i = 0; i < hash -> tam; i++) {
        while (!lista_esta_vacia(hash -> tabla[i])) {
            campo_hash_t* nuevo = lista_borrar_primero(hash -> tabla[i]);
            size_t pos = hashing(nuevo -> clave, nuevo_tam);
            if (!lista_insertar_primero(tabla_nueva[pos], nuevo)) {
                restaurar_hash(hash,tabla_nueva,nuevo_tam);
                return;
            }
        }
    }
    vaciar_tabla(hash -> tabla,hash -> tam);
    hash -> tam = nuevo_tam;
    hash -> tabla = tabla_nueva;
    return;
}

bool hash_guardar(hash_t *hash, const char *clave, void *dato) {
    redimensionar(hash);
    if (!hash) return false;
    size_t pos = hashing(clave,hash -> tam);
    lista_iter_t* iter = lista_iter_crear(hash -> tabla[pos]);
    if(!iter) return NULL;
    if (!buscar_clave(iter,clave)) {
        campo_hash_t* nuevo = campo_hash_crear(clave,dato);
        if(!nuevo) return false;
        lista_iter_destruir(iter);
        if (lista_insertar_primero(hash -> tabla[pos], nuevo)) {
            hash -> cant++;
            return true;
        }
        return false;
    }
    else{
		campo_hash_t *actual = lista_iter_ver_actual(iter);
		if(hash->destruir_dato!=NULL){
			hash->destruir_dato(actual->dato);
		} 
		actual->dato = dato;
	}
    lista_iter_destruir(iter);
    return true;
}

void *hash_borrar(hash_t *hash, const char *clave){
    redimensionar(hash);
	size_t pos = hashing(clave, hash->tam);
	lista_iter_t* iter = lista_iter_crear(hash->tabla[pos]);
	if(!buscar_clave(iter, clave)){
        lista_iter_destruir(iter);
        return NULL;
    }
    campo_hash_t* actual = (campo_hash_t *)lista_iter_borrar(iter);
    void* dato = actual -> dato;
    destruir_campo_hash(actual);
    hash->cant--;
	lista_iter_destruir(iter);
	return dato;
}

void *hash_obtener(const hash_t *hash, const char *clave) {
    if (!hash) return false;
    size_t pos = hashing(clave,hash -> tam);
    lista_iter_t* iter = lista_iter_crear(hash -> tabla[pos]);
    if(!iter) return false;
    if (buscar_clave(iter,clave)) {
        campo_hash_t* actual = lista_iter_ver_actual(iter);
        lista_iter_destruir(iter);
        return actual->dato;
    }
    lista_iter_destruir(iter);
    return NULL;
}

bool hash_pertenece(const hash_t *hash, const char *clave){
	size_t pos = hashing(clave, hash->tam);
	lista_iter_t *iter = lista_iter_crear(hash->tabla[pos]);
    bool pertenece = buscar_clave(iter, clave);
	lista_iter_destruir(iter);
	return pertenece;
}

size_t hash_cantidad(const hash_t *hash) {
    return hash -> cant;
}

void vaciar_lista(lista_t *lista, hash_destruir_dato_t destruir_dato){
	while(!lista_esta_vacia(lista)){
		campo_hash_t *actual = lista_borrar_primero(lista);
		free((void *)actual->clave);
		if(destruir_dato){
            destruir_dato(actual->dato);
        }
		free(actual);
	}
	lista_destruir(lista,NULL);
}

void hash_destruir(hash_t *hash){
    for(size_t i = 0; i < hash->tam; i++){
        vaciar_lista(hash->tabla[i], hash->destruir_dato);
    }
    free(hash->tabla);
    free(hash);
}

// * ******************************************************************
// *                    PRIMITIVAS DEL ITERADOR HASH
// * *****************************************************************
struct hash_iter{
    size_t pos;
    lista_iter_t* lista_iter;
    const hash_t* hash;
};

hash_iter_t *hash_iter_crear(const hash_t *hash) {
    hash_iter_t* nuevo_iter  = malloc(sizeof(hash_iter_t));
    if(!nuevo_iter) return NULL;
    size_t pos = 0;
    while (lista_esta_vacia(hash -> tabla[pos]) && pos + 1 < hash -> tam) {
        pos++;
    }
    lista_iter_t* iter = lista_iter_crear(hash -> tabla[pos]);
    nuevo_iter -> lista_iter = iter;
    nuevo_iter -> hash = hash;
    nuevo_iter -> pos = pos;
    return nuevo_iter;
}

bool hash_iter_avanzar(hash_iter_t *iter){
    if(hash_iter_al_final(iter)) return false;
    if(!lista_iter_al_final(iter->lista_iter)) lista_iter_avanzar(iter->lista_iter);
    if(lista_iter_al_final(iter->lista_iter) && iter->pos < iter->hash->tam - 1){
        lista_iter_destruir(iter->lista_iter);
        iter->pos++;
        while(lista_esta_vacia(iter->hash->tabla[iter->pos]) && iter->pos < iter->hash->tam - 1)
        iter->pos++;
        iter->lista_iter = lista_iter_crear(iter->hash->tabla[iter->pos]);
    }   
    return true;
}

const char *hash_iter_ver_actual(const hash_iter_t *iter) {
    if (lista_iter_al_final(iter -> lista_iter)) return NULL;
    campo_hash_t* actual = lista_iter_ver_actual(iter -> lista_iter);
    const char* clave = actual -> clave;
    return clave;
}

bool hash_iter_al_final(const hash_iter_t *iter){
    return (iter->pos == iter->hash->tam - 1) && lista_iter_al_final(iter->lista_iter);
}
    
void hash_iter_destruir(hash_iter_t* iter) {
    lista_iter_destruir(iter -> lista_iter);
    free(iter);
}