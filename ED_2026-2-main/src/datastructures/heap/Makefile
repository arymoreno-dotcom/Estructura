cflags = -Wall -Werror -std=c99 -O2 -c
includes = -I ../nodo -I ../lista -I ../arbol
sourceNodo = ../nodo/Nodo.o ../lista/pila.o ../arbol/arbol.o
source = $(wildcard *.c)
objs = $(source:.c=.o)
output = ../../../lib/libHeap.a

build :
	gcc $(cflags) $(source) $(includes)
	-del /Q "..\..\..\lib\libHeap.a" 2>nul
	ar rcs $(output) $(objs) $(sourceNodo)
	@echo "Compilo Exitosamente!!!"