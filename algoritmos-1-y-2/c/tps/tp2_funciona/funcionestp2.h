#ifndef FUNCIONES_TP2
#define FUNCIONES_TP2
#define _POSIX_C_SOURCE 200809L
#include "cola.h"
#include "abb.h"
#include "hash.h"
#include "lista.h"
#include "strutil.h"
#include "mensajes.h"
#include "heap.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct doctor doctor_t;
typedef struct paciente paciente_t;

int orden_alfabetico_doctores(const char* doctor1, const char* doctor2);

int orden_antiguedad_pacientes(const void* paciente1, const void* paciente2);

void insertar_abb_doctores_y_turno(lista_t* lista, abb_t* arbol,hash_t* turnos, int (cmp)(const void*,const void*));

bool es_numerico(char* cadena);

bool insertar_hash_pacientes(lista_t* lista, hash_t* pacientes);

doctor_t* doctor_crear(char* nombre, char* especialidad);

char* doctor_ver_especialidad(doctor_t* doctor);

size_t doctor_ver_atendidos(doctor_t* doctor);

void doctor_sumar_atendido(doctor_t* doctor);

void doctor_destruir(void* doctor);

paciente_t* paciente_crear(char* nombre, char* inscripcion);

int paciente_ver_anio(paciente_t* paciente);

void paciente_destruir(void* paciente);

void dar_turno(hash_t* pacientes, hash_t* turnos, char** parametros,cola_t* urgentes);

void atender(abb_t* doctores, cola_t* urgentes, hash_t* pacientes, hash_t* turnos, char** parametros);

void imprimir_informe(abb_t* doctores, char** parametros);

void vaciar_hash_turnos(hash_t* turnos);

#endif