#include "arbol.h"


size_t altura(Arbol arbol)
{
	Arbol arbol_izq,arbol_dch;
	size_t hd,hi;
	if(!arbol.raiz) 
		return 0;
	if(!arbol.raiz->izq && !arbol.raiz->dch)
		return 1;
	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->dch;
	hi = altura(arbol_izq);
	hd = altura(arbol_dch);
	if( hi>hd )
		return hi + 1;
	else
		return hd + 1;
}


size_t alturaI(Arbol arbol)
{
	size_t max_altura = 0;
	
	if (!arbol.raiz)
		return max_altura;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);

			if (pila.cant > max_altura)
				max_altura = pila.cant;
			
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				ultimo_visitado = pop(&pila);
			}
		}
	}

	return max_altura;
}

void preordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			printf(" ");
			imprimir(actual->dato);
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = pop(&pila);
		}
	}
}


void ordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = pop(&pila);			
			printf(" ");
			imprimir(padre->dato);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = padre;
		}
	}
}



void postordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
			{
				printf(" ");
				imprimir(padre->dato);
				ultimo_visitado = pop(&pila);
			}
		}
	}
}


void preorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir(raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->dch,imprimir);
}

void orden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	orden(raiz->dch,imprimir);	
}


void inverso(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->dch,imprimir);	
	printf(" ");
	imprimir(raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);	
}


void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			//preorden(arbol.raiz,imprimir);
			preordenI(arbol,imprimir);
			break;
		case ORDEN: 
			//orden(arbol.raiz,imprimir);
			ordenI(arbol,imprimir);
			break;
		case INVERSO: 
			inverso(arbol.raiz,imprimir);
			break;
		case POSTORDEN: 
			//postorden(arbol.raiz,imprimir);			
			postordenI(arbol,imprimir);
			break;
	}
}




void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir)
{
    int i;
    if (nodo != NULL)
        {
        printf(" ");
		imprimir(nodo->dato);
        if(nodo->dch)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____R ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->dch, nivel + 1,imprimir);
        }
        if(nodo->izq)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                printf(" |      ");
                //printf(" |      ");
            }
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____L ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->izq, nivel + 1,imprimir);
        }
    }
}

void imprimirArbol(Arbol arbol,fn_imprimir imprimir)
{
	imprimir_arbol(arbol.raiz,0,imprimir);
}

void insertarArbolO(Arbol *arbol, void *dato)
{
	Pila pila = inicializarPila(-1);
	Nodoa *nuevo = crearNodoa(dato);
	Nodoa *act = arbol->raiz;
	Nodoa *padre;
	int resultado = 0;

	if (!nuevo)
		return;

	arbol->cant++;

	while (act)
	{
		push(&pila, act);

		resultado = arbol->comparar(dato, act->dato);
		if (arbol->orden == DESCENDENTE)
			resultado = -resultado;

		if (resultado < 0)
			act = act->izq;
		else
			act = act->dch;
	}

	if (pilaVacia(pila))
	{
		arbol->raiz = nuevo;
	}
	else
	{
		padre = peek(pila);
		if (resultado < 0)
			padre->izq = nuevo;
		else
			padre->dch = nuevo;
	}

	eliminarPila(&pila, NULL);
}

void flipArbol(Arbol *arbol)
{
	Arbol arbol_izq, arbol_dch;
	Nodoa *aux;

	if (!arbol->raiz)
		return;

	aux = arbol->raiz->izq;
	arbol->raiz->izq = arbol->raiz->dch;
	arbol->raiz->dch = aux;

	arbol_izq = *arbol;
	arbol_izq.raiz = arbol->raiz->izq;
	flipArbol(&arbol_izq);

	arbol_dch = *arbol;
	arbol_dch.raiz = arbol->raiz->dch;
	flipArbol(&arbol_dch);

	if (arbol->orden == DESCENDENTE)
		arbol->orden = ASCENDENTE;
	else
		arbol->orden = DESCENDENTE;
}

