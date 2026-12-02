#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <iostring.h>
#include <Nodo.h>
#include <heap.h>
#include <arbol.h>

#define MOSTRAR_MENU 5
#define MAX_PAGINAS 100

typedef struct
{
	char *nombre;
	int paginas;
} Documento;

Documento *crearDocumentoAleatorio(void);
void liberarDocumento(void *);
int compararDocumento(void *, void *);
void imprimirDocumento(void *);
Nodoa *construirNodos(Heap *, size_t, size_t);
void liberarNodos(Nodoa *);
void mostrarArbol(Heap *, size_t);
void mostrarArreglo(Heap *, size_t);
void mostrarHeap(Heap *, size_t);
void eliminarEn(Heap *, size_t);
void vaciarHeap(Heap *);

int main(void)
{
	Heap heap = {NULL, 0, HEAPMIN, compararDocumento};
	int opcion;
	srand((unsigned)time(NULL));

	do
	{
		printf("\n==================================================");
		printf("\n COLA DE IMPRESION (prioridad: %s paginas primero)",
			   heap.type == HEAPMIN ? "MENOS" : "MAS");
		printf("\n Primeros %d archivos:\n", MOSTRAR_MENU);
		printf("\n --- ARREGLO ---\n");
		if (!heap.cant)
			printf(" (vacia)\n");
		else
			mostrarArreglo(&heap, MOSTRAR_MENU);
		printf("\n --- ARBOL ---\n");
		mostrarArbol(&heap, MOSTRAR_MENU);
		printf("\n==================================================");
		printf("\n [0] CAMBIAR PRIORIDAD");
		printf("\n [1] MOSTRAR COLA DE IMPRESION");
		printf("\n [2] AGREGAR ARCHIVO");
		printf("\n [3] PROCESAR/IMPRIMIR ARCHIVO");
		printf("\n [4] ELIMINAR ARCHIVO");
		printf("\n [5] ELIMINAR TODOS LOS ARCHIVOS");
		printf("\n [6] TERMINAR PROGRAMA\n");

		if (!inputEntero("\n Opcion: ", &opcion))
			opcion = -1;

		switch (opcion)
		{
		case 0:
			heap.type = (heap.type == HEAPMIN) ? HEAPMAX : HEAPMIN;
			heapify_up(&heap);
			printf("\n Prioridad cambiada: se imprimen primero los archivos con %s paginas.\n",
				   heap.type == HEAPMIN ? "MENOS" : "MAS");
			break;

		case 1:
			if (!heap.cant)
				printf("\n La cola esta vacia.\n");
			else
			{
				printf("\n --- VERSION ARREGLO ---\n");
				mostrarArreglo(&heap, heap.cant);
				printf("\n\n --- VERSION ARBOL ---\n");
				mostrarArbol(&heap, heap.cant);
				printf("\n");
			}
			break;

		case 2:
		{
			Documento *doc = crearDocumentoAleatorio();
			printf("\n Archivo generado: ");
			imprimirDocumento(doc);
			printf("\n");
			insertarHeap(&heap, doc);
			break;
		}

		case 3:
			if (!heap.cant)
				printf("\n No hay archivos que procesar.\n");
			else
			{
				Documento *doc = removerHeap(&heap);
				printf("\n Imprimiendo: ");
				imprimirDocumento(doc);
				printf("\n");
				liberarDocumento(doc);
			}
			break;

		case 4:
			if (!heap.cant)
				printf("\n No hay archivos que eliminar.\n");
			else
			{
				int indice;
				printf("\n");
				mostrarArreglo(&heap, heap.cant);
				printf("\n");
				if (inputEntero("\n Indice del archivo a eliminar: ", &indice) &&
					indice >= 0 && (size_t)indice < heap.cant)
				{
					printf("\n Eliminado: ");
					imprimirDocumento(heap.datos[indice]);
					printf("\n");
					eliminarEn(&heap, (size_t)indice);
				}
				else
					printf("\n Indice invalido.\n");
			}
			break;

		case 5:
			vaciarHeap(&heap);
			printf("\n Cola de impresion vaciada.\n");
			break;

		case 6:
			vaciarHeap(&heap);
			printf("\n Memoria liberada. FIN DE PROGRAMA\n\n");
			break;

		default:
			printf("\n Opcion invalida.\n");
		}
	} while (opcion != 6);

	return 0;
}

Documento *crearDocumentoAleatorio(void)
{
	static const char *nombres[] = {"Reporte", "Tarea", "Factura", "Contrato", "Informe",
									"Tesis", "Manual", "Presentacion", "Carta", "Examen"};
	char buffer[64];
	Documento *doc = calloc(1, sizeof(Documento));
	if (!doc)
		return NULL;
	snprintf(buffer, sizeof(buffer), "%s_%02d", nombres[rand() % 10], rand() % 100);
	doc->nombre = cadenaDinamica(buffer);
	doc->paginas = 1 + rand() % MAX_PAGINAS;
	return doc;
}

void liberarDocumento(void *dato)
{
	Documento *doc = dato;
	if (!doc)
		return;
	free(doc->nombre);
	free(doc);
}

int compararDocumento(void *pa, void *pb)
{
	Documento *a = pa, *b = pb;
	if (a->paginas < b->paginas)
		return -1;
	if (a->paginas > b->paginas)
		return 1;
	return 0;
}

void imprimirDocumento(void *dato)
{
	Documento *doc = dato;
	printf("%s (%d pag)", doc->nombre, doc->paginas);
}

Nodoa *construirNodos(Heap *heap, size_t i, size_t limite)
{
	if (i >= limite)
		return NULL;
	Nodoa *nodo = calloc(1, sizeof(Nodoa));
	nodo->dato = heap->datos[i];
	nodo->izq = construirNodos(heap, 2 * i + 1, limite);
	nodo->dch = construirNodos(heap, 2 * i + 2, limite);
	return nodo;
}

void liberarNodos(Nodoa *nodo)
{
	if (!nodo)
		return;
	liberarNodos(nodo->izq);
	liberarNodos(nodo->dch);
	free(nodo);
}

void mostrarArbol(Heap *heap, size_t limite)
{
	Arbol arbol;
	if (!heap->cant)
	{
		printf(" (vacia)");
		return;
	}
	if (limite > heap->cant)
		limite = heap->cant;
	arbol.raiz = construirNodos(heap, 0, limite);
	arbol.cant = limite;
	imprimirArbol(arbol, imprimirDocumento);
	liberarNodos(arbol.raiz);
}

void mostrarArreglo(Heap *heap, size_t limite)
{
	if (limite > heap->cant)
		limite = heap->cant;
	for (size_t i = 0; i < limite; i++)
	{
		printf(" [%zu] ", i);
		imprimirDocumento(heap->datos[i]);
		printf("\n");
	}
}

void eliminarEn(Heap *heap, size_t i)
{
	Documento *doc = heap->datos[i];
	heap->datos[i] = heap->datos[--heap->cant];
	liberarDocumento(doc);
	if (!heap->cant)
	{
		free(heap->datos);
		heap->datos = NULL;
	}
	else
	{
		void **aux = realloc(heap->datos, heap->cant * sizeof(void *));
		if (aux)
			heap->datos = aux;
		heapify_up(heap);
	}
}

void vaciarHeap(Heap *heap)
{
	for (size_t i = 0; i < heap->cant; i++)
		liberarDocumento(heap->datos[i]);
	free(heap->datos);
	heap->datos = NULL;
	heap->cant = 0;
}