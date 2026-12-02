
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <iostring.h>
#include <HashQ.h>
#include <arbol.h>
#include "Libro.h"

enum
{
	T_ISBN,
	T_TITULO,
	T_AUTOR,
	T_FECHA,
	T_INICIAL_TITULO,
	T_INICIAL_AUTOR,
	NUM_TABLAS
};
HashQTable tablas[NUM_TABLAS];
fn_comparar comparadorActual;

int foldingISBN(void *);
int folding(void *);	
int foldingAutor(void *);
int foldingFecha(void *);
int foldingInicialTitulo(void *);
int foldingInicialAutor(void *);

int compararISBN(void *,void *);
int compararAutor(void *,void *);
int compararFecha(void *,void *);
int compararInicialTitulo(void *,void *);
int compararInicialAutor(void *,void *);

int cmpTitulo(void *,void *);
int cmpFechaTitulo(void *,void *);
int cmpAutorFechaTitulo(void *,void *);

void iniciarTabla(HashQTable *,fn_folding,fn_comparar);
void agregarLibro(Libro *);
void eliminarLibro(Libro *);
void agregarAlArbol(void *,void *);
void imprimirLinea(void *);
void mostrarResultados(Arbol *);
int leerTexto(char *,char *,int);
int leerInicial(char *);

void menuISBN(void);
void menuTitulo(void);
void menuAutor(void);
void menuFecha(void);
void menuEliminar(void);

int main(void)
{
	iniciarTabla(&tablas[T_ISBN],foldingISBN,compararISBN);
	iniciarTabla(&tablas[T_TITULO],folding,compararTitulo);
	iniciarTabla(&tablas[T_AUTOR],foldingAutor,compararAutor);
	iniciarTabla(&tablas[T_FECHA],foldingFecha,compararFecha);
	iniciarTabla(&tablas[T_INICIAL_TITULO],foldingInicialTitulo,compararInicialTitulo);
	iniciarTabla(&tablas[T_INICIAL_AUTOR],foldingInicialAutor,compararInicialAutor);
	
	Acervo acervo = obtener_libros();
	for(int i = 0; i < acervo.cantidad ; i++)
		agregarLibro(acervo.libros+i);
	
	int opcion;
	do
	{
		printf("\n\n MOTOR DE BUSQUEDA DEL ACERVO BIBLIOGRAFICO");
		printf("\n [1] Buscar por ISBN");
		printf("\n [2] Buscar por titulo");
		printf("\n [3] Buscar por autor");
		printf("\n [4] Buscar por fecha");
		printf("\n [5] Eliminar libro");
		printf("\n [0] Salir\n");
		if(!inputEntero("\n Opcion: ",&opcion))
			opcion = -1;
		switch(opcion)
		{
			case 1: menuISBN(); break;
			case 2: menuTitulo(); break;
			case 3: menuAutor(); break;
			case 4: menuFecha(); break;
			case 5: menuEliminar(); break;
			case 0: break;
			default: printf("\n Opcion invalida");
		}
	}while(opcion != 0);
	
	for(int i = 0; i < NUM_TABLAS; i++)
		free(tablas[i].table);
	printf("\n\n FIN DE PROGRAMA\n");
	return 0;
}

int folding(void *data)
{
	char *cadena = ((Libro*)data)->titulo;
	int key = 0,sector = 1,sumatoria=0;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		sumatoria += cadena[i];
		if( i!=0 && (i+1)%3 == 0)
		{
			key+= sector*sumatoria;
			sumatoria = 0;
			sector++;
		}
	}	
	key+= sector*sumatoria;
	return key;
}

int foldingAutor(void *data)
{
	char *cadena = ((Libro*)data)->autor;
	int key = 0,sector = 1,sumatoria=0;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		sumatoria += cadena[i];
		if( i!=0 && (i+1)%3 == 0)
		{
			key+= sector*sumatoria;
			sumatoria = 0;
			sector++;
		}
	}	
	key+= sector*sumatoria;
	return key;
}


int foldingISBN(void *data)
{
	char *isbn = ((Libro*)data)->isbn;
	int key = 0,grupo = 0,n = 0,sector = 1;
	for(int i = 0; isbn[i]!='\0'; i++)
	{
		if( !isdigit((unsigned char)isbn[i]) )
			continue;
		grupo = grupo*10 + (isbn[i]-'0');
		if( ++n == 3 )
		{
			key += sector*grupo;
			grupo = 0;
			n = 0;
			sector++;
		}
	}
	return key + sector*grupo;
}

