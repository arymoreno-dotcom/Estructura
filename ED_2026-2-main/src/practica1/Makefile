cflags = -std=c99 -O2
includes = -I ../iostring -I ../datastructures/tablahash -I ../datastructures/arbol -I ../datastructures/nodo -I ../datastructures/lista
libs = ../../lib -liostring -lHashQ -lArbol
source = $(wildcard *.c)
output = ../../bin/practica8

build :
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"

run :
	$(output)

rebuild :
	$(MAKE) -C ..\iostring
	$(MAKE) -C ..\datastructures\tablahash
	$(MAKE) -C ..\datastructures\nodo
	$(MAKE) -C ..\datastructures\lista
	$(MAKE) -C ..\datastructures\arbol
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"