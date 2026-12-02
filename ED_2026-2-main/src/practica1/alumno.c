#include "alumno.h"


Alumno *crearAlumno(size_t matricula)
{
	Alumno *nuevo = calloc(1,sizeof(Alumno));
	nuevo->matricula = matricula;
	inputCadena("Captura nombre: ",nuevo->nombre,MAX);
	inputEntero("Captura semestre: ",&nuevo->semestre);
	inputFloat("Captura promedio: ",&nuevo->promedio);
	return nuevo;
}


void imprimirAlumno(void *a)
{	
	Alumno alumno = *(Alumno*)a;
	printf("%-8u | ",alumno.matricula);
	printf("%-20s | ",alumno.nombre);
	printf("%3d | ",alumno.semestre);
	printf("%.2f | ",alumno.promedio);
}

int compararMatricula(void *pa, void *pb) {
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;
    if (a->matricula > b->matricula) return 1;
    else if (a->matricula < b->matricula) return -1;
    else return 0;
}
int compararNombre(void *pa, void *pb) {
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;
    return strcmp(a->nombre, b->nombre);
}

int compararSemestre(void *pa, void *pb) {
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;
    if (a->semestre > b->semestre) return 1;
    else if (a->semestre < b->semestre) return -1;
    else return 0;
}

int compararPromedio(void *pa, void *pb) {
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;
    if (a->promedio > b->promedio) return 1;
    else if (a->promedio < b->promedio) return -1;
    else return 0;
}