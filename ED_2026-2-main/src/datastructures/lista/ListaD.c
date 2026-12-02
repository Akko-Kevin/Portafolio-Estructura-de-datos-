#include "ListaD.h"

ListaD inicializarListaD(void)
{
    return (ListaD){.inicio=NULL, .fin=NULL, .actual=NULL,
                .ninguno=NULL, .circular=NULL,
                .cant=0, .orden=NULL, .comparar=NULL};
}

void insertarOrdenadoD(ListaD *lista,void *dato)
{
    if(!lista->inicio || lista->comparar(dato,lista->inicio->dato) < 0)
        insertarInicioD(lista,dato);
    else if(lista->comparar(dato,lista->fin->dato) > 0)
        insertarFinalD(lista,dato);
    else
    {
        Nodod *nuevo = crearNodod(dato);
        Nodod *q = lista->inicio;
        Nodod *p = q->sig;

        while(p && lista->comparar(dato,p->dato) > 0)
        {
            q = p;
            p = p->sig;
        }

        q->sig = nuevo;
        nuevo->ant = q;
        nuevo->sig = p;
        if(p) p->ant = nuevo;

        lista->cant++;
    }
}

void imprimirListaIFD(ListaD lista,fn_imprimir imprimir)
{
    if(!lista.inicio) return;

    Nodod *aux = lista.inicio;
    while(aux)
    {
        printf("\n");
        imprimir(aux->dato);
        aux = aux->sig;
    }
}

void imprimirListaFID(ListaD lista,fn_imprimir imprimir)
{
    if(!lista.fin) return;

    Nodod *aux = lista.fin;
    while(aux)
    {
        printf("\n");
        imprimir(aux->dato);
        aux = aux->ant;
    }
}

void eliminarListaD(ListaD *lista,fn_free liberar)
{
    while(lista->inicio)
    {
        Nodod *aux = lista->inicio;
        lista->inicio = aux->sig;
        liberar(aux->dato);
        free(aux);
    }
    lista->fin = NULL;
    lista->cant = 0;
}

void insertarInicioD(ListaD *lista,void *dato)
{
    Nodod *nuevo = crearNodod(dato);

    if(!lista->inicio)
        lista->inicio = lista->fin = nuevo;
    else
    {
        nuevo->sig = lista->inicio;
        lista->inicio->ant = nuevo;
        lista->inicio = nuevo;
    }

    lista->cant++;
}

void insertarFinalD(ListaD *lista,void *dato)
{
    Nodod *nuevo = crearNodod(dato);

    if(!lista->inicio)
        lista->inicio = lista->fin = nuevo;
    else
    {
        nuevo->ant = lista->fin;
        lista->fin->sig = nuevo;
        lista->fin = nuevo;
    }

    lista->cant++;
}

void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar)
{
    Nodod *aux = lista->inicio;

    while(aux)
    {
        if(comparar(aux->dato, dato) == 0)
        {
            if(aux->ant) aux->ant->sig = aux->sig;
            else lista->inicio = aux->sig;

            if(aux->sig) aux->sig->ant = aux->ant;
            else lista->fin = aux->ant;

            free(aux);
            lista->cant--;
            return;
        }
        aux = aux->sig;
    }
}

int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar)
{
    Nodod *aux = lista.inicio;
    int pos = 0;

    while(aux)
    {
        if(comparar(aux->dato, dato) == 0)
            return pos;

        aux = aux->sig;
        pos++;
    }

    return -1;
}

void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden)
{
    if(!lista->inicio) return;

    for(Nodod *i = lista->inicio; i; i = i->sig)
    {
        for(Nodod *j = i->sig; j; j = j->sig)
        {
            if((orden == ASCENDENTE && comparar(i->dato, j->dato) > 0) ||
               (orden == DESCENDENTE && comparar(i->dato, j->dato) < 0))
            {
                void *tmp = i->dato;
                i->dato = j->dato;
                j->dato = tmp;
            }
        }
    }
}
