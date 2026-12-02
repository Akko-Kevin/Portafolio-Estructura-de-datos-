#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Pila.h>
#include <Cola.h>
#include <arbol.h>
#include <math.h>

void imprimir(void *);
int coincide(char apertura, char cierre);
int esOperador(char c);
int prioridad(char op);
char *crearCaracter(char c);
void infijaPostfija(char infija[], char postfija[]);
Nodoa *crearArbolExpresion(char expresion[]);
void capturarOperandos(Nodoa *raiz);

// CORREGIDO: Declarado como float para coincidir con la implementación
float evaluar(Nodoa *raiz); 

// Arreglo global para almacenar los valores con decimales de las variables
float valoresVariables[256] = {0.0f}; 

void capturarOperandos(Nodoa *raiz) {
    if (raiz == NULL) return;

    // Si es una hoja, es un operando
    if (raiz->izq == NULL && raiz->dch == NULL) {
        char variable = *(char *)(raiz->dato);
        
        // Pedimos el valor si es una letra y no ha sido capturada
        if (((variable >= 'A' && variable <= 'Z') || (variable >= 'a' && variable <= 'z')) 
            && valoresVariables[(unsigned char)variable] == 0.0f) {
            
            printf("Introduce el valor para el operando '%c': ", variable);
            scanf("%f", &valoresVariables[(unsigned char)variable]);
            getchar(); // Limpiar buffer
        }
    } else {
        capturarOperandos(raiz->izq);
        capturarOperandos(raiz->dch);
    }
}

float evaluar(Nodoa *raiz) {
    if (raiz == NULL) return 0.0f;

    // Si es una hoja
    if (raiz->izq == NULL && raiz->dch == NULL) {
        char c = *(char *)(raiz->dato);
        if (c >= '0' && c <= '9') {
            return (float)(c - '0');
        }
        return valoresVariables[(unsigned char)c];
    }

    // Evaluar subárboles
    float valorIzq = evaluar(raiz->izq);
    float valorDch = evaluar(raiz->dch);
    char operador = *(char *)(raiz->dato);

    switch (operador) {
        case '+': return valorIzq + valorDch;
        case '-': return valorIzq - valorDch;
        case '*': return valorIzq * valorDch;
        case '/': 
            if (valorDch == 0.0f) {
                printf("\n[Error]: División por cero. Retornando 0.\n");
                return 0.0f;
            }
            return valorIzq / valorDch;
        case '^': return powf(valorIzq, valorDch); // Operación de potencia
    }

    return 0.0f;
}

void imprimir(void *dato)
{
    printf("%c", *(char*)dato);
}

int coincide(char apertura, char cierre)
{
    return (apertura == '(' && cierre == ')') ||
           (apertura == '{' && cierre == '}') ||
           (apertura == '[' && cierre == ']');
}

