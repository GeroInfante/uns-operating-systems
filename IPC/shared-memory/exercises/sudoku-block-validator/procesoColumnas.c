#include <stdio.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <stdlib.h>
#include "memsh.h"

int numerosEnColumna[9] = {0,0,0,0,0,0,0,0,0};

void reiniciarNumerosLeidos()
{
	for(int i = 0; i < 9; i++)
	{
		numerosEnColumna[i] = 0;
	}
}

int noLei(int numero)
{
	printf("Numero a verificar: %d y valor en numeros: %d\n", numero, numerosEnColumna[numero-1]);
	if(numerosEnColumna[numero-1] == 0)
	{
		return 1;
	}
	return 0;
}

int main()
{
	printf("Verificador de columnas soy yo\n");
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
	printf("Verificando columnas\n");
	
	for(int col = 0; col < 9; col++)
	{
		reiniciarNumerosLeidos();
		for(int fila = 0; fila < 9; fila++)
		{
			if(noLei(memoria->matriz[fila][col]))
			{
				numerosEnColumna[(memoria->matriz[fila][col])-1] = 1;
			}else{
				memoria->cumpleColumnas = 0;
				return 0;
			}
		}
		memoria->cumpleColumnas = 1;
	}
	
	shmdt(memoria);
	return 0;
}