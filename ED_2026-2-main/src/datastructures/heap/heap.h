#ifndef HEAP_H
#define HEAP_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>
#include <arbol.h>

typedef enum
{
	HEAPMIN = -1,
	HEAPMAX = 1	
}HeapType;

typedef struct
{
	void **datos;
	size_t cant;
	HeapType type;
	fn_comparar comparar;
}Heap;

void insertarHeap(Heap*,void*);
void* removerHeap(Heap*);
void imprimirHeap(Heap*,fn_imprimir);

void heapmax(Heap *heap);
void heapifyArriba(Heap *heap,size_t hijo);
void heapifyAbajo(Heap *heap,size_t padre);
void* eliminarHeapIndice(Heap *heap,size_t indice);
void TipoHeap(Heap *heap);
void imprimirHeapArbol(Heap *heap,fn_imprimir);
void liberarHeap(Heap *heap,fn_free liberar);

#endif