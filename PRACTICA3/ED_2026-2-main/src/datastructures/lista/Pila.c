#include "Pila.h"

Pila *crearPila(void)
{
	Pila *nueva = malloc(sizeof(Pila));
	if(nueva)
		*nueva = inicializarPila(0);
	return nueva;
}

Pila inicializarPila(int limite)
{
	Pila pila;
	pila.cima = NULL;
	pila.cant = 0;
	pila.limite = (limite > 0) ? (size_t)limite : 0;
	return pila;
}

int pilaVacia(Pila pila)
{
	return pila.cima == NULL;
}

int pilaLlena(Pila pila)
{
	if(pila.limite == 0)
		return 0;
	return pila.cant >= pila.limite;
}

void* peek(Pila pila)
{
	if(pilaVacia(pila))
		return NULL;
	return pila.cima->dato;
}

void push(Pila *pila,void *dato)
{
	if(!pila || pilaLlena(*pila))
		return;

	Nodo *nuevo = crearNodo(dato);
	nuevo->sig = pila->cima;
	pila->cima = nuevo;
	pila->cant++;
}

void pushN(Pila *pila,Nodo* nodo)
{
	if(!pila || !nodo || pilaLlena(*pila))
		return;

	nodo->sig = pila->cima;
	pila->cima = nodo;
	pila->cant++;
}

void* pop(Pila *pila)
{
	if(!pila || pilaVacia(*pila))
		return NULL;

	Nodo *aux = pila->cima;
	void *dato = aux->dato;

	pila->cima = aux->sig;
	free(aux);
	pila->cant--;

	return dato;
}

Nodo* popN(Pila *pila)
{
	if(!pila || pilaVacia(*pila))
		return NULL;

	Nodo *aux = pila->cima;
	pila->cima = aux->sig;
	pila->cant--;

	return aux;
}

void eliminarPila(Pila *pila,void (*liberar)(void*))
{
	if(!pila) return;

	while(!pilaVacia(*pila))
	{
		void *dato = pop(pila);
		if(liberar)
			liberar(dato);
	}
}