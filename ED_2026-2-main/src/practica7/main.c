//mingw32-make -C src\practica7 rebuild
//Este comando funciona para compilar todas las carpetas
//mingw32-make -C src\practica7 run
//Correr programa

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <iostring.h>
#include <Nodo.h>
#include <Pila.h>
#include <arbol.h>
#include <heap.h>

#define MAX_NOMBRE 50
#define MOSTRAR_MENU 5

typedef struct
{
	char nombre[MAX_NOMBRE];
	int paginas;
}Archivo;

Archivo *crearArchivo(char*, int);
Archivo *generarArchivo(int*);
int compararArchivo(void*, void*);
void imprimirArchivo(void*);
void imprimirArchivoArbol(void*);
void liberarArchivo(void*);

void imprimirPrimeros(Heap *heap);
void imprimirArreglo(Heap *heap);

int main(void)
{
	Heap heap = {NULL, 0, HEAPMIN, compararArchivo};
	Archivo *archivo;
	int contador = 1;
	int indice;
	int opc = -1;

	srand((unsigned)time(NULL));

	do {
		imprimirPrimeros(&heap);
		printf("\n[0] CAMBIAR PRIORIDAD\n");
		printf("[1] MOSTRAR COLA DE IMPRESION\n");
		printf("[2] AGREGAR ARCHIVO\n");
		printf("[3] PROCESAR/IMPRIMIR ARCHIVO\n");
		printf("[4] ELIMINAR ARCHIVO\n");
		printf("[5] ELIMINAR TODOS LOS ARCHIVOS\n");
		printf("[6] TERMINAR PROGRAMA\n");
		if (!inputEntero("Seleccion: ", &opc))
			opc = -1;

		switch (opc) {
			case 0:
				TipoHeap(&heap);
				if (heap.type == HEAPMIN)
					printf("Prioridad: se imprimen primero los archivos con MENOS paginas\n");
				else
					printf("Prioridad: se imprimen primero los archivos con MAS paginas\n");
				break;

			case 1:
				if (!heap.cant)
				{
					printf("No hay archivos en la cola de impresion\n");
					break;
				}
				printf("\nCola de impresion en ARREGLO (%d archivos):\n", (int)heap.cant);
				imprimirArreglo(&heap);
				printf("\nCola de impresion en ARBOL:\n");
				imprimirHeapArbol(&heap, imprimirArchivoArbol);
				printf("\n");
				break;

			case 2:
				archivo = generarArchivo(&contador);
				printf("Archivo generado: ");
				imprimirArchivo(archivo);
				printf("\n");
				insertarHeap(&heap, archivo);
				break;

			case 3:
				archivo = removerHeap(&heap);
				if (!archivo)
				{
					printf("No hay archivos en la cola de impresion\n");
					break;
				}
				printf("Imprimiendo: ");
				imprimirArchivo(archivo);
				printf("\n");
				free(archivo);
				break;

			case 4:
				if (!heap.cant)
				{
					printf("No hay archivos en la cola de impresion\n");
					break;
				}
				printf("\nArchivos en la cola de impresion:\n");
				imprimirArreglo(&heap);
				if (!inputEntero("\nArchivo a eliminar: ", &indice) || indice < 0 || indice >= (int)heap.cant)
				{
					printf("Seleccion no valida, regresando al menu\n");
					break;
				}
				archivo = eliminarHeapIndice(&heap, indice);
				printf("Archivo eliminado: ");
				imprimirArchivo(archivo);
				printf("\n");
				free(archivo);
				break;

			case 5:
				if (!heap.cant)
				{
					printf("No hay archivos en la cola de impresion\n");
					break;
				}
				printf("\nVaciando cola de impresion\n");
				liberarHeap(&heap, liberarArchivo);
				printf("\nCola de impresion vacia\n");
				break;

			case 6:
				printf("\nLiberando memoria\n");
				liberarHeap(&heap, liberarArchivo);
				printf("\nMemoria liberada\nBye bye\n");
				break;

			default:
				printf("Opcion no valida.\n");
		}
	} while (opc != 6);

	return 0;
}

Archivo *crearArchivo(char *nombre, int paginas)
{
	Archivo *dato = calloc(1, sizeof(Archivo));
	snprintf(dato->nombre, MAX_NOMBRE, "%s", nombre);
	dato->paginas = paginas;
	return dato;
}

Archivo *generarArchivo(int *contador)
{
	char *base[] = {"Tarea", "Reporte", "Contrato", "Tesis", "Factura", "Manual", "Informe", "Apuntes", "Cartel", "Ensayo"};
	char nombre[MAX_NOMBRE];
	int paginas = rand() % 100 + 1;

	snprintf(nombre, MAX_NOMBRE, "%s_%d.pdf", base[rand() % 10], (*contador)++);
	return crearArchivo(nombre, paginas);
}

int compararArchivo(void *pa, void *pb)
{
	Archivo *a = pa;
	Archivo *b = pb;

	if (a->paginas < b->paginas)
		return -1;
	if (a->paginas > b->paginas)
		return 1;
	return 0;
}

void imprimirArchivo(void *dato)
{
	Archivo *a = dato;
	printf("%s (%d paginas)", a->nombre, a->paginas);
}

void imprimirArchivoArbol(void *dato)
{
	Archivo *a = dato;
	printf("%s[%d]", a->nombre, a->paginas);
}

void liberarArchivo(void *dato)
{
	printf(" %s", ((Archivo*)dato)->nombre);
	free(dato);
}

void imprimirPrimeros(Heap *heap)
{
	size_t i;

	printf("\nCOLA DE IMPRESION (%s, primeros %d):\n",
		heap->type == HEAPMIN ? "menos paginas primero" : "mas paginas primero", MOSTRAR_MENU);
	if (!heap->cant)
		printf("(vacia)\n");
	for (i = 0; i < heap->cant && i < MOSTRAR_MENU; i++)
	{
		printf("[%d] ", (int)i);
		imprimirArchivo(heap->datos[i]);
		printf("\n");
	}
}

void imprimirArreglo(Heap *heap)
{
	size_t i;

	for (i = 0; i < heap->cant; i++)
	{
		printf("[%d] ", (int)i);
		imprimirArchivo(heap->datos[i]);
		printf("\n");
	}
}