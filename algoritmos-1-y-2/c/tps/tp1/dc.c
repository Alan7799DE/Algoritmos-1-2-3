#define _POSIX_C_SOURCE 200809L
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "pila.h"
#include "strutil.h"
#include <ctype.h>

//gcc -g -std=c99 -Wall -Wconversion -Wno-sign-conversion -Werror -o pruebas *.c -lm
//valgrind --leak-check=full --track-origins=yes --show-reachable=yes ./pruebas < oper.txt

typedef struct numero {
    long dato;
}numero_t;

numero_t* numero_crear(long numero) {
    numero_t* numero_nuevo = malloc(sizeof(numero_t));
    if (numero_nuevo == NULL) return NULL;
    numero_nuevo -> dato = numero;
    return numero_nuevo;
}

void numero_destruir(numero_t* numero) {
    free(numero);
}

bool es_numero(char* cadena) {
    if (!strcmp(cadena,"")) return false;
    char* caracter = &cadena[1];
    if (cadena[0] == '-' && (!isdigit(cadena[1]) || !strcmp(caracter,""))) return false;
    if (cadena[0] != '-' && !isdigit(cadena[0])) return false;
    for (int i = 1; cadena[i] != '\0'; i++) {
        if (!isdigit(cadena[i]) ) return false;
    }
    return true;
}

char* eliminar_salto_linea(char* oper) {
    size_t largo = strlen(oper);
    char* ultimo_carac = &(oper[largo-1]);
    if (!strcmp(ultimo_carac,"\n")) return substr(oper,largo -1);
    return substr(oper,largo);
}

bool caracter_invalido (char* carac) {
    return !(!strcmp(carac,"")||!strcmp(carac, "\n"));
}

bool es_operador(char* oper) {
    if (!strcmp(oper,"sqrt")||!strcmp(oper,"sqrt\n")) {
        return 1;
    }    
    if (!strcmp(oper,"+")||!strcmp(oper,"-")||!strcmp(oper,"/")||!strcmp(oper,"*")||
        !strcmp(oper,"+\n")||!strcmp(oper,"-\n")||!strcmp(oper,"/\n")||!strcmp(oper,"*\n")||
        !strcmp(oper,"^")||!strcmp(oper,"^\n")||!strcmp(oper,"log")||!strcmp(oper,"log\n")) {
        return 2;
    }
    if (!strcmp(oper,"?")||!strcmp(oper,"log")||!strcmp(oper,"?\n")){ 
        return 3;
    }
    return false;
}

long* desapilar_y_verificar(pila_t* pila_num, size_t n) {
    long* resultado = malloc(sizeof(long)*n);
    for (int i = 0; i < n; i++) {
        numero_t* actual = pila_desapilar(pila_num);
        if (!actual) {
            numero_destruir(actual);
            free(resultado);
            return NULL;
        }
    resultado[i] = actual -> dato;
    numero_destruir(actual);
    }
    return resultado;
}

bool verificar_altura(pila_t* pila_num) {
    if(pila_esta_vacia(pila_num)) return false;
    numero_t* resultado = pila_desapilar(pila_num);
    if(!pila_esta_vacia(pila_num)) {
        numero_destruir(resultado);
        return false;
    };
    pila_apilar(pila_num,resultado);
    return true;
}

void vaciar_pila(pila_t* pila_num) {
    while(!pila_esta_vacia(pila_num)) {
        numero_t* num = pila_desapilar(pila_num);
        numero_destruir(num);
    };
}

bool sumar_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num,2);
    if (!numeros) return false;
    long resultado = numeros[1] + numeros[0];
    pila_apilar(pila_num,numero_crear(resultado));
    free(numeros);
    return true;
}

bool restar_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num,2);
    if (!numeros) return false;
    long resultado = numeros[1] - numeros[0];
    pila_apilar(pila_num,numero_crear(resultado));
    free(numeros);
    return true;
}

bool multiplicar_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num,2);
    if (!numeros) return false;
    long resultado = numeros[1] * numeros[0];
    pila_apilar(pila_num,numero_crear(resultado));
    free(numeros);
    return true;
}