void* buscarArbol(Arbol *arbol, void *dato)
{
	Pila pila = inicializarPila(-1);
	Nodoa *act = arbol->raiz;
	void *encontrado = NULL;
	int resultado;

	while (act)
	{
		push(&pila, act);

		resultado = arbol->comparar(dato, act->dato);
		if (arbol->orden == DESCENDENTE)
			resultado = -resultado;

		if (resultado == 0)
		{
			encontrado = ((Nodoa*)peek(pila))->dato;
			break;
		}
		if (resultado < 0)
			act = act->izq;
		else
			act = act->dch;
	}

	eliminarPila(&pila, NULL);
	return encontrado;
}

void* eliminarArbol(Arbol *arbol, void *dato)
{
	Nodoa *actual = arbol->raiz;
	Nodoa *padre = NULL;
	Nodoa *sucesor, *padreSucesor, *hijo;
	void *eliminado;
	int resultado;

	while (actual)
	{
		resultado = arbol->comparar(dato, actual->dato);
		if (arbol->orden == DESCENDENTE)
			resultado = -resultado;

		if (resultado == 0)
			break;

		padre = actual;
		if (resultado < 0)
			actual = actual->izq;
		else
			actual = actual->dch;
	}

	if (!actual)
		return NULL;

	eliminado = actual->dato;

	if (actual->izq && actual->dch)
	{
		padreSucesor = actual;
		sucesor = actual->dch;
		while (sucesor->izq)
		{
			padreSucesor = sucesor;
			sucesor = sucesor->izq;
		}
		actual->dato = sucesor->dato;
		padre = padreSucesor;
		actual = sucesor;
	}

	if (actual->izq)
		hijo = actual->izq;
	else
		hijo = actual->dch;

	if (!padre)
		arbol->raiz = hijo;
	else if (padre->izq == actual)
		padre->izq = hijo;
	else
		padre->dch = hijo;

	free(actual);
	arbol->cant--;
	return eliminado;
}

int factorEquilibrio(Arbol arbol)
{
	Arbol arbol_izq = arbol, arbol_dch = arbol;
	int altura_izq, altura_dch;

	if (!arbol.raiz)
		return 0;

	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->dch;
	altura_izq = (int)altura(arbol_izq);
	altura_dch = (int)altura(arbol_dch);
	return altura_dch - altura_izq;
}

void llenarArreglo(Nodoa *raiz, void **arreglo, size_t *posicion)
{
	if (!raiz)
		return;
	llenarArreglo(raiz->izq, arreglo, posicion);
	arreglo[*posicion] = raiz->dato;
	(*posicion)++;
	llenarArreglo(raiz->dch, arreglo, posicion);
}

void generarRaices(void **ordenados, int inicio, int fin, void **raices, size_t *posicion)
{
	int mitad;

	if (inicio > fin)
		return;
	mitad = (inicio + fin + 1) / 2;
	raices[*posicion] = ordenados[mitad];
	(*posicion)++;
	generarRaices(ordenados, inicio, mitad - 1, raices, posicion);
	generarRaices(ordenados, mitad + 1, fin, raices, posicion);
}

void equilibrarArbol(Arbol *origen)
{
	size_t posicion = 0, total, i;
	void **ordenados, **raices;

	if (!origen->raiz || origen->cant == 0)
		return;

	total = origen->cant;
	ordenados = calloc(total, sizeof(void*));
	raices = calloc(total, sizeof(void*));
	if (!ordenados || !raices)
	{
		free(ordenados);
		free(raices);
		return;
	}

	// 1. datos en orden 
	llenarArreglo(origen->raiz, ordenados, &posicion);

	// 2. orden de insercion para quedar equilibrado 
	posicion = 0;
	generarRaices(ordenados, 0, (int)total - 1, raices, &posicion);

	// 3. libera solo los nodos (liberar = NULL, los datos se conservan) 
	liberarArbol(origen, NULL);

	// 4. reinserta en el mismo arbol 
	for (i = 0; i < total; i++)
		insertarArbolO(origen, raices[i]);

	free(ordenados);
	free(raices);
}

void liberarNodos(Nodoa *raiz, fn_free liberar)
{
	if (!raiz)
		return;
	liberarNodos(raiz->izq, liberar);
	liberarNodos(raiz->dch, liberar);
	if (liberar)
		liberar(raiz->dato);
	free(raiz);
}

void liberarArbol(Arbol *arbol, fn_free liberar)
{
	liberarNodos(arbol->raiz, liberar);
	arbol->raiz = NULL;
	arbol->cant = 0;
}