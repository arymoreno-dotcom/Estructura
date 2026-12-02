#include "ListaD.h"

ListaD inicializarListaD(void)
{
	return (ListaD){.inicio=NULL,.fin=NULL,.cant=0,.orden=NINGUNO,.comparar=NULL};
}
void insertarOrdenadoD(ListaD *lista,void *dato)
{
	if(!lista->inicio || lista->comparar(dato,lista->inicio->dato) < 0)
		insertarInicioD(lista,dato);
	else if( lista->comparar(dato,lista->fin->dato) > 0)
		insertarFinalD(lista,dato);
	else
	{
		Nodod *nuevo = crearNodod(dato);
		Nodod *q = lista->inicio;
		Nodod *p = q->sig;
		while( lista->comparar(dato,p->dato) > 0) 
		{
			q = p;
			p = p->sig;
		}
		q->sig = nuevo;
		nuevo->ant = q;
		nuevo->sig = p;
		p->ant = nuevo;
		lista->cant++;
	}	
}

void imprimirListaIFD(ListaD lista,fn_imprimir imprimir)
{
	if(!lista.inicio) return;
	Nodod *aux = lista.inicio;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->sig;
	}while( aux && aux!= lista.inicio);
}
void imprimirListaFID(ListaD lista,fn_imprimir imprimir)
{
	if(!lista.inicio) return;
	Nodod *aux = lista.fin;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->ant;
	}while( aux && aux!= lista.fin);
}





void eliminarListaD(ListaD *lista,fn_free liberar)
{
	if(!lista->inicio) return;
	Nodod *primero = lista->inicio;
	Nodod *aux = primero;
	do
	{
		Nodod *siguiente = aux->sig;
		if(liberar)
			liberar(aux->dato);
		free(aux);
		aux = siguiente;
	}while(aux && aux != primero);
	lista->inicio = NULL;
	lista->fin = NULL;
	lista->cant = 0;
}

void insertarInicioD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->sig = lista->inicio;
		lista->inicio->ant = nuevo;
		lista->inicio = nuevo;
	}
	lista->cant++;
}

void insertarFinalD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->ant = lista->fin;
		lista->fin->sig = nuevo;
		lista->fin = nuevo;
	}
	lista->cant++;
	
}
void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar)
{
	if(!lista->inicio) return;
	Nodod *primero = lista->inicio;
	Nodod *aux = primero;
	do
	{
		if(comparar(aux->dato,dato) == 0)
		{
			eliminarNodoD(lista,aux);
			return;
		}
		aux = aux->sig;
	}while(aux && aux != primero);
}
int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio) return -1;
	Nodod *primero = lista.inicio;
	Nodod *aux = primero;
	int indice = 0;
	do
	{
		if(comparar(aux->dato,dato) == 0)
			return indice;
		aux = aux->sig;
		indice++;
	}while(aux && aux != primero);
	return -1;
}
void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden)
{
	if(!lista->inicio || lista->cant < 2 || orden == NINGUNO) return;
	int huboIntercambio;
	do
	{
		huboIntercambio = 0;
		Nodod *aux = lista->inicio;
		while(aux->sig && aux->sig != lista->inicio)
		{
			int cmp = comparar(aux->dato,aux->sig->dato);
			if( (orden == ASCENDENTE && cmp > 0) || (orden == DESCENDENTE && cmp < 0) )
			{
				swapNodod(aux,aux->sig);
				huboIntercambio = 1;
			}
			aux = aux->sig;
		}
	}while(huboIntercambio);
	lista->orden = orden;
	lista->comparar = comparar;
}

void insertarEnPosicionD(ListaD *lista,void *dato,int pos)
{
	if(pos <= 0 || !lista->inicio)
	{
		insertarInicioD(lista,dato);
		return;
	}
	if(pos >= (int)lista->cant)
	{
		insertarFinalD(lista,dato);
		return;
	}
	Nodod *nuevo = crearNodod(dato);
	Nodod *actual = lista->inicio;
	for(int i = 0; i < pos; i++)
		actual = actual->sig;
	Nodod *anterior = actual->ant;
	anterior->sig = nuevo;
	nuevo->ant = anterior;
	nuevo->sig = actual;
	actual->ant = nuevo;
	lista->cant++;
}

Nodod* buscarNodoEnPosicionD(ListaD lista,int pos)
{
	if(pos < 0 || pos >= (int)lista.cant || !lista.inicio)
		return NULL;
	Nodod *actual = lista.inicio;
	for(int i = 0; i < pos; i++)
		actual = actual->sig;
	return actual;
}

void eliminarNodoD(ListaD *lista,Nodod *nodo)
{
	if(!nodo || !lista->inicio) return;
	if(nodo->ant)
		nodo->ant->sig = nodo->sig;
	if(nodo->sig)
		nodo->sig->ant = nodo->ant;
	if(nodo == lista->inicio)
		lista->inicio = (nodo->sig != nodo) ? nodo->sig : NULL;
	if(nodo == lista->fin)
		lista->fin = (nodo->ant != nodo) ? nodo->ant : NULL;
	free(nodo);
	lista->cant--;
}

void aplicarCircularD(ListaD *lista,int bucle)
{
	if(!lista->inicio) return;
	if(bucle)
	{
		lista->fin->sig = lista->inicio;
		lista->inicio->ant = lista->fin;
	}
	else
	{
		lista->fin->sig = NULL;
		lista->inicio->ant = NULL;
	}
}