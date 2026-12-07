#include <stdio.h>

void main()
{
	int iteracion, op1;
	FILE* salida;
	
	salida = fopen("./salida.txt", "a");
	op1=0;
	for(iteracion = 0; iteracion < 100000; iteracion++)
	{
		op1++;
		op1+=3;
		op1-=1;
		op1/=3;
		fprintf(salida, "Operaciones aritemeticas\n");
	}
	
	fclose(salida);
}
