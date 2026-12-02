//mingw32-make -C src\practica5 rebuild
//Este comando funciona para compilar todas las carpeta
//mingw32-make -C src\practica5 run
//Correr programa

#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

int *crearEntero(int);
void *copiarEntero(void*);
void imprimir(void*);
void liberarEntero(void*);
int compararEnteros(void*, void*);
void insertarDato(Arbol *arbol);
void eliminarDato(Arbol *arbol);
void equilibrar(Arbol *origen);
void mostrarArbol(char *titulo, Arbol arbol);

int main(void)
{
	int datos[] = {6, 2, 8, 4, 3, 5, 1, 9, 7};
	int i;

	Arbol arbolA = {0};    

	arbolA.comparar = compararEnteros;
	arbolA.orden = ASCENDENTE;

	for (i = 0; i < 9; i++)
		insertarArbolO(&arbolA, crearEntero(datos[i]));

	int opc = 0;

	do {
		printf("\n--- MENU ARBOL ---\n");
		printf("1. Insertar en Arbol\n");
		printf("2. Eliminar dato en Arbol\n");
		printf("3. Equilibrar el Arbol\n");
		printf("4. Mostrar Arboles\n");
		printf("5. Flip arbol\n");
		printf("6. Terminar programa\n");
		printf("Seleccion: ");
		if (scanf("%d", &opc) != 1)
			opc = 0;
		clear_buffer();

		switch (opc) {
			case 1:
				insertarDato(&arbolA);
				break;
			case 2:
				eliminarDato(&arbolA);
				break;
			case 3:
				equilibrar(&arbolA);
				break;
			case 4:
				mostrarArbol("Arbol A", arbolA);
				break;

			case 5:
				flipArbol(&arbolA);
				mostrarArbol("Arbol A", arbolA);
				break;

			case 6:
				printf("\nLiberando memoria en POSTORDEN\n");
				printf("Arbol A:");
				liberarArbol(&arbolA, liberarEntero);
				printf("\nMemoria liberada. Adios.\n");
				break;

			default:
				printf("Opcion no valida.\n");
		}
	} while (opc != 6);

	return 0;
}

void insertarDato(Arbol *arbol)
{
	int numero;
	int *nuevo;

	if (!inputEntero("Valor a insertar: ", &numero))
	{
		printf("Valor no valido.\n");
		return;
	}
	nuevo = crearEntero(numero);
	if (buscarArbol(arbol, nuevo))
	{
		printf("El dato %d ya existe en el arbol.\n", numero);
		free(nuevo);
	}
	else
	{
		insertarArbolO(arbol, nuevo);
		printf("Dato %d insertado.\n", numero);
	}
}

void eliminarDato(Arbol *arbol)
{
	int numero;
	int *buscado, *eliminado;

	if (!inputEntero("Valor a eliminar: ", &numero))
	{
		printf("Valor no valido.\n");
		return;
	}
	buscado = crearEntero(numero);
	eliminado = eliminarArbol(arbol, buscado);
	if (eliminado)
	{
		printf("Dato %d eliminado.\n", *eliminado);
		free(eliminado);
	}
	else
		printf("El dato %d no existe en el arbol.\n", numero);
	free(buscado);
}

void equilibrar(Arbol *origen)
{
	int hi, hd, fe;
	Arbol aux = *origen;

	if (!origen->raiz)
	{
		printf("El arbol esta vacio.\n");
		return;
	}

	aux.raiz = origen->raiz->izq;
	hi = (int)altura(aux);
	aux.raiz = origen->raiz->dch;
	hd = (int)altura(aux);
	fe = factorEquilibrio(*origen);
	printf("Hd = %d, Hi = %d, B = Hd - Hi = %d\n", hd, hi, fe);

	if (fe >= -1 && fe <= 1)
		printf("El arbol ya esta balanceado.\n");
	else
	{
		equilibrarArbol(origen);
		printf("\nArbol equilibrado, B = %d\n", factorEquilibrio(*origen));
	}
}

void mostrarArbol(char *titulo, Arbol arbol)
{
	printf("\n%s (%d datos, altura %d):\n", titulo, (int)arbol.cant, (int)altura(arbol));
	if (arbol.raiz)
		imprimirArbol(arbol, imprimir);
	else
		printf(" (vacio)");
	printf("\n");
}

int *crearEntero(int num)
{
	int *dato = calloc(1, sizeof(int));
	*dato = num;
	return dato;
}

void *copiarEntero(void *dato)
{
	return crearEntero(*(int*)dato);
}

void imprimir(void *dato)
{
	printf("%d", *(int*)dato);
}

void liberarEntero(void *dato)
{
	printf(" %d", *(int*)dato);
	free(dato);
}

int compararEnteros(void *a, void *b)
{
	return *(int*)a - *(int*)b;
}