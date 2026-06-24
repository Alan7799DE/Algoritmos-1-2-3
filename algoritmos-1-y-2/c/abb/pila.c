#include "pila.h"
#include <stdlib.h>
#define CAPACIDAD_MINIMA 2
/* Definición del struct pila proporcionado por la cátedra.
 */
struct pila {
    void** datos;
    size_t cantidad;  // Cantidad de elementos almacenados.
    size_t capacidad;  // Capacidad del arreglo 'datos'.
};

/* *****************************************************************
 *                    PRIMITIVAS DE LA PILA
 * *****************************************************************/

// ...

// Crea una pila.
// Post: devuelve una nueva pila vacía.
pila_t* pila_crear(void) {
    pila_t* pila_nueva = malloc(sizeof(pila_t));
    if (pila_nueva == NULL) return NULL;

    pila_nueva -> cantidad = 0;
    pila_nueva -> capacidad = CAPACIDAD_MINIMA;

    pila_nueva -> datos = malloc(sizeof(void*)*CAPACIDAD_MINIMA);
    if (pila_nueva -> datos == NULL) free(pila_nueva);

    return pila_nueva;
}

bool redimensionar(pila_t *pila, size_t factor) {
    void** datos_nuevos = realloc(pila -> datos, sizeof(void*)*factor);
    if (datos_nuevos == NULL) return false;
    pila -> datos = datos_nuevos;
    pila -> capacidad = factor;
    return true;
}

void pila_destruir(pila_t *pila) {
    free(pila -> datos);
    free(pila);
}

bool pila_esta_vacia(const pila_t *pila) {
    return pila -> cantidad == 0;
}

bool pila_apilar(pila_t *pila, void* valor) {
    if (pila -> cantidad == pila -> capacidad) {
        if (redimensionar(pila, (pila -> capacidad) * CAPACIDAD_MINIMA) == false) {
            return false;
        };
    };
    pila -> cantidad ++;
    pila -> datos[pila -> cantidad-1] = valor;
    return true;
}

void* pila_ver_tope(const pila_t *pila) {
    if (pila_esta_vacia(pila)) return NULL;
    return pila -> datos[(pila -> cantidad) - 1];
}

void* pila_desapilar(pila_t *pila) {
    if (pila_esta_vacia(pila)) return NULL;
    if ((pila -> cantidad == (pila -> capacidad)/(CAPACIDAD_MINIMA*2)) && (pila -> capacidad > CAPACIDAD_MINIMA)) {
        redimensionar(pila,(pila-> capacidad)/CAPACIDAD_MINIMA);
    };
    pila -> cantidad --;
    void* dato_a_devolver = pila -> datos[pila -> cantidad];
    return dato_a_devolver;
}