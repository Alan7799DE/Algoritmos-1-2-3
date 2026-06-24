#define _POSIX_C_SOURCE 200809L
#include "strutil.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *substr(const char *str, size_t n) {
    char* resultado = calloc(n + 1, sizeof(char));
    if (!resultado) return NULL;
    for (int i = 0; i < n && str[i] != '\0';i++) {
        resultado[i] = str[i];
    };
    return resultado;
}

char **split(const char *str, char sep) {
    if (!str) return NULL;
    const char* separador = &sep;
    size_t largo = 0;
    size_t secciones = 2;
    for ( int i = 0; str[i] != '\0'; i++) {
        if (str[i] == *separador) secciones++;
        largo++;
    };
    char** resultado = malloc(sizeof(char*) * (secciones));
    if (!resultado) return NULL;
    resultado[secciones - 1] = NULL;
    size_t anterior = 0;
    size_t resultado_pos = 0;
    for (int actual = 0; str[actual] != '\0'; actual++) {
        if (str[actual] == *separador) {
            resultado[resultado_pos] = substr(&str[anterior], actual - anterior);
            anterior = actual + 1;
            resultado_pos++;
        };
    };
    resultado[resultado_pos] = substr(&str[anterior], largo - anterior);
    return resultado;
}

void free_strv(char *strv[]) {
    int contador = 0;
    while (strv[contador] != NULL) {
        free(strv[contador]);
        contador++;
    };
    free(strv);
}

char *join(char **strv, char sep) {
    const char* separador = &sep;
    size_t caracteres = 1;
    for (int i = 0; strv[i] != NULL; i++) {
        caracteres = caracteres + strlen(strv[i]) + 1;
    };
    char* resultado = calloc(caracteres ,sizeof(char));
    if (!resultado) return NULL;
    size_t pos_actual = 0;
    for (int i = 0; strv[i] != NULL; i++) {
        for (int j = 0; strv[i][j] != '\0'; j++) {
            resultado[pos_actual] = strv[i][j];
            pos_actual++;
        };
        if ( sep != '\0') {
        resultado[pos_actual] = *separador;
        pos_actual++;
        }
    };
    if (pos_actual != 0 && sep != '\0') resultado[pos_actual - 1] = '\0';
    return resultado;
}