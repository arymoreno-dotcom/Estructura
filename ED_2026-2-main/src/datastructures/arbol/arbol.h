#ifndef ARBOL_H
#define ARBOL_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>

#define PREORDEN 1
#define ORDEN 2
#define POSTORDEN 3
#define INVERSO 4
#define IZQUIERDA 0
#define DERECHA 1

typedef struct
{
	Nodoa *raiz;
	size_t cant;
	fn_comparar comparar;
	fn_imprimir imprimir;	
	Orden orden;			
}Arbol;

size_t altura(Arbol);
size_t alturaI(Arbol);
void preordenI(Arbol arbol,fn_imprimir imprimir);
void ordenI(Arbol arbol,fn_imprimir imprimir);
void postordenI(Arbol arbol,fn_imprimir imprimir);
void preorden(Nodoa *raiz,void (*imprimir)(void*));
void orden(Nodoa *raiz,void (*imprimir)(void*));
void inverso(Nodoa *raiz,void (*imprimir)(void*));
void postorden(Nodoa *raiz,void (*imprimir)(void*));
void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion);
void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir);
void imprimirArbol(Arbol arbol,fn_imprimir imprimir);
void insertarArbolO(Arbol *arbol, void *dato);
void flipArbol(Arbol *arbol);
void* buscarArbol(Arbol *arbol, void *dato);
void* eliminarArbol(Arbol *arbol, void *dato);
int factorEquilibrio(Arbol arbol);
void llenarArreglo(Nodoa *raiz, void **arreglo, size_t *posicion);
void generarRaices(void **datos_ordenados, int inicio, int fin, void **arreglo_raices, size_t *posicion);
void equilibrarArbol(Arbol *origen);
void liberarNodos(Nodoa *raiz, fn_free liberar);
void liberarArbol(Arbol *arbol, fn_free liberar);

#endif