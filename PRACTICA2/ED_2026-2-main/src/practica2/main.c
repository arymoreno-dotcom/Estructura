//printf("\n ");
//mingw32-make -C src\practica2 rebuild
//Este comando funciona para compilar todas las carpeta
//mingw32-make -C src\practica2 run
//Correr programa

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <ListaD.h>
#include "Cancion.h"

//Muestra la linea de encabezado: Anterior <<-- Actual -->> Siguiente
void mostrarEncabezado(Nodod *actual)
{
	char *ant = "Ninguna";
	char *act  = "Ninguna";
	char *sig = "Ninguna";

	if(actual)
	{
		act = ((Cancion*)actual->dato)->nombre;
		if(actual->ant)
			ant = ((Cancion*)actual->ant->dato)->nombre;
		if(actual->sig)
			sig = ((Cancion*)actual->sig->dato)->nombre;
	}
	printf("\n\r %s <<-- %s -->> %s",ant,act,sig);
}

//Muestra la lista de reproduccion con su indice y marca cual es la actual
void imprimirListaConIndice(ListaD lista,Nodod *actual)
{
	if(!lista.inicio)
	{
		printf("\n Lista de reproduccion vacia.");
		return;
	}
	Nodod *aux = lista.inicio;
	int i = 0;
	do
	{
		printf("\n[%d]%s",i,(aux==actual)?" (actual) ":"          ");
		imprimirCancion(aux->dato);
		aux = aux->sig;
		i++;
	}while(aux && aux != lista.inicio);
}

int main(void)
{
    	int option,corre_programa;  
	Canciones canciones = cargarCanciones();
	ListaD reproduccion = inicializarListaD();
	Nodod *actual = NULL;
	int bucle = 0;
	corre_programa=1;

    while(corre_programa)
    {
        printf("\n\r");
        mostrarEncabezado(actual);
        printf("\n\r");
        printf("\n\r [0] BUCLE");
        printf("\n\r [1] ANTERIOR");
        printf("\n\r [2] SIGUIENTE");
        printf("\n\r [3] AGREGAR CANCION");
        printf("\n\r [4] MOSTRAR LISTA DE REPRODUCCION");
        printf("\n\r [5] QUITAR CANCION");
        printf("\n\r [6] REINICIAR REPRODUCCION");
        printf("\n\r [7] TERMINAR PROGRAMA");

        printf("\n\r Escoge opcion: ");
        scanf("%d",&option);
		clear_buffer();
		switch(option)
        {
        case 0:
                bucle = !bucle;
                aplicarCircularD(&reproduccion,bucle);
                printf("\n Bucle de reproduccion: %s",bucle?"ACTIVADO":"DESACTIVADO");
                break;
        case 1:
                if(actual && actual->ant)
                        actual = actual->ant;
                else
                        printf("\n No hay cancion anterior.");
                break;
        case 2:
                if(actual && actual->sig)
                        actual = actual->sig;
                else
                        printf("\n No hay cancion siguiente.");
                break;
        case 3:
				imprimirCanciones(canciones);
                {
                    int numCan,pos;
                    inputEntero("\n\r Selecciona el numero de cancion a agregar: ",&numCan);
                    if(numCan < 0 || numCan >= (int)canciones.cant)
                    {
                        printf("\n Opcion invalida.");
                        break;
                    }
                    printf("\n Lista de reproduccion actual:");
                    imprimirListaConIndice(reproduccion,actual);
                    if(reproduccion.cant == 0)
                        pos = 0;
                    else
                    {
                        inputEntero("\n\r En que posicion agregarla? (0 a inicio, N al final): ",&pos);
                        if(pos < 0)
                            pos = 0;
                        else if(pos > (int)reproduccion.cant)
                            pos = reproduccion.cant;
                    }
                    insertarEnPosicionD(&reproduccion,&canciones.cancion[numCan],pos);
                    aplicarCircularD(&reproduccion,bucle);
                    if(!actual)
                        actual = reproduccion.inicio;
                    printf("\n Cancion agregada a la lista de reproduccion.");
                }
                break;
        case 4:
                printf("\n Lista de reproduccion:");
                imprimirListaConIndice(reproduccion,actual);
                break;
        case 5:
                if(reproduccion.cant == 0)
                {
                    printf("\n Lista de reproduccion vacia.");
                    break;
                }
                {
                    int numQuitar;
                    imprimirListaConIndice(reproduccion,actual);
                    inputEntero("\n\r Selecciona el numero de cancion a quitar: ",&numQuitar);
                    Nodod *Remover = buscarNodoEnPosicionD(reproduccion,numQuitar);
                    if(!Remover)
                    {
                        printf("\n Opcion invalida.");
                        break;
                    }
                    int antActual = (Remover == actual);
                    Nodod *siguiente = Remover->sig;
                    if(siguiente == Remover) siguiente = NULL;
                    Nodod *anterior = Remover->ant;
                    if(anterior == Remover) anterior = NULL;

                    eliminarNodoD(&reproduccion,Remover);

                    if(antActual)
                    {
                        if(!reproduccion.inicio)
                            actual = NULL;
                        else if(siguiente)
                            actual = siguiente;
                        else
                            actual = anterior;
                    }
                    printf("\n Cancion eliminada de la lista de reproduccion.");
                }
                break;
        case 6:
                actual = reproduccion.inicio;
                if(actual)
                        printf("\n Reproduccion reiniciada al inicio de la lista.");
                else
                        printf("\n La lista de reproduccion esta vacia.");
                break;
        case 7:
                corre_programa=0;
                break;
        default:
                break;
        }
		printf("\n\nENTER PARA CONTINUAR...");
		clear_buffer();
    }
    eliminarListaD(&reproduccion,NULL); 
    printf("\n FIN DE PROGRAMA \n\r");
    return 0;
}