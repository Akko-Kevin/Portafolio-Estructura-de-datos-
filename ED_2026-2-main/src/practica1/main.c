#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Lista.h>
#include "alumno.h"

int main(void) {
Lista lista = inicializarLista();
lista.comparar = compararMatricula;

    int opcion;

    do {
        printf("\n--- MENU ---\n");
        printf("1. Registrar Alumno\n");
        printf("2. Desplegar Alumnos\n");
		printf("3. Reordenar\n");
        printf("4. Buscar Alumno\n");
        printf("5. Borrar Alumno\n");
        printf("6. Finalizar programa\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        clear_buffer();

        switch (opcion) {
       case 1: {
    size_t mat = 0;
    printf("Ingrese matrícula: ");
    scanf("%u", &mat);
    clear_buffer();
    Alumno *nuevo = crearAlumno(mat);
    insertarOrdenado(&lista, nuevo);

    printf("Alumno registrado correctamente.\n");
    break;
}


        case 2:
            imprimirLista(lista, imprimirAlumno);
            break;

     case 3: {
    int criterio;

    printf("\nSeleccione criterio de orden:\n");
    printf("1. Matrícula\n");
    printf("2. Nombre\n");
    printf("3. Semestre\n");
    printf("4. Promedio\n");
    scanf("%d", &criterio);
    clear_buffer();

    switch (criterio) {
        case 1:
            ordenarLista(&lista, compararMatricula, ASCENDENTE);
            lista.comparar = compararMatricula;
            lista.orden = ASCENDENTE;
            break;

        case 2:
            ordenarLista(&lista, compararNombre, ASCENDENTE);
            lista.comparar = compararNombre;
            lista.orden = ASCENDENTE;
            break;

        case 3:
            ordenarLista(&lista, compararSemestre, ASCENDENTE);
            lista.comparar = compararSemestre;
            lista.orden = ASCENDENTE;
            break;

        case 4:
            ordenarLista(&lista, compararPromedio, ASCENDENTE);
            lista.comparar = compararPromedio;
            lista.orden = ASCENDENTE;
            break;

        default:
            printf("Criterio inválido.\n");
            break;
    }

    printf("Lista reordenada correctamente.\n");
    break;
}



     case 4: {
    int criterio;
    printf("\nSeleccione criterio de búsqueda:\n");
    printf("1. Matrícula\n2. Nombre\n3. Semestre\n4. Promedio\n");
    scanf("%d", &criterio);
	fn_comparar comparar;
    clear_buffer();

    void *valor = NULL;
    int encontrado = 0;

    if (criterio == 1) {
        unsigned int mat;
        printf("Ingrese matrícula: ");
        scanf("%u", &mat);
        clear_buffer();
        valor = &mat;
		comparar=compararMatricula;
        encontrado = buscarDato(lista, valor, comparar);
    } else if (criterio == 2) {
        char nombre[MAX];
        inputCadena("Ingrese nombre: ", nombre, MAX);
        valor = nombre;
        encontrado = buscarDato(lista, valor, compararNombre);
    } else if (criterio == 3) {
        int sem;
        inputEntero("Ingrese semestre: ", &sem);
        valor = &sem;
        encontrado = buscarDato(lista, valor, compararSemestre);
    } else if (criterio == 4) {
        float prom;
        inputFloat("Ingrese promedio: ", &prom);
        valor = &prom;
		comparar=compararPromedio;
        encontrado = buscarDato(lista, valor, comparar);
    } else {
        printf("Criterio inválido.\n");
        break;
    }

    encontrado = buscarDato(lista, valor, lista.comparar);

    if (encontrado) {
        printf("Alumno encontrado:\n");
        Nodo *actual = lista.inicio;
        while (actual != NULL) {
            if (lista.comparar(actual->dato, valor) == 0) {
                imprimirAlumno(actual->dato);
                printf("\n");
                break;
            }
            actual = actual->sig;
        }
    } else {
        printf("No se encontró el alumno.\n");
    }
    break;
}



        case 5: {
            unsigned int mat;
            printf("Ingrese matrícula a eliminar: ");
            scanf("%u", &mat);
            clear_buffer();

            eliminarDato(&lista, &mat, compararMatricula);
            printf("Alumno eliminado (si existía).\n");
            break;
        }

        case 6:
            printf("\nFIN DE PROGRAMA\n");
            break;

        default:
            printf("\nOpción inválida\n");
        }
    } while (opcion != 6);

    eliminarLista(&lista, free);
    return 0;
}
