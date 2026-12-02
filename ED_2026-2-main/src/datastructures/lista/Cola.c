#include "Cola.h"

Cola *crearCola(void)
{
	return (Cola*)calloc(1,sizeof(Cola));
}

Cola inicializarCola(void)
{
	return (Cola){.inicio=NULL,.fin=NULL,.cant=0};
}

void enqueue(Cola *cola,void *dato)
{
	Nodo *nuevo = crearNodo(dato);
    if(!cola->inicio) {
        cola->inicio = cola->fin = nuevo;
    } else {
        cola->fin->sig = nuevo;
        cola->fin = nuevo;
    }
    cola->cant++;
}

void enqueueN(Cola *cola,Nodo* nodo)
{
	nodo->sig = NULL;
    if(!cola->inicio) {
        cola->inicio = cola->fin = nodo;
    } else {
        cola->fin->sig = nodo;
        cola->fin = nodo;
    }
    cola->cant++;
}

void* dequeue(Cola *cola)
{
	if(!cola->inicio) return NULL;
    Nodo *aux = cola->inicio;
    void *dato = aux->dato;
    cola->inicio = aux->sig;
    if(!cola->inicio) cola->fin = NULL;
    free(aux);
    cola->cant--;
    return dato;
}

Nodo* dequeueN(Cola *cola)
{
	if(!cola->inicio) return NULL;
    Nodo *aux = cola->inicio;
    cola->inicio = aux->sig;
    if(!cola->inicio) cola->fin = NULL;
    cola->cant--;
    return aux;
}

void imprimirCola(Cola cola,fn_imprimir imprimir)
{
	 Nodo *aux = cola.inicio;
    while(aux) {
        imprimir(aux->dato);
        aux = aux->sig;
    }
}

void eliminarCola(Cola *cola,fn_free liberar)
{
	while(cola->inicio) {
        Nodo *aux = cola->inicio;
        cola->inicio = aux->sig;
        liberar(aux->dato);
        free(aux);
    }
    cola->fin = NULL;
    cola->cant = 0;
}

int buscarDatoCola(Cola cola,void *dato,fn_comparar comparar)
{
	Nodo *aux = cola.inicio;
    int pos = 0;
    while(aux) {
        if(comparar(aux->dato, dato) == 0) return pos;
        aux = aux->sig;
        pos++;
    }
    return -1;
}