int foldingFecha(void *data)
{
	return ((Libro*)data)->fecha;
}

int foldingInicialTitulo(void *data)
{
	return toupper((unsigned char)((Libro*)data)->titulo[0]);
}

int foldingInicialAutor(void *data)
{
	return toupper((unsigned char)((Libro*)data)->autor[0]);
}

int compararISBN(void *a,void *b)
{
	return strcmp(((Libro*)a)->isbn,((Libro*)b)->isbn);
}

int compararAutor(void *a,void *b)
{
	return strcmp(((Libro*)a)->autor,((Libro*)b)->autor);
}

int compararFecha(void *a,void *b)
{
	return ((Libro*)a)->fecha - ((Libro*)b)->fecha;
}

int compararInicialTitulo(void *a,void *b)
{
	return foldingInicialTitulo(a) - foldingInicialTitulo(b);
}

int compararInicialAutor(void *a,void *b)
{
	return foldingInicialAutor(a) - foldingInicialAutor(b);
}

int cmpTitulo(void *a,void *b)
{
	Libro *x = a,*y = b;
	int r = strcmpIC(x->titulo,y->titulo);
	return r ? r : strcmp(x->isbn,y->isbn);
}

int cmpFechaTitulo(void *a,void *b)
{
	Libro *x = a,*y = b;
	if( x->fecha != y->fecha )
		return x->fecha < y->fecha ? -1 : 1;
	return cmpTitulo(a,b);
}

int cmpAutorFechaTitulo(void *a,void *b)
{
	Libro *x = a,*y = b;
	int r = strcmpIC(x->autor,y->autor);
	return r ? r : cmpFechaTitulo(a,b);
}

void iniciarTabla(HashQTable *tabla,fn_folding fn_fold,fn_comparar fn_comp)
{
	tabla->table = calloc(11,sizeof(void*));
	tabla->len = 11;
	tabla->cant = 0;
	tabla->min = 30;
	tabla->max = 60;
	tabla->fixed = (tabla->min+tabla->max)/2;
	tabla->folding = fn_fold;
	tabla->imprimir = imprimirLibro;
	tabla->comparar = fn_comp;
	tabla->verbose = 0;
}

void agregarLibro(Libro *libro)
{
	for(int i = 0; i < NUM_TABLAS; i++)
	{
		fn_insertKey(&tablas[i],libro);
		remap(&tablas[i]);
	}
}

void eliminarLibro(Libro *libro)
{
	for(int i = 0; i < NUM_TABLAS; i++)
	{
		fn_deleteExact(&tablas[i],libro);
		remap(&tablas[i]);
	}
}

void agregarAlArbol(void *dato,void *contexto)
{
	insertarOrdenadoArbol((Arbol*)contexto,dato,comparadorActual);
}

void imprimirLinea(void *dato)
{
	printf("\n");
	imprimirLibro(dato);
}

void mostrarResultados(Arbol *arbol)
{
	if(!arbol->cant)
		printf("\n No se encontraron libros");
	else
	{
		printf("\n %u libro(s) encontrado(s):",(unsigned)arbol->cant);
		imprimirOrden(*arbol,imprimirLinea,ORDEN);   
	}
	eliminarArbol(arbol);
}

int leerTexto(char *mensaje,char *destino,int max)
{
	char buffer[128];
	if(!inputCadena(mensaje,buffer,sizeof(buffer)))
		return 0;
	strncpy(destino,buffer,max-1);
	destino[max-1] = '\0';
	return 1;
}

int leerInicial(char *mensaje)
{
	char buffer[8];
	if(!inputCadena(mensaje,buffer,sizeof(buffer)) || buffer[0]=='\0')
		return 0;
	return toupper((unsigned char)buffer[0]);
}


void menuISBN(void)
{
	Libro prototipo = {"","","",0,0};
	if(!leerTexto("\n ISBN: ",prototipo.isbn,MAX_ISBN))
		return;
	Libro *libro = fn_searchKey(&tablas[T_ISBN],&prototipo);
	if(libro)
	{
		printf("\n LIBRO ENCONTRADO:\n ");
		imprimirLibro(libro);
	}
	else
		printf("\n No existe un libro con ese ISBN");
}

