//mingw32-make -C src\practica8 rebuild
//Este comando funciona para compilar todas las carpeta
//mingw32-make -C src\practica8 run
//Correr programa

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <iostring.h>
#include <HashQ.h>
#include <arbol.h>
#include "Libro.h"

#define TAM_ENTRADA 64

int Opcion(char *mensaje);
void NoResultados(int cantidad);
void menuTitulo(Tablas *t);
void menuAutor(Tablas *t);
void menuFecha(Tablas *t);
void menuAdministrar(Tablas *t);


int main(void)
{
	Tablas tablas;
	int opcion;
	char isbn[TAM_ENTRADA];

	if(!iniciarTablas(&tablas))
	{
		printf("\nNo hay memoria suficiente\n");
		return 1;
	}
	cargarLibros(&tablas,obtener_libros());

	do
	{
		printf("\n\n ACERVO BIBLIOGRAFICO ");
		printf("\n1. Buscar por ISBN");
		printf("\n2. Buscar por titulo");
		printf("\n3. Buscar por autor");
		printf("\n4. Buscar por fecha");
		printf("\n5. Administrar acervo");
		printf("\n6. Salir");
		opcion = Opcion("\nOpcion: ");

		switch(opcion)
		{
			case 1:
				inputCadena("ISBN (ej. 978-0-7432-7356-5): ",isbn,TAM_ENTRADA);
				NoResultados(buscarIsbn(&tablas,isbn));
				break;
			case 2: 
				menuTitulo(&tablas); 
				break;
			case 3: 
				menuAutor(&tablas); 
				break;
			case 4: 
				menuFecha(&tablas); 
				break;
			case 5: 
				menuAdministrar(&tablas); 
				break;
			case 6: 
				break;
			default: printf("\nOpcion invalida\n");
		}
	}while(opcion != 6);

	liberarTablas(&tablas);
	printf("\n FIN DE PROGRAMA\n");
	return 0;
}


int Opcion(char *mensaje)
{
	int opcion;
	int resultado = inputEntero(mensaje,&opcion);
	if(resultado == EOF)
		return 0;   
	if(resultado != 1)
		return -1;
	return opcion;
}

void NoResultados(int cantidad)
{
	if(cantidad == 0)
		printf("\n No se encontraron libros\n");
}


//submenus
void menuTitulo(Tablas *t)
{
	int opcion;
	char titulo[TAM_ENTRADA];
	char inicial,final;
	do
	{
		printf("\n BUSQUEDA POR TITULO ");
		printf("\n1. Por titulo");
		printf("\n2. Por rango de iniciales");
		printf("\n3. Regresar");
		opcion = Opcion("\nOpcion: ");
		switch(opcion)
		{
			case 1:
				inputCadena("Titulo: ",titulo,TAM_ENTRADA);
				NoResultados(buscarTitulo(t,titulo));
				break;
			case 2:
				inputChar("Inicial inferior: ",&inicial);
				inputChar("Inicial superior: ",&final);
				NoResultados(buscarTituloRango(t,inicial,final));
				break;
			case 3: 
				break;
			default: printf("\nOpcion invalida\n");
		}
	}while(opcion != 3);
}

void menuAutor(Tablas *t)
{
	int opcion;
	char autor[TAM_ENTRADA];
	char inicial,final;
	do
	{
		printf("\n BUSQUEDA POR AUTOR ");
		printf("\n1. Por nombre de autor");
		printf("\n2. Por rango de iniciales");
		printf("\n3. Regresar");
		opcion = Opcion("\nOpcion: ");
		switch(opcion)
		{
			case 1:
				inputCadena("Autor: ",autor,TAM_ENTRADA);
				NoResultados(buscarAutor(t,autor));
				break;
			case 2:
				inputChar("Inicial inferior: ",&inicial);
				inputChar("Inicial superior: ",&final);
				NoResultados(buscarAutorRango(t,inicial,final));
				break;
			case 3: 
				break;
			default: printf("\nOpcion invalida\n");
		}
	}while(opcion != 3);
}

void menuFecha(Tablas *t)
{
	int opcion,ano,inicio,fin;
	do
	{
		printf("\n BUSQUEDA POR FECHA ");
		printf("\n1. Por ano");
		printf("\n2. Por rango de anos");
		printf("\n3. Regresar");
		opcion = Opcion("\nOpcion: ");
		switch(opcion)
		{
			case 1:
				if(inputEntero("Ano: ",&ano) == 1)
					NoResultados(buscarFecha(t,ano));
				else
					printf("\n Ano invalido\n");
				break;
			case 2:
				if(inputEntero("Ano inferior: ",&inicio) == 1 && inputEntero("Ano superior: ",&fin) == 1)
					NoResultados(buscarFechaRango(t,inicio,fin));
				else
					printf("\nAno invalido\n");
				break;
			case 3: 
				break;
			default: printf("\nOpcion invalida\n");
		}
	}while(opcion != 3);
}

void menuAdministrar(Tablas *t)
{
	int opcion;
	char isbn[TAM_ENTRADA];
	Libro *libro;
	do
	{
		printf("\n ADMINISTRAR ACERVO ");
		printf("\n1. Eliminar libro por ISBN");
		printf("\n2. Ver estado de las tablas hash");
		printf("\n3. Regresar");
		opcion = Opcion("\nOpcion: ");
		switch(opcion)
		{
			case 1:
				inputCadena("ISBN a eliminar: ",isbn,TAM_ENTRADA);
				libro = eliminarLibro(t,isbn);
				if(libro)
				{
					printf("\n LIBRO ELIMINADO DE TODAS LAS TABLAS:\n");
					imprimirLibro(libro);
					printf("\n");
				}
				else
					printf("\n No existe un libro con ese ISBN\n");
				break;
			case 2:
				mostrarEstadoTablas(t);
				break;
			case 3: 
				break;
			default: 
				printf("\nOpcion invalida\n");
		}
	}while(opcion != 3);
}