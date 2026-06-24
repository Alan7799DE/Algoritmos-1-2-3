#ifndef LISTA_H
#define LISTA_H
#include <stdbool.h>
#include <stdlib.h>

/* *****************************************************************
 *                DEFINICION DE LOS TIPOS DE DATOS
 * *****************************************************************/

/* Se trata de una serie de nodos que almacenas detos tipo void* y la ubicacion del siguiente nodo
   La lista en sí está definida en el .c.  */

struct lista;  // Definición completa en lista.c.
struct lista_iter; // Deficion completa en lista.c
typedef struct lista lista_t;
typedef struct lista_iter lista_iter_t;


/* *****************************************************************
 *                    PRIMITIVAS DE LA LISTA
 * *****************************************************************/

// Crea una lista.
// Post: devuelve una lista vacia.
lista_t *lista_crear(void);

// Devuelve verdadero si la lista no tiene elementos, false en caso contrario.
// Pre: la pila fue creada.
bool lista_esta_vacia(const lista_t *lista);

// Agrega un nuevo elemento a la lista en la primera posicion. Devuelve falso en caso de error.
// Pre: la lista fue creada.
// Post: se agregó un nuevo elemento a la lista, se incrementa el largo en 1.
bool lista_insertar_primero(lista_t *lista, void *dato);

// Agrega un nuevo elemento a la lista en la ultima posicion. Devuelve falso en caso de error.
// Pre: la lista fue creada.
// Post: se agregó un nuevo elemento a la lista, se incrementa el largo en 1.
bool lista_insertar_ultimo(lista_t *lista, void *dato);

// Agrega un nuevo elemento a la lista en la ultima posicion. Devuelve falso en caso de error.
// Pre: la lista fue creada.
// Post: se elimino un elemento de la lista, se decrementa el largo en 1.
void *lista_borrar_primero(lista_t *lista);

// Devuelve el primer elemento de la lista.
// Pre: existe la lista.
void *lista_ver_primero(const lista_t *lista);

// Devuelve el ultimo elemento de la lista.
// Pre: la lista fue creada.
void *lista_ver_ultimo(const lista_t* lista);

// Devuelve el largo de la lista.
// Pre: existe la lista.
size_t lista_largo(const lista_t *lista);

// Destruye la lista, si ademas, se le pasa una funcion destruye los datos de la lista.
// Pre: la lista fue creada.
// Post: se elimina la lista o la lista y todos sus datos si se le pasa una funcion de destruccion.
void lista_destruir(lista_t *lista, void (*destruir_dato)(void *));

// Recorre los elementos de la lista aplicando la funcion visitar a los elementos deseados.
// Pre : existe la lista y no esta vacia.
// Post : se modificaron los elementos de la lista
void lista_iterar(lista_t *lista, bool visitar(void *dato, void *extra), void *extra);


/* *****************************************************************
 *                    PRIMITIVAS DEl ITERADOR EXTERNO
 * *****************************************************************/

// Se crea un iterador sobre la lista que se pasa como argumento.
// Pre : existe la lista.
// Post: se situa el iterador en el primer elemento apuntado por la lista si es que lo tiene.
lista_iter_t *lista_iter_crear(lista_t *lista);

// Avanza el iterador al siguiente elemento de la lista, si ya esta al final devuelve false.
// Pre: se creo el iterador.
// post: se avanzo el iterador en una posicion.
bool lista_iter_avanzar(lista_iter_t *iter);

// Devuelve un void* con el elemento de la lista apuntado actualmente.
// Pre: el iterador no esta al final de la lista.
void *lista_iter_ver_actual(const lista_iter_t *iter);

// Devuelve un booleano indicando si el iterador esta al final de la lista.
// Pre: el iterador fue creado.
bool lista_iter_al_final(const lista_iter_t *iter);

// Destruye los datos almacenados por el iterador.
// Pre: el iterador fue creado.
// post: se elimino el iterador.
void lista_iter_destruir(lista_iter_t *iter);

// Inserta un nuevo elemento en la lista en la ṕosicion donde se encuentra el iterador.
// Pre: El iterador existe.
// Post: Se inserto un nuevo elemento en la lista, el largo se incrementa en 1.
bool lista_iter_insertar(lista_iter_t *iter, void *dato);

// Se borra el elemento de la lista donde se situa el iterador y se devuelve.
// Pre: la lista existe y el iterador no esta al final.
// Post: se elimina un elemento de la lista y se decrementa su largo en 1.
void *lista_iter_borrar(lista_iter_t *iter);

#endif




