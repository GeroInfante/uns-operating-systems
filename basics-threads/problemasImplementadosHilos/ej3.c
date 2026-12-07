#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>


void inicializacionMatriz(int*** matriz, int n, int val);
void mostrar(int*** matriz, int n);
void sumar(int* matriz1, int* matriz2, int n, int** resultado);

int **matriz1, **matriz2, **resultado;



int main()
{
	int n, val;
	//----------------------------------INICIALIZACION------------------
	//Obtengo cardinalidad de matriz
	printf("Ingresar magnitud N para la matriz: ");
	scanf("%d", &n);
	
	//Destinamos espacio para la matriz y la creamos:
	printf("Valor para todos los elementos de matriz 1: ");
	scanf("%d", &val);
	printf("\n");
	inicializacionMatriz(&matriz1, n, val);
	
	printf("Valor para todos los elementos de matriz 2: ");
	scanf("%d", &val);
	inicializacionMatriz(&matriz2,n, val);
	
	//Para la resultado:
	inicializacionMatriz(&resultado,n, 0);
	
	
	mostrar(&matriz1, n);
	printf("\n");
	mostrar(&matriz2, n);
	printf("\n");
	mostrar(&resultado, n);
	printf("\n");
	
	//------------------------------------------------------------------
	
	sumar(matriz1[0], matriz2[0], n, &(resultado[0]));
	
	mostrar(&resultado, n);
	printf("\n");
	
	
	
	return 0;
}

void sumar(int* matriz1, int* matriz2, int n,int** resultado)
{
	for(int i = 0; i < n; i++)
	{
		(*resultado)[i] = matriz1[i] + matriz2[i];
	}
}

void mostrar(int*** matriz, int n)
{
	for(int i = 0; i < n; i++)
	{
		for(int j = 0; j < n; j++)
		{
			printf("%d ", (*matriz)[i][j]);
		}
		printf("\n");
	}
}
void inicializacionMatriz(int*** matriz, int n, int val){
	int i,j;
	*matriz = malloc(n * sizeof(int*));//Filas

	for(i = 0; i < n; i++)
	{		
		(*matriz)[i] = malloc(n * sizeof(int));//Columnas 
	}

	for(i = 0; i < n; i++)
	{
		for(j = 0; j < n; j++)
		{
			(*matriz)[i][j] = val;
		}
	}
}
