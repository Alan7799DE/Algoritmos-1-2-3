#include "funcionestp2.h"
#include <stdio.h>
#include <string.h>
#include "csv.h"
#include "strutil.h"
#include "mensajes.h"


#define COMANDO_PEDIR_TURNO "PEDIR_TURNO"
#define COMANDO_ATENDER "ATENDER_SIGUIENTE"
#define COMANDO_INFORME "INFORME"

void procesar_comando(const char* comando, char** parametros, abb_t* doctores,hash_t* pacientes,hash_t* turnos, cola_t* urgentes) {
	if (strcmp(comando, COMANDO_PEDIR_TURNO) == 0) {
		dar_turno(pacientes,turnos,parametros,urgentes);
	} else if (strcmp(comando, COMANDO_ATENDER) == 0) {
		atender(doctores,urgentes,pacientes,turnos,parametros);
	} else if (strcmp(comando, COMANDO_INFORME) == 0) {
		imprimir_informe(doctores,parametros);
	} else {
		printf(ENOENT_CMD,comando);
	}
}

void eliminar_fin_linea(char* linea) {
	size_t len = strlen(linea);
	if (linea[len - 1] == '\n') {
		linea[len - 1] = '\0';
	}
}

void procesar_entrada(abb_t* doctores,hash_t* pacientes, hash_t* turnos, cola_t* urgentes) {
	char* linea = NULL;
	size_t c = 0;
	while (getline(&linea, &c, stdin) > 0) {
		eliminar_fin_linea(linea);
		char** campos = split(linea, ':');
		if (campos[1] == NULL) {
			printf(ENOENT_FORMATO, linea);
			free_strv(campos);
			continue;	
		}
		char** parametros = split(campos[1], ',');
		procesar_comando(campos[0], parametros,doctores,pacientes,turnos,urgentes);
		free_strv(parametros);
		free_strv(campos);
	}
	free(linea);
}


int main(int argc, char** argv) {

	/* ver error de que no me pasen 2 csv*/

	lista_t* lista_doctores = csv_crear_estructura(argv[1]);
	lista_t* lista_pacientes = csv_crear_estructura(argv[2]);
	if (!lista_doctores || !lista_pacientes) return 1;

	abb_t* abb_doctores = abb_crear(orden_alfabetico_doctores,doctor_destruir);
	hash_t* hash_pacientes = hash_crear(paciente_destruir);
	hash_t* hash_turnos = hash_crear(NULL);
	cola_t* cola_urgentes = cola_crear();
	insertar_abb_doctores_y_turno(lista_doctores,abb_doctores,hash_turnos,orden_antiguedad_pacientes);
	if (!insertar_hash_pacientes(lista_pacientes, hash_pacientes)) {
		return 1;
	}

	lista_destruir(lista_doctores,NULL);
	lista_destruir(lista_pacientes,NULL);

	procesar_entrada(abb_doctores,hash_pacientes,hash_turnos,cola_urgentes);
	
	abb_destruir(abb_doctores);
	hash_destruir(hash_pacientes);
	cola_destruir(cola_urgentes,NULL);
	vaciar_hash_turnos(hash_turnos);
	return 0;
}
