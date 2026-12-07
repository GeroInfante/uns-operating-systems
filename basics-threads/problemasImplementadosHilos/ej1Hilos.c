#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define NUM_HILOS 2

void* listarDir(void* param);
void* mostrarContador(void* param);


int main()
{
	pthread_t hilos[NUM_HILOS];
	
	//Creacion de hilos:
	pthread_create(&hilos[0], NULL, listarDir, NULL);
	pthread_create(&hilos[1], NULL, mostrarContador, NULL);
	
	
	//Hilo master espera a hijo:
	for (int i=0; i < NUM_HILOS; i++)
	{
		pthread_join(hilos[i], NULL);
	}
	
	printf("Se soluciono loco\n");
	return 0;
}

void* listarDir(void* param)
{
	system("cd /etc && ls");
	pthread_exit(NULL);
}

void* mostrarContador(void* param)
{
	for(int i=0; i< 10000; i++)
	{
		printf("%d ", i);
	}
	printf("\n");
	pthread_exit(NULL);
}
