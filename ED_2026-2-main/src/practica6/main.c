//mingw32-make -C src\practica6 rebuild
//Este comando funciona para compilar todas las carpetas
//mingw32-make -C src\practica6 run
//Correr programa

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>
#include <Pila.h>

#define MAX_EXP 100

char *crearSimbolo(char);
void imprimirSimbolo(void*);
void liberarSimbolo(void*);

int Variable(char);
int Operador(char);
int Abre(char);
int Cierra(char);
int coinciden(char, char);
int precedencia(char);

void quitarEspacios(char *origen, char *destino);
int validarExpresion(char *expresion);
void infixAPostfix(char *infix, char *postfix);
Nodoa *postfixAArbol(char *postfix, size_t *cant);

void capturarVariables(Nodoa *raiz, float *valores, int *capturado);
float evaluarArbol(Nodoa *raiz, float *valores, int *error);

int main(void)
{
	char entrada[MAX_EXP];
	char limpia[MAX_EXP];
	char expresion[MAX_EXP] = "";
	char postfix[MAX_EXP];
	float valores[256];
	int capturado[256];
	float resultado;
	int error;
	int i;
	int opc = -1;

	Arbol arbol = {0};

	do {
		printf("\nEXPRESION: %s\n\n", expresion);
		printf("[0] CAPTURAR EXPRESION\n");
		printf("[1] IMPRIMIR ARBOL DE EXPRESION\n");
		printf("[2] EVALUAR EXPRESION\n");
		printf("[3] TERMINAR PROGRAMA\n");
		if (!inputEntero("Seleccion: ", &opc))
			opc = -1;

		switch (opc) {
			case 0:
				if (!inputCadena("Expresion: ", entrada, MAX_EXP))
				{
					printf("No se pudo leer la expresion\n");
					break;
				}
				quitarEspacios(entrada, limpia);
				if (!validarExpresion(limpia))
				{
					printf("Expresion no valida, regresando al menu\n");
					break;
				}
				liberarArbol(&arbol, liberarSimbolo);
				infixAPostfix(limpia, postfix);
				arbol.raiz = postfixAArbol(postfix, &arbol.cant);
				strcpy(expresion, limpia);
				printf("Expresion valida\n");
				printf("Postfix: %s\n", postfix);
				break;

			case 1:
				if (!arbol.raiz)
				{
					printf("No hay una expresion valida capturada\n");
					break;
				}
				printf("\nArbol de expresion (%d nodos, altura %d):\n",
					(int)arbol.cant, (int)altura(arbol));
				imprimirArbol(arbol, imprimirSimbolo);
				printf("\n");
				break;

			case 2:
				if (!arbol.raiz)
				{
					printf("No hay una expresion valida capturada\n");
					break;
				}
				for (i = 0; i < 256; i++)
					capturado[i] = 0;
				printf("\nCaptura de variables (ENORDEN):\n");
				capturarVariables(arbol.raiz, valores, capturado);

				error = 0;
				resultado = evaluarArbol(arbol.raiz, valores, &error);
				if (error || isnan(resultado) || isinf(resultado))
					printf("\nNo se puede evaluar: division entre cero o resultado indefinido\n");
				else
					printf("\nResultado = %.2f\n", resultado);
				break;

			case 3:
				printf("\nLiberando memoria en POSTORDEN\n");
				liberarArbol(&arbol, liberarSimbolo);
				printf("\nMemoria liberada\nBye bye\n");
				break;

			default:
				printf("Opcion no valida.\n");
		}
	} while (opc != 3);

	return 0;
}

char *crearSimbolo(char simbolo)
{
	char *dato = calloc(1, sizeof(char));
	*dato = simbolo;
	return dato;
}

void imprimirSimbolo(void *dato)
{
	printf("%c", *(char*)dato);
}

void liberarSimbolo(void *dato)
{
	printf(" %c", *(char*)dato);
	free(dato);
}

