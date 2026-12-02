#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Pila.h>
#include <Cola.h>

void imprimir(void *);

void imprimir(void *dato){
	printf("%c",*(char*)dato);
}

int coincide(char apertura, char cierre) {
    return (apertura == '(' && cierre == ')') ||
           (apertura == '{' && cierre == '}') ||
           (apertura == '[' && cierre == ']');
}

int main(void)
{
	char cadena[30];
	int option,corre_programa;
	Pila pila = inicializarPila(-1);	
	Cola cola = inicializarCola();
	corre_programa=1;
    while(corre_programa)
    {
        printf("\n\r [0] PALINDROMO");
        printf("\n\r [1] VERIFICACION PARENTESIS");
        printf("\n\r [2] SALIR DEL PROGRAMA");
        printf("\n\r Escoge opcion: ");
        scanf("%d",&option);
		clear_buffer();
		switch(option)
        {
        case 0:
                
				inputCadena("\n Captura cadena: ",cadena,30);
				
				for(int i=0; cadena[i]!='\0' ; i++)
				{
					if (cadena[i] != ' '){
					//char c = tolower(cadena[i]);
					push(&pila, &cadena[i]);
					enqueue(&cola, &cadena[i]);	
					}
				}
				int palindromo = 1;
				while(!pilaVacia(pila)&& !cola.cant == 0){
				char *cPila = (char*)pop(&pila);
				char *cCola = (char*)dequeue(&cola);
				
					if(*cPila !=*cCola){
						palindromo = 0;
						break;
					}
					
				}
				
				if (palindromo){
				    printf("\n La cadena es un palindromo\n");
				}
				else 
					printf("\n La cadena no es un palindromo\n");
				
				eliminarPila(&pila,NULL);
				eliminarCola(&cola,NULL);
				
				
                break;
        case 1:
			inputCadena("\n Captura cadena: ", cadena, 30);

			int valido = 1;

			for (int i = 0; cadena[i] != '\0'; i++) {
				if (cadena[i] == '(' || cadena[i] == '{' || cadena[i] == '[') {
					push(&pila, &cadena[i]);
				} else if (cadena[i] == ')' || cadena[i] == '}' || cadena[i] == ']') {
					if (pilaVacia(pila)) {
						valido = 0;
						break;
					}
					char *cPila = (char*)pop(&pila);
					if (!coincide(*cPila, cadena[i])) {
						valido = 0;
						break;
					}
				}
			}

			 if (!pilaVacia(pila)) {
				valido = 0;
			}

			if (valido)
				printf("Cadena valida\n");
			else
				printf("Cadena invalida\n");

			eliminarPila(&pila, NULL);
			break;
		
        case 2:
                break;
        case 3:
                corre_programa=0;
                break;
        default:
                break;
        }
		printf("\n\nENTER PARA CONTINUAR...");
		clear_buffer();
    }
    printf("\n FIN DE PROGRAMA \n\r");
    return 0;
}

