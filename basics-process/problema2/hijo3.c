#include <stdio.h>

void main()
{
	int i,var;
	FILE* salida;
	
	salida = fopen("./salida.txt", "a");
	var=0;
	
	for(i = 0; i < 20000; i++ )
	{
		i++;
		printf("EL resultado es %d\n", i);
		fprintf(salida, "EL resultado es %d\n", i);
	}
	fclose(salida);
}
