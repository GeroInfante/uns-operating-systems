#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "memsh.h"
void exit_signal(int num_signal);

int id;
int main()
{
	struct shmem_data *memoria;
	
	id = shmget(KEY, SEGSIZE, IPC_CREAT | 0666);
	if(id<0)
	{
		printf("Fallo creacion de memoria\n");
		exit(1);
	}
	
	memoria = (struct shmem_data*)shmat(id, NULL, 0); //vincula la memoria compartida al proceso.
	if(memoria == (struct shmem_data*)(0))
	{
		printf("Error en mapeo main\n");
		exit(1);
	}
	//Inicializa los semaforos:
	sem_init(&(memoria->semA), 1, 1);
	sem_init(&(memoria->semB), 1, 0);
	
	//Creo procesos que accederan a la seccion de memoria:
	if(fork() == 0)
	{//Proceso tareaA;
		execv("./tareaA", NULL);
		exit(1);
	}else
	{
		if(fork() == 0)
		{
			execv("./tareaB", NULL);
			exit(1);
		}
	}
	
	
	
	//Espera a cerrar la memoria hasta que los hijos no terminen
	wait(NULL);
	wait(NULL);
	printf("\n");
	
	shmctl(id, IPC_RMID, 0);
	return 0;
}


void exit_signal(int num_signal)
{
	
	shmctl(id, IPC_RMID, 0);
}