bool dividir_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num,2);
    if (!numeros) return false;
    if (numeros[0] == 0) {
        free(numeros);
        return false;
    }
    long resultado = numeros[1] / numeros[0];
    pila_apilar(pila_num,numero_crear(resultado));
    free(numeros);
    return true;
}

bool potencia_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num,2);
    if (!numeros) return false;
    if (numeros[0] < 0) {
        free(numeros);
        return false;
    }
    double dato3 = pow((double)numeros[1], (double)numeros[0]);
    pila_apilar(pila_num,numero_crear((long)dato3));
    free(numeros);
    return true;
}

bool raiz_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num,1);
    if (!numeros) return false;
    if (numeros[0] < 0) {
        free(numeros);
        return false;
    }
    double dato = sqrt((double)numeros[0]);
    pila_apilar(pila_num,numero_crear((long)dato));
    free(numeros);
    return true;
}

bool logaritmo_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num, 2);
    if (!numeros) return false;
    if (numeros[0] < 2) {
        free(numeros);
        return false;
    }
    double dato = log((double)numeros[1]) / log((double)numeros[0]);
    pila_apilar(pila_num,numero_crear((long)dato));
    free(numeros);
    return true;
}

bool ternario_numeros(pila_t* pila_num) {
    long* numeros = desapilar_y_verificar(pila_num, 3);
    if (!numeros) return false;
    if (numeros[2] != 0) {
        pila_apilar(pila_num,numero_crear(numeros[1]));
    }else{
        pila_apilar(pila_num,numero_crear(numeros[0]));
    }
    free(numeros);
    return true;
}

bool operar(pila_t* pila_num,char* oper) {
    bool estado = true;
    if (!strcmp(oper,"+") || !strcmp(oper,"+\n")) {
        estado = sumar_numeros(pila_num);
    }else if (!strcmp(oper,"-")||!strcmp(oper,"-\n")) {
        estado = restar_numeros(pila_num);
    }else if (!strcmp(oper,"*") || !strcmp(oper,"*\n")) {
        estado = multiplicar_numeros(pila_num);
    }else if (!strcmp(oper,"/") || !strcmp(oper,"/\n")) {
        estado = dividir_numeros(pila_num);
    }else if (!strcmp(oper,"^") || !strcmp(oper,"^\n")) {
        estado = potencia_numeros(pila_num);
    }else if (!strcmp(oper,"sqrt") || !strcmp(oper,"sqrt\n")) {
        estado = raiz_numeros(pila_num);
    }else if (!strcmp(oper,"log") || !strcmp(oper,"log\n")) {
        estado = logaritmo_numeros(pila_num);
    }else if (!strcmp(oper,"?") || !strcmp(oper,"?\n")) {
        estado = ternario_numeros(pila_num);
    }
    free(oper);
    return estado;
}


bool leer_linea(char* linea, pila_t* pila_num) {
    bool estado = true;
    char** vec = split(linea, ' ');
    for(int i = 0; !(vec[i] == NULL || !strcmp(vec[i],"\n")); i++) {
        if (es_operador(vec[i])) {
            char* oper = strdup(vec[i]);
            estado = operar(pila_num,oper);
        }else if (es_numero(vec[i])) {
            long dato = atol(vec[i]);
            pila_apilar(pila_num,numero_crear(dato));
        }else if (caracter_invalido(vec[i])) {
            free_strv(vec);
            return false;
        }
        if (!estado) {free_strv(vec);return false;};
    };
    estado = verificar_altura(pila_num);
    free_strv(vec);
    return estado;
}

int main() {
    char* error = "ERROR";
    char* linea = NULL; size_t capacidad = 0;
    pila_t* pila_num = pila_crear();
    while (getline(&linea, &capacidad, stdin) != -1) {
        if(leer_linea(linea,pila_num)) {
            numero_t* resultado = pila_desapilar(pila_num);
            printf("%ld\n",resultado -> dato);
            numero_destruir(resultado);
        }else {
            printf("%s\n",error);
        };
    vaciar_pila(pila_num);
    };
    pila_destruir(pila_num);
    free(linea);
    return 0;
}