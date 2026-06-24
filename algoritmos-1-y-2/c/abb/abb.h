#ifndef ABB_H
#define ABB_H

#include <stddef.h>
#include <stdbool.h>
#include "lista.h"

struct abb;
struct abb_iter;
typedef struct abb abb_t;
typedef struct abb_iter abb_iter_t;
typedef int (*abb_comparar_clave_t) (const char *, const char *);
typedef void (*abb_destruir_dato_t) (void *);

//crea un arbor binario de busqueda.
//post: devuelve u arbol vacio.
abb_t* abb_crear(abb_comparar_clave_t cmp, abb_destruir_dato_t destruir_dato);

// Agrega un nuevo elemento al arbol. Devuelve falso en caso de error.
// Pre: el arbol fue creado.
// Post: se agregó un nuevo elemento al arbol, se aumenta en uno cantidad.
bool abb_guardar(abb_t *arbol, const char *clave, void *dato);

// Busca el elemento con la clave indicada, si esta se lo elimina, si no
// se encuentra en el arbol devuelve NULL.
// Pre: el arbol fue creado.
// Post: el arbol contiene un elemento menos, se devuelve el valor asociado a la clave.
void *abb_borrar(abb_t *arbol, const char *clave);

// Obtiene el valor de la clave indicada.
// Pre: el arbol fue creado.
// Post: se devolvió el valor de la clave indicada si esta se encuentra en el arbol,
// NULL en caso contrario.
void *abb_obtener(const abb_t *arbol, const char *clave);

// verifica que una clave pertenezca al arbol.
// Pre: el arbol fue creado.
// Post: se devolvió un booleano, true si pertenece, false en caso contrario.
bool abb_pertenece(const abb_t *arbol, const char *clave);

// devuelve la cantidad de elementos que elementos que contiene el arbol.
// Pre: el arbol fue creado.
// Post: se devolvio un size_t.
size_t abb_cantidad(abb_t *arbol);

// Destruye un arbol binario de busqueda.
// Pre: existe el arbol.
// Post: se elimino el arbol.
void abb_destruir(abb_t *arbol);

// Recorre los elementos del arbol aplicando la funcion visitar a los elementos deseados.
// Pre : existe el arbol y no esta vacio.
// Post : se aplico la funcion visitar a los elementos.
void abb_in_order(abb_t *arbol, bool visitar(const char *, void *, void *), void *extra);

// Crea un iterador de arbol binario de busqueda.
// Pre: el arbol fue creado.
// Post: se creo el iterador.
abb_iter_t *abb_iter_in_crear(const abb_t *arbol);

// Avanza al siguiente elemento del arbol.
// Pre: el iterador fue creado.
// Post: si ya esta al final, devuelve false, en caso contrario avanza un posicion y devuelve true.
bool abb_iter_in_avanzar(abb_iter_t *iter);

// Devuelve la clave del elemento donde esta situado el iterador.
// Pre: el iterador fue creado.
// Post: si esta en una posicion valida devuelve la clave del elemento, en caso contrario devuelve NULL.
const char *abb_iter_in_ver_actual(const abb_iter_t *iter);

// Verifica si el iterador esta al final del arbol.
// Pre: el iterador fue creado.
// Post: Devuelve un booleano, true si esta al final, false en caso contrario.
bool abb_iter_in_al_final(const abb_iter_t *iter);

// Destruye un iterador de arbol binario de busqueda.
// Pre: el iterador fue creado.
// Post: se destruyo el arbol.
void abb_iter_in_destruir(abb_iter_t* iter);

// Devuelve una lista enlazada con los elementos pertenecientes al rango indicado
// Si min es NULL recorre desde el menor elemento, si max es NULL recorre hasta el mayor elemento
lista_t* abb_in_rango(abb_t* arbol, char* min, char* max);

#endif