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
struct shmem_data *memoria;

void inicailizarMatriz()
{
    for(int i = 0; i < 9; i++)
    {
        for(int j =0; j < 9; j++)
        {
            (memoria->matriz)[i][j]=(rand() % 10);
			//(memoria->matriz)[i][j] = i+1;
			//(memoria->matriz)[i][j] = j+1;
        }	
    }    
}
void mostrarMatriz()
{
	for(int i = 0; i < 9; i++)
	{
		for(int j =0; j < 9; j++)
		{
			printf("%d ", (memoria->matriz)[i][j]);
		}
		printf("\n");
	}    
}

void inicializarValoresCumplir()
{
	memoria->cumpleBloques = 0;
	memoria->cumpleColumnas = 0;
	memoria->cumpleFilas = 0;
}
int verifica()
{
	if(memoria->cumpleBloques == 1 && memoria->cumpleColumnas == 1 && memoria->cumpleFilas == 1)
	{
		printf("columnas: %d, filas: %d, bloques: %d\n", memoria->cumpleColumnas, memoria->cumpleFilas, memoria->cumpleBloques);
		return 1;
	}
	printf("columnas: %d, filas: %d, bloques: %d\n", memoria->cumpleColumnas, memoria->cumpleFilas, memoria->cumpleBloques);
	return 0;
}

int main()
{
	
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
	//Inicializa matriz:
	inicailizarMatriz();
	mostrarMatriz();
	inicializarValoresCumplir();

	//Creo procesos que accederan a la seccion de memoria:

	if(fork() == 0){
		printf("Creo Verificador\n");
		execv("./verificadorColumnas", NULL);
		exit(1);
	}
	if(fork() == 0){
		printf("Creo Verificador\n");
		execv("./verificadorFilas", NULL);
		exit(1);
	}
	if(fork() == 0){
		printf("Creo Verificador\n");
		execv("./verificadorBloques", NULL);
		exit(1);
	}
	
	
	
	
	//Espera a cerrar la memoria hasta que los hijos no terminen
	wait(NULL);
	wait(NULL);
	wait(NULL);
	printf("Finalizaron los procesos hijos\n");

	if(verifica())
	{
		printf("La matriz cumple con las condiciones de un sudoku\n");
	}
	else{
		printf("La matriz no cumple con las condiciones de un sudoku\n");
	}
	
	shmctl(id, IPC_RMID, 0);
	return 0;
}


void exit_signal(int num_signal)
{
	
	shmctl(id, IPC_RMID, 0); //Hace shmctl
}