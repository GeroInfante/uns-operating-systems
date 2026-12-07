#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_HILOS 3

void* operaciones(void* arg);
void* mostrarPantalla(void* arg);
void* mostrarPantalla2(void*arg);

FILE* salida;

int main()
{
	salida = fopen("./salida.txt", "w+");
	
	pthread_t hilos[NUM_HILOS];
	
	//Creacion de 1er hilo
	pthread_create(&hilos[0], NULL, operaciones, NULL);
	
	//Creacion 2do hijo:
	pthread_create(&hilos[1], NULL, mostrarPantalla, NULL);
	
	//Creacion 3er hilo:
	pthread_create(&hilos[2], NULL, mostrarPantalla2, NULL);
	
	
	for(int i = 0; i < NUM_HILOS; i++)
	{
		pthread_join(hilos[i], NULL);
	}
	//Voy al final del archivo:
	fseek(salida, 0, SEEK_END);
	fprintf(salida, "Se ha finalizado la actividad\n");
	fclose(salida);
	return 0;
}

void* operaciones(void* arg)
{
	int varOp1, varOp2;
	varOp1, varOp2 = 0;
	for(int i = 0; i < 100000; i++)
	{
		varOp1++;
		varOp2--;
		varOp1 = varOp2*2;
		varOp2 *= 2;
		fprintf(salida, "Operaciones aritmeticas\n");
	}
	pthread_exit(0);
}

void* mostrarPantalla(void* arg)
{
	for(int i = 0; i < 1000; i++)
	{
		system("ls");
		fprintf(salida, "Estoy mostrando en directorio actual\n");
	}
	pthread_exit(0);
}

void* mostrarPantalla2(void*arg)
{
	int var;
	
	var =0;
	
	for(int i = 0; i < 20000; i++)
	{
		var++; 
		printf("El resultado es %d\n", var);
		fprintf(salida, "El resultado es %d\n", var);
	}
	pthread_exit(0);
}
