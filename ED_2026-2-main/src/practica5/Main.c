#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

void imprimir(void*);

int main()
{
    Arbol arbol;
    arbol.raiz = NULL;

    int opcion, num;

    do
    {
        printf("\n===== MENU =====");
        printf("\n1. Insertar en Arbol");
        printf("\n2. Eliminar dato");
        printf("\n3. Equilibrar Arbol");
        printf("\n4. Mostrar Arbol");
        printf("\n5. Terminar");
        printf("\nOpcion: ");
        scanf("%d", &opcion);

        switch(opcion)
        {
            case 1:
                printf("Numero: ");
                scanf("%d",&num);

                insertar(&arbol,num);
                break;

            case 2:
                printf("Dato a eliminar: ");
                scanf("%d",&num);

                eliminar(&arbol,num);
                break;

            case 3:
                equilibrar(&arbol);
                break;

            case 4:
                printf("\nPREORDEN: ");
                imprimirOrden(arbol,imprimir,PREORDEN);

                printf("\nINORDEN: ");
                imprimirOrden(arbol,imprimir,ORDEN);

                printf("\nPOSTORDEN: ");
                imprimirOrden(arbol,imprimir,POSTORDEN);

                printf("\n\nARBOL:\n");
                imprimirArbol(arbol,imprimir);
                break;

            case 5:
                liberarPostorden(arbol.raiz);
                printf("\nMemoria liberada\n");
                break;

            default:
                printf("\nOpcion invalida");
        }

    }while(opcion != 5);

    return 0;
}

void imprimir(void *dato)
{
	printf("%d",*(int*)dato);
}

