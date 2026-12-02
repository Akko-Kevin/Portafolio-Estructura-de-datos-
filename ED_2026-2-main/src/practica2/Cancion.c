#include "Cancion.h"


Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] = 
	{
		(Cancion){"Despacito","Luis Fonsi",2017},
        (Cancion){"Gangnam Style","PSY",2012},
        (Cancion){"Cuando salio el sol","Luis Miguel",1998},
        (Cancion){"Macarena","Los del Río",1993},
        (Cancion){"Blinding Lights","The Weeknd",2020},
        (Cancion){"Shape of You","Ed Sheeran",2017},
        (Cancion){"Billie Jean","Michael Jackson",1982},
        (Cancion){"Take On Me","A-ha",1985},
        (Cancion){"Rolling in the Deep","Adele",2010},
        (Cancion){"Smells Like","Nirvana",1991},
        (Cancion){"Viva La Vida","Coldplay",2008},
        (Cancion){"Bad Guy","Billie Eilish",2019},
        (Cancion){"Levitating","Dua Lipa",2021},
        (Cancion){"Flowers","Miley Cyrus",2023},
        (Cancion){"As It Was","Harry Styles",2022}
	};	
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones)
{
	printf("\n Canciones TOTAL:%d",canciones.cant);
	for(int i = 0 ; i< canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu ",cancion->release_date);
}
void imprimirNombre(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}