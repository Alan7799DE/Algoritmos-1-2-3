#include "testing.h"
#include "abb.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void pruebas_abb_alumno();

/* ******************************************************************
 *                        PROGRAMA PRINCIPAL
 * *****************************************************************/

int main(int argc, char *argv[])
{
    printf("~~~ PRUEBAS ALUMNO ~~~\n");
    pruebas_abb_alumno();

    return failure_count() > 0;
}
