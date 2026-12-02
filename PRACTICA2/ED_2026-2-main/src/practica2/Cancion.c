#include "Cancion.h"


Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] = 
	{
		(Cancion){"El Triste","Jose Jose",1970}, //0
		(Cancion){"D4C","AC/DC",1976}, //1
		(Cancion){"Made In Heaven","QUEEN",1995},	//2
		(Cancion){"The Wonder of You","Elvis Presley",1970},	//3
		(Cancion){"Do Ya Wanna Taste It","Wig Wam",2010},	//4
		(Cancion){"INVISIBLE","Duran Duran",2021},	//5
		(Cancion){"Like a Prayer","Madonna",1989},	//6
		(Cancion){"Ballin'","Mustard",2019},	//7
		(Cancion){"Color Your Night","Lotus Juice",2024},	//8
		(Cancion){"Ballbreaker","AC/DC",1995},	//9
		(Cancion){"Love Train","The O'Jays",1979},	//10
		(Cancion){"Killer Queen","Queen",1974},	//11
		(Cancion){"Not Like Us","Kendrick Lamar",2024},	//12
		(Cancion){"The Stains of Time","Kit Walters",2013},	//13
		(Cancion){"Du hast","Ramstein",1997}	//14
	};	
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones)
{
	printf("\n Canciones TOTAL:%d",canciones.cant);
	for(int i = 0 ; i< canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu ",cancion->release_date);
}
void imprimirNombre(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}