int esOperador(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

// CORREGIDO: Se mantiene únicamente la versión que incluye la potencia '^'
int prioridad(char op) {
    switch(op) {
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        case '^': return 3;
    }
    return 0;
}

char *crearCaracter(char c)
{
    char *dato = (char *)malloc(sizeof(char));
    *dato = c;
    return dato;
}

void infijaPostfija(char infija[], char postfija[])
{
    char pila[50];
    int tope = -1;
    int j = 0;

    for(int i = 0; infija[i] != '\0'; i++)
    {
        char c = infija[i];

        if((c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9'))
        {
            postfija[j++] = c;
        }
        else if(c == '(')
        {
            pila[++tope] = c;
        }
        else if(c == ')')
        {
            while(tope >= 0 && pila[tope] != '(')
            {
                postfija[j++] = pila[tope--];
            }

            if(tope >= 0)
                tope--;
        }
        else if(esOperador(c))
        {
            while(tope >= 0 &&
                  prioridad(pila[tope]) >= prioridad(c))
            {
                postfija[j++] = pila[tope--];
            }

            pila[++tope] = c;
        }
    }

    while(tope >= 0)
    {
        postfija[j++] = pila[tope--];
    }

    postfija[j] = '\0';
}

Nodoa *crearArbolExpresion(char expresion[])
{
    char postfija[50];
    infijaPostfija(expresion, postfija);

    Nodoa *pilaNodos[50];
    int tope = -1;

    for(int i = 0; postfija[i] != '\0'; i++)
    {
        char c = postfija[i];

        if((c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9'))
        {
            pilaNodos[++tope] = crearNodoa(crearCaracter(c));
        }
        else if(esOperador(c))
        {
            Nodoa *derecha = pilaNodos[tope--];
            Nodoa *izquierda = pilaNodos[tope--];

            Nodoa *nuevo = crearNodoa(crearCaracter(c));

            nuevo->izq = izquierda;
            nuevo->dch = derecha;

            pilaNodos[++tope] = nuevo;
        }
    }

    return pilaNodos[tope];
}

int main()
{
    Arbol arbol;
    arbol.raiz = NULL;
    arbol.cant = 0;
    arbol.ordeN = NINGUNO;

    int opcion;
    char cadena[30];
    Pila pila = inicializarPila(-1);

    do
    {
        printf("\n===== MENU =====");
        printf("\n1. Capturar Expresion");
        printf("\n2. Imprimir Arbol de expresion");
        printf("\n3. Evaluar Expresion");
        printf("\n4. Terminar Programa");
        printf("\n\nOpcion: ");

        scanf("%d", &opcion);
        getchar();

        switch(opcion)
        {
                        case 1:
            {
                printf("\nCaptura cadena: ");
                // Leemos de forma segura la cadena usando funciones estándar de C
                fgets(cadena, 30, stdin);
                
                // Removemos el salto de línea '\n' que introduce fgets al presionar Enter
                cadena[strcspn(cadena, "\n")] = '\0';

                int valido = 1;

                for(int i = 0; cadena[i] != '\0'; i++)
                {
                    if(cadena[i] == '(' || cadena[i] == '{' || cadena[i] == '[')
                    {
                        push(&pila, &cadena[i]);
                    }
                    else if(cadena[i] == ')' || cadena[i] == '}' || cadena[i] == ']')
                    {
                        if(pilaVacia(pila))
                        {
                            valido = 0;
                            break;
                        }

                        char *cPila = (char*)pop(&pila);

                        if(!coincide(*cPila, cadena[i]))
                        {
                            valido = 0;
                            break;
                        }
                    }
                }

                if(!pilaVacia(pila))
                {
                    valido = 0;
                }

                if(valido)
                {
                    printf("\nCadena valida\n");
                    if(arbol.raiz != NULL)
                    {
                        liberarPostorden(arbol.raiz);
                    }
                    
                    // Limpiar valores capturados de la expresión anterior
                    memset(valoresVariables, 0, sizeof(valoresVariables));
                    
                    arbol.raiz = crearArbolExpresion(cadena);
                }
                else
                {
                    printf("\nCadena invalida\n");
                }

                eliminarPila(&pila, NULL);
                pila = inicializarPila(-1);
                break;
            }


            case 2:
                if(arbol.raiz == NULL)
                {
                    printf("\nNo existe una expresion capturada\n");
                }
                else
                {
                    printf("\nARBOL:\n");
                    imprimirArbol(arbol, imprimir);
                }
                break;

            case 3: // CORREGIDO: Bloque completado con lógica float
                if(arbol.raiz == NULL)
                {
                    printf("\nNo existe una expresion capturada\n");
                }
                else
                {
                    printf("\nPREORDEN:\n");
                    imprimirOrden(arbol, imprimir, PREORDEN);
                    printf("\n\nINORDEN:\n");
                    imprimirOrden(arbol, imprimir, ORDEN);
                    printf("\n\nPOSTORDEN:\n");
                    imprimirOrden(arbol, imprimir, POSTORDEN);

                    printf("\n\nCaptura de operandos\n");
                    capturarOperandos(arbol.raiz);
                    
                    float resultado = evaluar(arbol.raiz);
                    printf("\nResultado = %.2f\n", resultado);
                }
                break;

            case 4:
                if(arbol.raiz != NULL)
                {
                    liberarPostorden(arbol.raiz);
                }
                printf("\nMemoria liberada\n");
                break;

            default:
                printf("\nOpcion invalida");
        }
    } while(opcion != 4);

    return 0;
}
