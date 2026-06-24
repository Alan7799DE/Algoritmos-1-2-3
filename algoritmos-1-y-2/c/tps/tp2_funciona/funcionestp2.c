#include "funcionestp2.h"

#define PACIENTE_URGENTE "URGENTE"
#define PACIENTE_REGULAR "REGULAR"
#define CADENA_VACIA ""


struct doctor {
    const char* nombre;
    const char* especialidad;
    size_t atendidos;
};

struct paciente {
    const char* nombre;
    int inscripcion;
};


doctor_t* doctor_crear(char* nombre,char* especialidad) {
    doctor_t* doctor_nuevo = malloc(sizeof(doctor_t));
    if (!doctor_nuevo) return NULL;
    doctor_nuevo -> nombre = strdup(nombre);
    doctor_nuevo -> especialidad = strdup(especialidad);
    doctor_nuevo -> atendidos = 0;
    return doctor_nuevo; 
}

paciente_t* paciente_crear(char* nombre, char* inscripcion) {
    paciente_t* paciente_nuevo = malloc(sizeof(paciente_t));
    if (!paciente_nuevo) return NULL;
    paciente_nuevo -> nombre = strdup(nombre);
    paciente_nuevo -> inscripcion = atoi(inscripcion);
    return paciente_nuevo;
}

char* paciente_ver_nombre(paciente_t* paciente) {
    return strdup(paciente -> nombre);
}

int paciente_ver_anio(paciente_t* paciente) {
    return paciente -> inscripcion;
}

void paciente_destruir(void* paciente) {
    paciente_t* pac = (paciente_t*)paciente;
    free((void*)pac -> nombre);
    free((void*)pac);
}

char* doctor_ver_nombre(doctor_t* doctor) {
    return strdup(doctor -> nombre);
}

char* doctor_ver_especialidad(doctor_t* doctor) {
    return strdup(doctor -> especialidad);
}

void doctor_destruir(void* doctor) {
    doctor_t* doc = (doctor_t*)doctor;
    free((void*)doc -> nombre);
    free((void*)doc -> especialidad);
    free((void*)doc);
}

size_t doctor_ver_atendidos(doctor_t* doctor) {
    return doctor -> atendidos;
}

void doctor_sumar_atendido(doctor_t* doctor) {
    doctor -> atendidos++;
}


void insertar_abb_doctores_y_turno(lista_t* lista, abb_t* arbol,hash_t* turnos, int (cmp)(const void*,const void*)) {
    if (lista_esta_vacia(lista)) return;
    char** actual = lista_borrar_primero(lista);
    if (!hash_pertenece(turnos,actual[1])) hash_guardar(turnos,actual[1],heap_crear(cmp));
    abb_guardar(arbol,actual[0], doctor_crear(actual[0],actual[1]));
    free_strv(actual);
    insertar_abb_doctores_y_turno(lista,arbol,turnos,cmp);
}

bool es_numerico(char* cadena) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        if (!isdigit(cadena[i])) return false;
    }
    return true;
}

bool insertar_hash_pacientes(lista_t* lista, hash_t* pacientes) {
    if (lista_esta_vacia(lista)) return true;
    char** actual = lista_borrar_primero(lista);
    if (!es_numerico(actual[1])) {
        printf(ENOENT_ANIO,actual[1]);
        return false;
    }
    hash_guardar(pacientes,actual[0], paciente_crear(actual[0], actual[1]));
    free_strv(actual);
    return insertar_hash_pacientes(lista,pacientes);
}

bool errores_dar_turno(hash_t* pacientes, hash_t* turnos, char** parametros) {
	bool paciente_existe = hash_pertenece(pacientes,parametros[0]);
	bool especialidad_existe = hash_pertenece(turnos,parametros[1]);
	bool urgencia_existe = !strcmp(parametros[2],PACIENTE_URGENTE) || !strcmp(parametros[2],PACIENTE_REGULAR);
	if (paciente_existe && especialidad_existe && urgencia_existe) return false;
	if (!paciente_existe) printf(ENOENT_PACIENTE,parametros[0]);
	if (!especialidad_existe) printf(ENOENT_ESPECIALIDAD,parametros[1]);
	if (!urgencia_existe) printf(ENOENT_URGENCIA,parametros[2]);
	return true;
}

