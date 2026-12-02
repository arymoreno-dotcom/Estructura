//printf("\n ");
//mingw32-make -C src\practica3 rebuild
//Este comando funciona para compilar todas las carpeta
//mingw32-make -C src\practica3 run
//Correr programa

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Pila.h"
#include "iostring.h"

void filtrarEspacios(const char *origen,char *destino);
int  Palindromo(const char *cadena);

int  Apertura(char c);
int  Cierre(char c);
int  coincide(char apertura,char cierre);
int  verificarParentesis(const char *cadena);

int main(void)
{
	int op;

	do
	{
		printf("-----------MENU--------------\n");
		printf("1. Palindromo\n");
		printf("2. Verificacion de parentesis\n");
		printf("3. Terminar ejecucion\n");
		inputEntero("Seleccione una opcion: ",&op);

		switch(op)
		{
			case 1:
			{
				char *frase = NULL;
				inputCadenaDinamica("\nIngrese una palabra o frase: ",&frase,200);

				if(Palindromo(frase))
					printf("\n\"%s\" SI es un palindromo.\n",frase);
				else
					printf("\n\"%s\" NO es un palindromo.\n",frase);

				free(frase);
				break;
			}
			case 2:
			{
				char *exp = NULL;
				inputCadenaDinamica("\nIngrese la cadena con ( ), { }, [ ]: ",&exp,200);

				if(verificarParentesis(exp))
					printf("\n\"%s\" -> Valido\n",exp);
				else
					printf("\n\"%s\" -> Invalido\n",exp);

				free(exp);
				break;
			}
			case 3:
				printf("\nFinalizando el programa...\n");
				break;
			default:
				printf("\nOpcion invalida, intente de nuevo.\n");
		}
		printf("\n");

	}while(op != 3);

	return 0;
}
void filtrarEspacios(const char *origen,char *destino)
{
	int i,j = 0;
	for(i = 0; origen[i] != '\0'; i++)
	{
		if(origen[i] != ' ')
			destino[j++] = origen[i];
	}
	destino[j] = '\0';
}

int Palindromo(const char *cadena)
{
	int longitud = strlen(cadena);
	char *filtrada  = malloc(longitud + 1);
	char *invertida = malloc(longitud + 1);
	Pila pila = inicializarPila(0);
	int i,P;

	filtrarEspacios(cadena,filtrada);

	for(i = 0; filtrada[i] != '\0'; i++)
		push(&pila,(void*)(long)filtrada[i]);

	i = 0;
	while(!pilaVacia(pila))
	{
		char c = (char)(long)pop(&pila);
		invertida[i++] = c;
	}
	invertida[i] = '\0';

	P = (strcmp(filtrada,invertida) == 0);

	free(filtrada);
	free(invertida);
	return P;
}

int Apertura(char c)
{
	return (c == '(' || c == '{' || c == '[');
}

int Cierre(char c)
{
	return (c == ')' || c == '}' || c == ']');
}

int coincide(char apertura,char cierre)
{
	return (apertura == '(' && cierre == ')') || (apertura == '{' && cierre == '}') || (apertura == '[' && cierre == ']');
}

int verificarParentesis(const char *cadena)
{
	Pila pila = inicializarPila(0);
	int i,valido = 1;

	for(i = 0; cadena[i] != '\0' && valido; i++)
	{
		char c = cadena[i];

		if(Apertura(c))
			push(&pila,(void*)(long)c);
		else if(Cierre(c))
		{
			if(pilaVacia(pila))
				valido = 0;
			else
			{
				char tope = (char)(long)pop(&pila);
				if(!coincide(tope,c))
					valido = 0;
			}
		}
	}

	if(valido && !pilaVacia(pila))
		valido = 0;

	while(!pilaVacia(pila))
		pop(&pila);

	return valido;
}