void menuTitulo(void)
{
	int op;
	Libro prototipo = {"","","",0,0};
	printf("\n [1] En base a un titulo\n [2] En rango de iniciales\n [0] Regresar");
	if(!inputEntero("\n Opcion: ",&op))
		return;
	if(op == 1)
	{
		if(!leerTexto("\n Titulo: ",prototipo.titulo,MAX_TITULO))
			return;
		Libro *libro = fn_searchKey(&tablas[T_TITULO],&prototipo);
		if(libro)
		{
			printf("\n LIBRO ENCONTRADO:\n ");
			imprimirLibro(libro);
		}
		else
			printf("\n No existe un libro con ese titulo");
	}
	else if(op == 2)
	{
		int inf = leerInicial("\n Inicial inferior: ");
		int sup = leerInicial(" Inicial superior: ");
		if(!inf || !sup)
		{
			printf("\n Iniciales invalidas");
			return;
		}
		if(inf > sup){ int aux = inf; inf = sup; sup = aux; }
		Arbol arbol = {NULL,0,ASCENDENTE};
		comparadorActual = cmpTitulo;
		for(int c = inf; c <= sup; c++)
		{
			prototipo.titulo[0] = c;
			prototipo.titulo[1] = '\0';
			fn_searchAll(&tablas[T_INICIAL_TITULO],&prototipo,agregarAlArbol,&arbol);
		}
		mostrarResultados(&arbol);
	}
}

void menuAutor(void)
{
	int op;
	Libro prototipo = {"","","",0,0};
	printf("\n [1] En base a un autor\n [2] En rango de iniciales\n [0] Regresar");
	if(!inputEntero("\n Opcion: ",&op))
		return;
	if(op == 1)
	{
		if(!leerTexto("\n Autor: ",prototipo.autor,MAX_AUTOR))
			return;
		Arbol arbol = {NULL,0,ASCENDENTE};
		comparadorActual = cmpFechaTitulo;		
		fn_searchAll(&tablas[T_AUTOR],&prototipo,agregarAlArbol,&arbol);
		mostrarResultados(&arbol);
	}
	else if(op == 2)
	{
		int inf = leerInicial("\n Inicial inferior: ");
		int sup = leerInicial(" Inicial superior: ");
		if(!inf || !sup)
		{
			printf("\n Iniciales invalidas");
			return;
		}
		if(inf > sup){ int aux = inf; inf = sup; sup = aux; }
		Arbol arbol = {NULL,0,ASCENDENTE};
		comparadorActual = cmpAutorFechaTitulo;	
		for(int c = inf; c <= sup; c++)
		{
			prototipo.autor[0] = c;
			prototipo.autor[1] = '\0';
			fn_searchAll(&tablas[T_INICIAL_AUTOR],&prototipo,agregarAlArbol,&arbol);
		}
		mostrarResultados(&arbol);
	}
}

void menuFecha(void)
{
	int op;
	Libro prototipo = {"","","",0,0};
	printf("\n [1] En base a un anio\n [2] En rango de anios\n [0] Regresar");
	if(!inputEntero("\n Opcion: ",&op))
		return;
	if(op == 1)
	{
		if(!inputEntero("\n Anio: ",&prototipo.fecha))
			return;
		Arbol arbol = {NULL,0,ASCENDENTE};
		comparadorActual = cmpTitulo;			
		fn_searchAll(&tablas[T_FECHA],&prototipo,agregarAlArbol,&arbol);
		mostrarResultados(&arbol);
	}
	else if(op == 2)
	{
		int inf,sup;
		if(!inputEntero("\n Anio inferior: ",&inf) || !inputEntero(" Anio superior: ",&sup))
			return;
		if(inf > sup){ int aux = inf; inf = sup; sup = aux; }
		Arbol arbol = {NULL,0,ASCENDENTE};
		comparadorActual = cmpFechaTitulo;	
		for(int anio = inf; anio <= sup; anio++)
		{
			prototipo.fecha = anio;
			fn_searchAll(&tablas[T_FECHA],&prototipo,agregarAlArbol,&arbol);
		}
		mostrarResultados(&arbol);
	}
}

void menuEliminar(void)
{
	int op;
	printf("\n [1] Eliminar libro por ISBN\n [0] Regresar");
	if(!inputEntero("\n Opcion: ",&op) || op != 1)
		return;
	Libro prototipo = {"","","",0,0};
	if(!leerTexto("\n ISBN del libro a eliminar: ",prototipo.isbn,MAX_ISBN))
		return;
	Libro *libro = fn_searchKey(&tablas[T_ISBN],&prototipo);
	if(!libro)
	{
		printf("\n No existe un libro con ese ISBN");
		return;
	}
	printf("\n Eliminando:\n ");
	imprimirLibro(libro);
	eliminarLibro(libro);	
	printf("\n\n Libro eliminado");
}
