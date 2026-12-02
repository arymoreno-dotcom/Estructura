//printf("\n ");
//mingw32-make -C src\practica1 rebuild
//Este comando funciona para compilar todas las carpeta

//mingw32-make -C src\practica1 run
//Correr programa

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Lista.h>
#include "alumno.h"

int main(void)
{	
    Lista lista = inicializarLista();
    lista.comparar = compararMatricula; 
    lista.orden = ASCENDENTE;
    int selector;
    char c;

    do 
    {
        printf("\n--- MENU ---");
        printf("\n1. Registrar Alumno");
        printf("\n2. Desplegar Alumnos");
        printf("\n3. Reordenar");
        printf("\n4. Buscar Alumno");
        printf("\n5. Borrar Alumno");
        printf("\n6. Terminar");
        printf("\nSeleccione una opcion: ");
        
        if (scanf("%d", &selector) != 1) {
            clear_buffer();
            continue;
        }
        clear_buffer();

        switch (selector) 
        {
            case 1: // Registrar Alumno
            {
                unsigned int Mat = 0;
                inputEnteroSinSigno("Captura matricula: ", &Mat);
                
                Alumno Buscar;
                Buscar.matricula = (size_t)Mat;
                
                // Validar que la matrícula sea única
                if(buscarDato(lista, &Buscar, compararMatricula)) 
		{
                    printf("Error: La matricula ya existe.\n");
                }
		else 
		{
                    Alumno *nuevo = crearAlumno((size_t)Mat);
                    insertarFinal(&lista, nuevo);
                    ordenarLista(&lista, lista.comparar, lista.orden);
                    printf("Alumno registrado con exito.\n");
                }
                break;
            }
            case 2: // Desplegar Alumnos
            {
                imprimirLista(lista, imprimirAlumno);
                break;			   
            }
            case 3: // Reordenar
            {
                int reordenar; 
                printf("\nOpciones para reordenar:\n1. Matricula\n2. Nombre\n3. Semestre\n4. Promedio\nSeleccione: ");
                scanf("%d", &reordenar);
                clear_buffer();
                
                switch(reordenar) {
                    case 1: lista.comparar = compararMatricula; break;
                    case 2: lista.comparar = compararNombre; break;
                    case 3: lista.comparar = compararSemestre; break;
                    case 4: lista.comparar = compararCompararPromedio; break;
                    default: printf("Opcion no valida. Manteniendo el criterio actual.\n"); break;
                }
                
                ordenarLista(&lista, lista.comparar, lista.orden);
                printf("Lista reordenada correctamente.\n");
                break;
            }
            case 4: // Buscar Alumno
            {
                int op;
                Alumno Buscar = {0};
                fn_comparar comparar = compararMatricula;
                
                printf("\nOpciones de buscar:\n1. Matricula\n2. Nombre\n3. Semestre\n4. Promedio\nSeleccione: ");
                scanf("%d", &op);
                clear_buffer();
                
                switch(op) {
                    case 1: 
                        {
                            unsigned int Mat = 0;
                            inputEnteroSinSigno("Ingrese matricula a buscar: ", &Mat);
                            Buscar.matricula = (size_t)Mat;
                            comparar = compararMatricula;
                        }
                        break;
                    case 2:
                        inputCadena("Ingrese nombre a buscar: ", Buscar.nombre, MAX);
                        comparar = compararNombre;
                        break;
                    case 3:
                        inputEntero("Ingrese semestre a buscar: ", &Buscar.semestre);
                        comparar = compararSemestre;
                        break;
                    case 4:
                        inputFloat("Ingrese promedio a buscar: ", &Buscar.promedio);
                        comparar = compararCompararPromedio;
                        break;
                    default:
                        printf("Opcion invalida.\n");
                        continue;
                }
                
                printf("\nResultados de la busqueda:\n");
                int encontrados = 0;
                Nodo *aux = lista.inicio;
                while(aux) {
                    if(comparar(&Buscar, aux->dato) == 0) {
                        imprimirAlumno(aux->dato);
                        printf("\n");
                        encontrados++;
                    }
                    aux = aux->sig;
                }
                
                if(!encontrados) {
                    printf("Error: No se encontraron :(.\n");
                }
                break;
            }	
            case 5: // Borrar Alumno
            {
                unsigned int Mat = 0;
                inputEnteroSinSigno("Captura matricula a borrar: ", &Mat);
                Alumno Buscar = {0};
                Buscar.matricula = (size_t)Mat;
                
                // Ubicar puntero original para liberar la estructura Alumno antes de eliminar el Nodo
                Nodo *aux = lista.inicio;
                Alumno *Borrar = NULL;
                
                while(aux) {
                    if(compararMatricula(&Buscar, aux->dato) == 0) {
                        Borrar = (Alumno*)aux->dato;
                        break;
                    }
                    aux = aux->sig;
                }
                
                if(Borrar) {
                    eliminarDato(&lista, Borrar, compararMatricula);
                    free(Borrar); 
                    printf("Alumno eliminado con exito.\n");
                } else {
                    printf("Alumno no encontrado.\n");
                }
                break;
            }
            case 6: // Terminar
                eliminarLista(&lista, free);
                printf("\nMemoria liberada. Fin de programa :)\n");
                break;

            default:
                printf("\nOpcion invalida.\n");
                break;
        }

        if (selector != 6) 
        {
            printf("\nPresiona ENTER para continuar");
            c = getchar();
            if (c != '\n' && c != EOF) clear_buffer(); 
        }

    } while (selector != 6);

    return 0;
}