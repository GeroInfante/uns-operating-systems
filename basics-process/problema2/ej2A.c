#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
	//Declaracion de var a usar:
	FILE* salida;
	pid_t hijo1, hijo2, hijo3;
	
	salida = fopen("./salida.txt", "w+");//Creo archivo salida.txt
	fprintf(salida, "Escribo yo primero\n");
	
	hijo1 = fork();
	
	if( hijo1 == -1)
	{
		printf("NO se pudo crear hijo\n");
		return 1;
	}
	
	if(hijo1 == 0)
	{//manda a hijo1 a hacer cuentas y agregar a salida.
		execlp("./hijo1", NULL);
	}
	else
	{
		//Creacion hijo2:
		hijo2 = fork();
		
		if( hijo2 == -1)
		{	
			printf("NO se pudo crear hijo\n");
			return 1;
		}
		
		if(hijo2 == 0)
		{
			execlp("./hijo2", NULL);
		}
		else
		{
			//Creo el 3er hijo:
			hijo3 = fork();
			if( hijo3 == -1)
			{	
				printf("NO se pudo crear hijo\n");
				return 1;
			}
			if(hijo3 == 0)
			{
				execlp("./hijo3", NULL);
			}
			else
			{//Es el padre				
				wait(NULL);
				wait(NULL);
				wait(NULL);
				fseek(salida, 0, SEEK_END);
				fprintf(salida, "se ha finalizado la actividad");
			}
			
		}
	}
	fclose(salida);
	return 0;
}
