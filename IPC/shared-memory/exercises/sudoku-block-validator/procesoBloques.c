#include <stdio.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <stdlib.h>
#include "memsh.h"

int bloqueSize = 3;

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
	
	printf("Verificando bloques\n");
	
	// Recorremos los 9 bloques (3 filas de bloques x 3 columnas de bloques)
    for (int fila_bloque = 0; fila_bloque < 3; fila_bloque++) {
        for (int col_bloque = 0; col_bloque < 3; col_bloque++) {
            
            // Arreglo para rastrear los números del 1 al 9 (usamos tamaño 10 para coincidir con el índice)
            int visto[9] = {0,0,0,0,0,0,0,0,0};
            
            // Recorremos las celdas (3x3) dentro del bloque actual
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    
                    // Calculamos las coordenadas reales en la matriz de 9x9
                    int fila_real = (fila_bloque * 3) + i;
                    int col_real = (col_bloque * 3) + j;
                    int numero = memoria->matriz[fila_real][col_real];
                    
                    // Verificamos que el número esté en el rango de un Sudoku y no sea 0 (celda vacía)
                    if (numero > 0 && numero <= 9) {
                        // Si ya lo vimos en este bloque, es un error
                        if (visto[numero]) {
                            printf("Fallo: El numero %d se repite en el bloque (%d, %d)\n", 
                                   numero, fila_bloque, col_bloque);
							memoria->cumpleBloques = 0;
                            return 0; 
                        }
                        // Marcamos el número como visto
                        visto[numero] = 1;
                    }
                }
            }
        }
	}
	memoria->cumpleBloques = 1;
	shmdt(memoria);
	return 0;
}