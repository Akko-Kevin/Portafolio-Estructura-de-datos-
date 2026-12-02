#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <ListaD.h>
#include "Cancion.h"


int main(void)
{
    int option, corre_programa;

	int modo_bucle = 0;
    Canciones canciones = cargarCanciones();
    ListaD lista = inicializarListaD();
    lista.actual = NULL;

    corre_programa = 1;

    while(corre_programa)
    {
        printf(" %s <<-- %s -->> %s\n",
		(lista.actual && (lista.actual->ant || modo_bucle))
        ? ((Cancion*)(lista.actual->ant ? lista.actual->ant->dato : lista.fin->dato))->nombre
        : "Ninguna",
		lista.actual ? ((Cancion*)lista.actual->dato)->nombre : "Ninguna",
		(lista.actual && (lista.actual->sig || modo_bucle))
        ? ((Cancion*)(lista.actual->sig ? lista.actual->sig->dato : lista.inicio->dato))->nombre
        : "Ninguna"
		);



        printf("\n\r [0] BUCLE");
        printf("\n\r [1] ANTERIOR");
        printf("\n\r [2] SIGUIENTE");
        printf("\n\r [3] AGREGAR CANCION");
        printf("\n\r [4] MOSTRAR LISTA DE REPRODUCCION");
        printf("\n\r [5] QUITAR CANCION");
        printf("\n\r [6] REINICIAR REPRODUCCION");
        printf("\n\r [7] TERMINAR PROGRAMA");

        printf("\n\r Escoge opcion: ");
        scanf("%d",&option);
        clear_buffer();

        switch(option)
        {
        case 0:
		modo_bucle = !modo_bucle;
		printf("\nModo circular %s", modo_bucle ? "ACTIVADO" : "DESACTIVADO");
		break;


        case 1: 
			if(lista.actual && lista.actual->ant) {
				lista.actual = lista.actual->ant;
				printf("\nReproduciendo: ");
				imprimirCancion(lista.actual->dato);
			}
			else if(modo_bucle) {
				lista.actual = lista.fin;
				printf("\nReproduciendo (reinicio en bucle): ");
				imprimirCancion(lista.actual->dato);
			}
			else {
				printf("\nYa se terminó la reproducción de canciones.");
			}
			break;

		case 2: 
			if(lista.actual && lista.actual->sig) {
				lista.actual = lista.actual->sig;
				printf("\nReproduciendo: ");
				imprimirCancion(lista.actual->dato);
			}
			else if(modo_bucle) {
				lista.actual = lista.inicio;
				printf("\nReproduciendo (reinicio en bucle): ");
				imprimirCancion(lista.actual->dato);
			}
			else {
				printf("\nYa se terminó la reproducción de canciones.");
			}
			break;


        case 3:
            imprimirCanciones(canciones);

            printf("\nSelecciona índice de canción: ");
            int idx;
            scanf("%d",&idx);
            clear_buffer();

            if(idx < 0 || idx >= canciones.cant) {
                printf("\nÍndice inválido.");
                break;
            }

            imprimirListaIFD(lista, imprimirCancion);

            printf("\nPosición en lista (0 = inicio): ");
            int pos;
            scanf("%d",&pos);
            clear_buffer();

            if(pos <= 0)
                insertarInicioD(&lista, &canciones.cancion[idx]);
            else if(pos >= lista.cant)
                insertarFinalD(&lista, &canciones.cancion[idx]);
            else {
                Nodod *aux = lista.inicio;
                for(int i=0; i<pos-1; i++)
                    aux = aux->sig;

                Nodod *nuevo = crearNodod(&canciones.cancion[idx]);
                nuevo->sig = aux->sig;
                nuevo->ant = aux;
                aux->sig->ant = nuevo;
                aux->sig = nuevo;
                lista.cant++;

                Nodod *tmp = lista.inicio;
                while(tmp->sig)
                    tmp = tmp->sig;
                lista.fin = tmp;
            }

            if(!lista.actual)
                lista.actual = lista.inicio;

            printf("\nCanción agregada.");

            if (lista.ninguno == NULL)
                lista.ninguno = lista.inicio;

            if (lista.circular == NULL)
                lista.circular = lista.fin;

            break;

        case 4:
            imprimirListaIFD(lista, imprimirCancion);
            break;

        case 5:
            imprimirListaIFD(lista, imprimirCancion);

            printf("\nSelecciona índice a quitar: ");
            int q;
            scanf("%d",&q);
            clear_buffer();

            Nodod *aux = lista.inicio;
            int i = 0;

            while(aux && i < q) {
                aux = aux->sig;
                i++;
            }

            if(!aux) {
                printf("\nÍndice inválido.");
                break;
            }

            if(aux->ant) aux->ant->sig = aux->sig;
            else lista.inicio = aux->sig;

            if(aux->sig) aux->sig->ant = aux->ant;
            else lista.fin = aux->ant;

            if(lista.actual == aux)
                lista.actual = lista.inicio;

            free(aux);
            lista.cant--;

            printf("\nCanción eliminada.");
            break;

        case 6:
            lista.actual = lista.inicio;
            if(lista.actual) {
                printf("\nReproducción reiniciada: ");
                imprimirCancion(lista.actual->dato);
            }
            break;

        case 7:
            corre_programa = 0;
            break;
        }

        printf("\n\nENTER PARA CONTINUAR...");
        clear_buffer();
    }
}
