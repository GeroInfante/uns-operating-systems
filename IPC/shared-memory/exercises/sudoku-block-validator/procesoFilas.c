#include <stdio.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <stdlib.h>
#include "memsh.h"

int numerosEnFila[9] = {0,0,0,0,0,0,0,0,0};

void reiniciarNumerosLeidos()
{
	for(int i = 0; i < 9; i++)
	{
		numerosEnFila[i] = 0;
	}
}

int noLei(int numero)
{
	if(numerosEnFila[numero-1] == 0)
	{
		return 1;
	}
	return 0;
}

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
	
	printf("Verificando filas\n");
	
	for(int fila = 0; fila < 9; fila++)
	{
		reiniciarNumerosLeidos();
		for(int col = 0; col < 9; col++)
		{
			if(noLei(memoria->matriz[fila][col]))
			{
				numerosEnFila[(memoria->matriz[fila][col])-1] = 1;
			}else{
				printf("Fila %d no cumple\n", fila);
				memoria->cumpleFilas = 0;
				return 0;
			}
		}
		memoria->cumpleFilas = 1;
	}

	shmdt(memoria);
	return 0;
}