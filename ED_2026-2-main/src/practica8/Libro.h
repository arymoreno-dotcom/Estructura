#ifndef LIBRO_H
#define LIBRO_H

#include <stdio.h>
#include <string.h>
#include <iostring.h>
#include <HashQ.h>
#include <arbol.h>

#define CANT_LIBROS 50
#define MAX_ISBN 20
#define MAX_TITULO 45
#define MAX_AUTOR 30

#define TAM_TABLA 1000   
#define LIM_MIN 30       
#define LIM_MAX 60       
#define TAM_MINIMO 31    

typedef struct
{
    char isbn[MAX_ISBN];   
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int fecha;
    int disponible;
}Libro;

typedef struct
{
	size_t cantidad;
	Libro *libros;	
}Acervo;


typedef struct
{
	char texto[MAX_TITULO];  
	int numero;              
	Libro **libros;          
	int cant;
}Grupo;

typedef struct
{
	HashQTable isbn;       //Libro*
	HashQTable titulo;     //Libro*
	HashQTable autor;      //Grupo*
	HashQTable ano;       //Grupo*
	HashQTable iniTitulo;  //Grupo* (para busqueda en rango de iniciales del titulo)
	HashQTable iniAutor;   //Grupo* (para busqueda en rango de iniciales del autor)
}Tablas;

Acervo obtener_libros(void);
void imprimirLibro(void* vlibro);
int compararTitulo(void*,void*);

// folding 
int foldingIsbn(void *dato);
int foldingTitulo(void *dato);
int foldingAutor(void *dato);
int foldingNumero(void *dato);

// comparaciones de las tablas hash 
int compararIsbn(void *a,void *b);
int compararAutor(void *a,void *b);
int compararNumero(void *a,void *b);

// comparaciones de los arboles de resultados 
int cmpTitulo(void *a,void *b);
int cmpFechaTitulo(void *a,void *b);
int cmpAutorTitulo(void *a,void *b);
void imprimirLinea(void *libro);

// utilerias 
char mayus(char c);
void copiarCadena(char *destino,char *origen,int tam);
Grupo claveTexto(char *texto);
Grupo claveNumero(int numero);
void liberarGrupo(void *grupo);

// tablas hash del acervo 
int iniciarTablas(Tablas *t);
void cargarLibros(Tablas *t,Acervo acervo);
void liberarTablas(Tablas *t);
int agregarEnGrupo(HashQTable *t,Grupo clave,Libro *libro);
void quitarDeGrupo(HashQTable *t,Grupo clave,Libro *libro);
Libro* eliminarLibro(Tablas *t,char *isbn);
void mostrarEstadoTablas(Tablas *t);

// busquedas (los resultados se guardan en un arbol ordenado)
void iniciarResultados(Arbol *arbol,fn_comparar comparar);
void rangoAArbol(HashQTable *t,int inicio,int fin,Arbol *arbol);
int mostrarArbol(Arbol *arbol);
int buscarIsbn(Tablas *t,char *isbn);
int buscarTitulo(Tablas *t,char *titulo);
int buscarTituloRango(Tablas *t,char inicial,char final);
int buscarAutor(Tablas *t,char *autor);
int buscarAutorRango(Tablas *t,char inicial,char final);
int buscarFecha(Tablas *t,int ano);
int buscarFechaRango(Tablas *t,int inicio,int fin);

#endif