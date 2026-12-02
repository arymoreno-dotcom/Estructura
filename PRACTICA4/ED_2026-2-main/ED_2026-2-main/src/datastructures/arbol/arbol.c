//arbol.c

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>

size_t altura(Arbol);
{
	size_t hd,hi;
	Arbol arbol_izq, arbol_dch;
	
	if(!arbol.raiz)
		return 0;

	if(!arbol.raiz->izq && !arbol.raiz->der)
		return 1;

	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->dch;
	hi = altura(arbol_izq);
	hd = altura(arbol_dch);
}

size_t alturaI(Arbol arbol)
{
    if (!arbol.raiz) {
        return 0;
    }

    Pila pila = inicializarPila(-1);
    Nodoa *act = arbol.raiz;
    Nodoa *ultimo = NULL;
    size_t max = 0;

    while (act != NULL || !pilaVacia(pila)) 
    {
        if (act != NULL) 
	{
            	push(&pila, act);

        	if (pila.cant > max) 
		{
                	max = pila.cant;
        	}
            	act = act->izq;
        } 
	else 
	{
            Nodoa *tope = (Nodoa *) peek(pila);

                if (tope->dch != NULL && ultimo != tope->dch) 
		{
                	act = tope->dch;
           	} 
		else 
		{
                	ultimo = (Nodoa *) pop(&pila);
            	}
        }
    }

    return max;
}