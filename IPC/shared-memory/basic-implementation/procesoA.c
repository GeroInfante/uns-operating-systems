#include <stdio.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <stdlib.h>
#include "memsh.h"

int main()
{
	//Coneccion a memoria compartida
	int id;
	struct shmem_data *memoria;
	
	id = shmget(KEY, SEGSIZE, 0);
	if(id<0)
	{
		printf("Fallo coneccion con memoria ProcesoA\n");
		exit(1);
	}
	
	memoria = (struct shmem_data*)shmat(id, NULL, 0); //vincula la memoria compartida al proceso.
	if(memoria == (struct shmem_data*)(0))
	{
		printf("Error en mapeo ProcesoA\n");
		exit(1);
	}
	while(1)
	{
		sem_wait(&(memoria->semA));
		printf("A");
		fflush(stdout);
		sem_post(&(memoria->semB));
	}
	
	shmdt(memoria);
	return 0;
}