void dar_turno(hash_t* pacientes, hash_t* turnos, char** parametros,cola_t* urgentes) {
    if (errores_dar_turno(pacientes,turnos,parametros)) return;
	heap_t* especialidad = hash_obtener(turnos,parametros[1]);
    if (!strcmp(parametros[2],PACIENTE_URGENTE)) {
		char** paciente_y_especialidad = malloc(sizeof(char*) * 3);
		paciente_y_especialidad[0] = strdup(parametros[0]);
		paciente_y_especialidad[1] = strdup(parametros[1]);
        paciente_y_especialidad[2] = NULL;
		cola_encolar(urgentes,paciente_y_especialidad);
		printf(PACIENTE_ENCOLADO,parametros[0]);
    }else {
		heap_encolar(especialidad,hash_obtener(pacientes,parametros[0]));
		printf(PACIENTE_ENCOLADO,parametros[0]);
	}
    printf(CANT_PACIENTES_ENCOLADOS, heap_cantidad(especialidad),parametros[1]);
}
    
bool errores_atender(abb_t* doctores, char* doctor) {
	if(!abb_pertenece(doctores,doctor)) {
		printf(ENOENT_DOCTOR, doctor);
		return true;
	}
	return false;
}

void imprimir_atendido(char* nombre, size_t cantidad, char* especialidad) {
    printf(PACIENTE_ATENDIDO,nombre);
	printf(CANT_PACIENTES_ENCOLADOS,cantidad, especialidad);
}

void atender(abb_t* doctores, cola_t* urgentes, hash_t* pacientes, hash_t* turnos, char** parametros) {
    if (errores_atender(doctores,parametros[0])) return;
    doctor_t* doctor = abb_obtener(doctores,parametros[0]);
    char* espec = doctor_ver_especialidad(doctor);
	heap_t* especialidad = hash_obtener(turnos,espec);
    if (!cola_esta_vacia(urgentes)) {
        char** primero = cola_ver_primero(urgentes);
        if (!strcmp(espec,primero[1])) {
            imprimir_atendido(primero[0],heap_cantidad(especialidad),espec);
			free_strv(cola_desencolar(urgentes));
            doctor_sumar_atendido(doctor);
        }
    }else if (heap_cantidad(especialidad)) {
		paciente_t* regular = heap_desencolar(especialidad);
        char* nombre = paciente_ver_nombre(regular);
        imprimir_atendido(nombre,heap_cantidad(especialidad),espec);
        free(nombre);
		doctor_sumar_atendido(doctor);
	} else {
		printf(SIN_PACIENTES);
	}
    free(espec);
}

void imprimir_doctores(lista_t* lista) {
    size_t n = lista_largo(lista);
    printf(DOCTORES_SISTEMA,n);
    for (size_t i = 1; !lista_esta_vacia(lista); i++) {
        doctor_t* doctor = lista_borrar_primero(lista);
        char* nombre = doctor_ver_nombre(doctor);
        char* especialidad = doctor_ver_especialidad(doctor);
        printf(INFORME_DOCTOR,i,nombre,especialidad,doctor_ver_atendidos(doctor));
        free(nombre);
        free(especialidad);
    }
    lista_destruir(lista,NULL);
}

bool error_informes(abb_t* doctores,char** parametros) {
    size_t largo = 0;
    while (parametros[largo] != NULL) {
        largo++;
    }
    if (largo != 2){
        printf(ENOENT_PARAMS,"INFORME");
        return true;
    }
    return false;
}

void imprimir_informe(abb_t* doctores, char** parametros) {
    if (error_informes(doctores,parametros)) return;
    char* min = parametros[0];
    char* max = parametros[1];
    if (!strcmp(min,CADENA_VACIA)) min = NULL;
    if (!strcmp(max,CADENA_VACIA)) max = NULL;
    lista_t* lista = abb_in_rango(doctores,min,max);
    imprimir_doctores(lista);
}

void vaciar_hash_turnos(hash_t* turnos) {
    hash_iter_t* iter = hash_iter_crear(turnos);
    while(!hash_iter_al_final(iter)) {
        const char* clave = hash_iter_ver_actual(iter);
        heap_t* heap = hash_obtener(turnos,clave);
        heap_destruir(heap,NULL);
        hash_iter_avanzar(iter);
    }
    hash_iter_destruir(iter);
    hash_destruir(turnos);
}

int orden_alfabetico_doctores(const char* doctor1, const char* doctor2) {
    return strcmp(doctor1,doctor2);
}

int orden_antiguedad_pacientes(const void* paciente1,const void* paciente2) {
    paciente_t* pac1 = (paciente_t*)paciente1;
    paciente_t* pac2 = (paciente_t*)paciente2;
    if (pac1 -> inscripcion >= pac2 -> inscripcion) return -1;
    return 1;
}

 