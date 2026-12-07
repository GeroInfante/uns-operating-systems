#include <stdio.h>
#include <stdlib.h>

void main()
{
	int i;
	FILE* salida;
	
	salida = fopen("./salida.txt", "a");
	
	for (i=0; i<1000; i++)
	{
		system("ls");
		fprintf(salida, "Estoy mostrando el directorio actual\n");
	}
	
	fclose(salida);
}
