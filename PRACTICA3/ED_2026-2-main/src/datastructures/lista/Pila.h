#ifndef PILA_H
#define PILA_H

#include <stdlib.h>
#include "Nodo.h"

typedef struct
{
	Nodo *cima;
	size_t cant;
	size_t limite;
}Pila;

Pila *crearPila(void);
Pila inicializarPila(int limite);
int pilaLlena(Pila pila);
int pilaVacia(Pila pila);
void* peek(Pila pila);
void push(Pila *pila,void *dato);
void pushN(Pila *pila,Nodo* nodo);
void* pop(Pila *pila);
Nodo* popN(Pila *pila);
void eliminarPila(Pila *pila,void (*liberar)(void*));

#endif