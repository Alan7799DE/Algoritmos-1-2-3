/*#define _POSIX_C_SOURCE 200809L
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "pila.h"
#include "strutil.h"
#include <ctype.h>
#include "cola.h"

//gcc -g -std=c99 -Wall -Wconversion -Wno-sign-conversion -Werror -o pruebas *.c -lm
//valgrind --leak-check=full --track-origins=yes --show-reachable=yes ./pruebas < oper.txt

bool asocia_derecha(char* oper){
    return *oper == '^';
}

size_t valor(char* token) {
    if (*token == '+' || *token == '-') return  1;
    if (*token == '*' || *token == '/') return 2;
    return 3;
}

bool es_operador(char* token ) {
    return (*token == '+'|| *token == '-' ||*token == '*' ||
            *token == '/'|| *token == '^');
}

bool mayor_prioridad(char* token, char* tope) {
    size_t valor_token = valor(token);
    size_t valor_tope = valor(tope);
    return valor_token > valor_tope;
}

bool leer_linea(char* linea, cola_t* cola_entrada) {
    size_t pos = 0;
    size_t anterior = 0;
    while (linea[pos] != '\0') {
        if (linea[pos] == ' ') {
            anterior++;
        }else if (!isdigit(linea[pos])) {
            cola_encolar(cola_entrada,substr(&linea[pos],1));
            anterior++;
        }else if (isdigit(linea[pos]) && !isdigit(linea[pos+1])) {
            cola_encolar(cola_entrada,substr(&linea[anterior],1 + pos - anterior));
            anterior = pos + 1;
        };
        pos++;
    };
    return true;
}

bool ordenar(cola_t* cola_entrada, cola_t* cola_salida, pila_t* pila_oper) {
    while (!cola_esta_vacia(cola_entrada)) {
        char* token = cola_desencolar(cola_entrada);
        char* tope = pila_ver_tope(pila_oper);
        if (isdigit(*token)) { 
            cola_encolar(cola_salida,token);
        }else if(*token == '(') {
            pila_apilar(pila_oper,token);
        }else if(*token == ')') {
            //char* tope = pila_ver_tope(pila_oper);
            while(*tope != '(') {
                cola_encolar(cola_salida,pila_desapilar(pila_oper));
                tope = pila_ver_tope(pila_oper);
            };
            char* parentesis = pila_desapilar(pila_oper);
            free(parentesis);
        }else if ((es_operador(token) && pila_esta_vacia(pila_oper)) || *tope == '(' ) {
            pila_apilar(pila_oper,token);
        }else if (es_operador(token) && !pila_esta_vacia(pila_oper) && *tope != '(') {
            if (!asocia_derecha(token) && !mayor_prioridad(token,tope)) {
                cola_encolar(cola_salida,pila_desapilar(pila_oper));
                pila_apilar(pila_oper,token);
            };
        }else if (es_operador(token)) {
            pila_apilar(pila_oper,token);
        }
    };
    while(!pila_esta_vacia(pila_oper)) {
        cola_encolar(cola_salida,pila_desapilar(pila_oper));
    };
    return true;
}

bool ordenar(cola_t* cola_entrada, cola_t* cola_salida, pila_t* pila_oper) {
    while (!cola_esta_vacia(cola_entrada)) {
        char* tope = pila_ver_tope(pila_oper);
        char* token = cola_desencolar(cola_entrada);
        //printf("%s",token);
        if (isdigit(*token)) { //if ( *token >= '0' && *token <= '9' ) { 
            cola_encolar(cola_salida,token);
        }else if(*token == '(') {
            pila_apilar(pila_oper,token);
        }else if(*token == ')') {
            while( *tope != '(') {
                cola_encolar(cola_salida,pila_desapilar(pila_oper));
                tope = pila_desapilar(pila_oper);
            };
        }else if (!pila_esta_vacia(pila_oper) && *tope != '(') {
            if ((!prioridad(token,pila_oper) && asocia_derecha(tope)) || (prioridad(token,pila_oper) && !asocia_derecha(tope))){
                cola_encolar(cola_salida,pila_desapilar(pila_oper));
                pila_apilar(pila_oper,token);
            };
        };
    };
    return true;
}

int main() {
    cola_t* cola_entrada = cola_crear();
    cola_t* cola_salida = cola_crear();
    pila_t* pila_oper = pila_crear();
    char* linea = NULL; size_t capacidad = 0;
    ssize_t largo_linea = getline(&linea, &capacidad, stdin);
    leer_linea(linea,cola_entrada);
    ordenar(cola_entrada,cola_salida,pila_oper);
    while(!cola_esta_vacia(cola_salida)) {
        char* token = cola_desencolar(cola_salida);
        printf("%s",token);
        free(token);
    }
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
    char* fin_linea = "\n";
    printf("%s",fin_linea);
    printf("%ld\n",largo_linea);
    cola_destruir(cola_entrada,NULL);
    cola_destruir(cola_salida,NULL);
    pila_destruir(pila_oper);
    free(linea);
    return 0;
}*/