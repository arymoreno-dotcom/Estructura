//printf("\n ");
//mingw32-make -C src\practica4 rebuild
//Este comando funciona para compilar todas las carpeta
//mingw32-make -C src\practica4 run
//Correr programa


#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <iostring.h>
#include "Laberinto.h"

Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino);

int main(void)
{
    Laberinto lab = crear_laberinto();
	//Movimientos mov;
	Coordenada origen = {1,1}; 
	Coordenada destino = {25,24};
	unsigned int nuevasCoor = 0;	
	inputEnteroSinSigno("\n Nuevas coordenadas? (1:SI 0:NO) : ",&nuevasCoor);
	if(nuevasCoor)
	{
		inputEntero("\n Captura Origen X: ",&origen.x);
		inputEntero(" Captura Origen Y: ",&origen.y);
		inputEntero("\n Captura Destino X: ",&destino.x);
		inputEntero(" Captura Destino Y: ",&destino.y);
	}
	setOrigen(lab,origen);
	setDestino(lab,destino);	
	
	Pila *pila = resolverLab(lab,origen,destino);
	
	
	
	
	imprimirLab(lab);
	liberarLaberinto(lab);
	eliminarPila(pila,free);
	free(pila);
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}


Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino)
{
	Pila *pila = crearPila();
	*pila = inicializarPila(-1);
	Coordenada *punto;
	int encontrado = 0;
	punto = crearCoordenada(origen.x,origen.y);
	push(pila,punto);
	lab[destino.x][destino.y] = '*';

	while( !pilaVacia(*pila))
	{
		Coordenada *actual = (Coordenada*)peek(*pila);

		//SE ENCONTRO EL DESTINO
		if( compararCoordenada(actual,&destino) )
		{
			encontrado = 1;
			break;
		}

		Movimientos mov = movimientosPosibles(lab,*actual);

		if( bloqueado(mov) )
		{
			if(lab[actual->x][actual->y]=='*')
			{	
				lab[actual->x][actual->y]='o';
			}
			free(pop(pila));
		}
		else
		{
			if(lab[actual->x][actual->y]=='*')
				lab[actual->x][actual->y]='.';

			Coordenada *siguiente = NULL;
			if(mov.right)
				siguiente = crearCoordenada(actual->x,actual->y+1);
			else if(mov.left)
				siguiente = crearCoordenada(actual->x,actual->y-1);
			else if(mov.down)
				siguiente = crearCoordenada(actual->x+1,actual->y);
			else if(mov.up)
				siguiente = crearCoordenada(actual->x-1,actual->y);

			push(pila,siguiente);
		}
	}

	lab[destino.x][destino.y] = 'B';

	if(encontrado)
	{
		printf("\n\n Camino encontrado, %d pasos:\n",(int)pila->cant);
		imprimirPila(*pila,imprimirCoordenada);
	}
	else
		printf("\n\n No existe un camino entre el origen y el destino.\n");

	return pila;
}