int Variable(char c)
{
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int Operador(char c)
{
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int Abre(char c)
{
	return c == '(' || c == '{' || c == '[';
}

int Cierra(char c)
{
	return c == ')' || c == '}' || c == ']';
}

int coinciden(char abre, char cierra)
{
	return (abre == '(' && cierra == ')') || (abre == '{' && cierra == '}') || (abre == '[' && cierra == ']');
}

int precedencia(char operador)
{
	switch (operador) {
		case '^':
			return 3;
		case '*':
		case '/':
			return 2;
		case '+':
		case '-':
			return 1;
	}
	return 0;
}

void quitarEspacios(char *origen, char *destino)
{
	int i, j = 0;

	for (i = 0; origen[i] != '\0'; i++)
		if (origen[i] != ' ')
			destino[j++] = origen[i];
	destino[j] = '\0';
}

int validarExpresion(char *expresion)
{
	Pila pila = inicializarPila(-1);
	char previo = 'I';
	char *tope;
	int i;
	int valida = 1;

	if (expresion[0] == '\0')
	{
		printf("La expresion esta vacia.\n");
		return 0;
	}

	for (i = 0; expresion[i] != '\0' && valida; i++)
	{
		char c = expresion[i];

		if (Variable(c))
		{
			if (previo == 'O' || previo == 'C')
			{
				printf("Falta un operador antes de '%c' (posicion %d)\n", c, i + 1);
				valida = 0;
			}
			previo = 'O';
		}
		else if (Operador(c))
		{
			if (previo != 'O' && previo != 'C')
			{
				printf("El operador '%c' (posicion %d) no tiene operando izquierdo\n", c, i + 1);
				valida = 0;
			}
			previo = 'P';
		}
		else if (Abre(c))
		{
			if (previo == 'O' || previo == 'C')
			{
				printf("Falta un operador antes de '%c' (posicion %d)\n", c, i + 1);
				valida = 0;
			}
			else
				push(&pila, &expresion[i]);
			previo = 'A';
		}
		else if (Cierra(c))
		{
			if (previo == 'P')
			{
				printf("El operador antes de '%c' (posicion %d) no tiene operando derecho\n", c, i + 1);
				valida = 0;
			}
			else if (previo == 'A')
			{
				printf("Hay parentesis vacios antes de la posicion %d\n", i + 1);
				valida = 0;
			}
			else
			{
				tope = pop(&pila);
				if (!tope)
				{
					printf("El '%c' (posicion %d) no tiene apertura\n", c, i + 1);
					valida = 0;
				}
				else if (!coinciden(*tope, c))
				{
					printf("El '%c' (posicion %d) no cierra a '%c'\n", c, i + 1, *tope);
					valida = 0;
				}
			}
			previo = 'C';
		}
		else
		{
			printf("Caracter no valido '%c' (posicion %d)\n", c, i + 1);
			valida = 0;
		}
	}

	if (valida && previo == 'P')
	{
		printf("La expresion termina en operador, falta el operando derecho\n");
		valida = 0;
	}
	if (valida && !pilaVacia(pila))
	{
		printf("Hay parentesis sin cerrar\n");
		valida = 0;
	}

	eliminarPila(&pila, NULL);
	return valida;
}

void infixAPostfix(char *infix, char *postfix)
{
	Pila pila = inicializarPila(-1);
	char *tope;
	int i, j = 0;

	for (i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];

		if (Variable(c))
			postfix[j++] = c;
		else if (Operador(c))
		{
			tope = peek(pila);
			while (tope && !Abre(*tope) && precedencia(*tope) >= precedencia(c))
			{
				postfix[j++] = *tope;
				pop(&pila);
				tope = peek(pila);
			}
			push(&pila, &infix[i]);
		}
		else if (Abre(c))
			push(&pila, &infix[i]);
		else
		{
			tope = pop(&pila);
			while (tope && !Abre(*tope))
			{
				postfix[j++] = *tope;
				tope = pop(&pila);
			}
		}
	}

	while (!pilaVacia(pila))
	{
		tope = pop(&pila);
		postfix[j++] = *tope;
	}
	postfix[j] = '\0';
}

Nodoa *postfixAArbol(char *postfix, size_t *cant)
{
	Pila pila = inicializarPila(-1);
	Nodoa *nodo;
	Nodoa *raiz;
	int i;

	*cant = 0;
	for (i = 0; postfix[i] != '\0'; i++)
	{
		nodo = crearNodoa(crearSimbolo(postfix[i]));
		(*cant)++;
		if (Operador(postfix[i]))
		{
			nodo->dch = pop(&pila);
			nodo->izq = pop(&pila);
		}
		push(&pila, nodo);
	}
	raiz = pop(&pila);
	return raiz;
}

void capturarVariables(Nodoa *raiz, float *valores, int *capturado)
{
	char simbolo;

	if (!raiz)
		return;
	capturarVariables(raiz->izq, valores, capturado);

	simbolo = *(char*)raiz->dato;
	if (Variable(simbolo) && !capturado[(unsigned char)simbolo])
	{
		printf("%c", simbolo);
		while (!inputFloat(" = ", &valores[(unsigned char)simbolo]))
		{
			printf("Valor no valido\n");
			printf("%c", simbolo);
		}
		capturado[(unsigned char)simbolo] = 1;
	}

	capturarVariables(raiz->dch, valores, capturado);
}

float evaluarArbol(Nodoa *raiz, float *valores, int *error)
{
	float izq, dch;
	char simbolo;

	if (!raiz)
		return 0;
	simbolo = *(char*)raiz->dato;
	if (!Operador(simbolo))
		return valores[(unsigned char)simbolo];

	izq = evaluarArbol(raiz->izq, valores, error);
	dch = evaluarArbol(raiz->dch, valores, error);

	switch (simbolo) {
		case '+':
			return izq + dch;
		case '-':
			return izq - dch;
		case '*':
			return izq * dch;
		case '/':
			if (dch == 0)
			{
				*error = 1;
				return 0;
			}
			return izq / dch;
		case '^':
			return powf(izq, dch);
	}
	return 0;
}