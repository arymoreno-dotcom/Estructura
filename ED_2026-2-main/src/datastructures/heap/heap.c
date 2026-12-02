#include "heap.h"

static int MayorPrioridad(Heap *heap,void *a,void *b)
{
	return heap->comparar(a,b) == (int)heap->type;
}

void heapifyArriba(Heap *heap,size_t hijo)
{
	while(hijo > 0)
	{
		size_t padre = (hijo-1)/2;
		if(MayorPrioridad(heap,heap->datos[hijo],heap->datos[padre]) )
		{
			void *aux = heap->datos[padre];
			heap->datos[padre] = heap->datos[hijo];
			heap->datos[hijo] = aux;
			hijo = padre;
		}
		else
			break;
	}
}

void heapifyAbajo(Heap *heap,size_t padre)
{
	int continuar = TRUE;
	while(continuar)
	{
		size_t mayor = padre;
		size_t izq = 2*padre+1;
		size_t dch = 2*padre+2;
		if( izq < heap->cant && MayorPrioridad(heap,heap->datos[izq],heap->datos[mayor]) )
			mayor = izq;
		if( dch < heap->cant && MayorPrioridad(heap,heap->datos[dch],heap->datos[mayor]) )
			mayor = dch;
		if( mayor != padre )
		{
			void *aux = heap->datos[padre];
			heap->datos[padre] = heap->datos[mayor];
			heap->datos[mayor] = aux;
			padre = mayor;
		}
		else
			continuar = FALSE;
	}
}

void insertarHeap(Heap *heap,void *dato)
{
	if( heap->cant!= 0)
	{
		//Agregar
		void **aux = NULL;
		while(!aux)
		{
			aux = realloc(heap->datos, (heap->cant+1)*sizeof(void*));
		}
		heap->datos = aux;
	}
	else
	{
		//Crear
		heap->datos = calloc(1,sizeof(void*));
	}
	heap->datos[ heap->cant++] = dato;
	//HEAPIFY
	heapifyArriba(heap,heap->cant-1);
}

void* eliminarHeapIndice(Heap *heap,size_t indice)
{
	void *dato = NULL;
	if(indice < heap->cant)
	{
		dato = heap->datos[indice];
		heap->datos[indice] = heap->datos[--heap->cant];
		if(heap->cant == 0)
		{
			free(heap->datos);
			heap->datos = NULL;
		}
		else
		{
			heap->datos = realloc(heap->datos, (heap->cant)*sizeof(void*));
			//HEAPIFY
			if(indice < heap->cant)
			{
				heapifyArriba(heap,indice);
				heapifyAbajo(heap,indice);
			}
		}
	}
	return dato;
}

void* removerHeap(Heap *heap)
{
	return eliminarHeapIndice(heap,0);
}

void imprimirHeap(Heap *heap,fn_imprimir imprimir)
{
	printf("\n HEAP:");
	for(size_t i=0;i< heap->cant ; i++)
	{
		printf(" ");
		imprimir(heap->datos[i]);
	}
}

void imprimirHeapArbol(Heap *heap,fn_imprimir imprimir)
{
	Arbol arbol = {NULL,0,heap->comparar,imprimir,NINGUNO};
	Nodoa **nodos;
	if(!heap->cant)
		return;
	nodos = calloc(heap->cant,sizeof(Nodoa*));
	for(size_t i=0;i<heap->cant;i++)
		nodos[i] = crearNodoa(heap->datos[i]);
	for(size_t i=0;i<heap->cant;i++)
	{
		if(2*i+1 < heap->cant)
			nodos[i]->izq = nodos[2*i+1];
		if(2*i+2 < heap->cant)
			nodos[i]->dch = nodos[2*i+2];
	}
	arbol.raiz = nodos[0];
	arbol.cant = heap->cant;
	imprimirArbol(arbol,imprimir);
	liberarArbol(&arbol,NULL); //solo libera los nodos, los datos se conservan
	free(nodos);
}

void heapmax(Heap *heap)
{
	if(heap->cant < 2)
		return;
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(size_t i=0;i<heap->cant/2;i++)
	{
		arrNum[i]=i;
		push(&pila,&arrNum[i]);
	}
	
	while(!pilaVacia(pila))
	{
		int padre = *(int*)pop(&pila);
		int mayor = padre;
		int izq = 2*padre+1;
		int dch = 2*padre+2;
		if( dch < (int)heap->cant && heap->comparar(heap->datos[dch],heap->datos[mayor]) == heap->type)
			mayor = dch;
		if( heap->comparar(heap->datos[izq],heap->datos[mayor]) == heap->type)
			mayor = izq;
		if( mayor!=padre)
		{
			void *aux = heap->datos[padre];
			heap->datos[padre] =  heap->datos[mayor];
			heap->datos[mayor] =  aux;
			if(mayor<(int)heap->cant/2)
				push(&pila,&arrNum[mayor]);
		}
	}
	free(arrNum);
}

void TipoHeap(Heap *heap)
{
	if(heap->type == HEAPMIN)
		heap->type = HEAPMAX;
	else
		heap->type = HEAPMIN;
	heapmax(heap); //reorganiza todo el heap con el nuevo tipo
}

void liberarHeap(Heap *heap,fn_free liberar)
{
	if(liberar)
	{
		for(size_t i=0;i<heap->cant;i++)
			liberar(heap->datos[i]);
	}
	free(heap->datos);
	heap->datos = NULL;
	heap->cant = 0;
}