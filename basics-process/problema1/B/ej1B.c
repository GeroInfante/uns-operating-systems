#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>


int main()
{
	pid_t hijo1, hijo2;
	
	//Creacion 1er hijo:
	hijo1 = fork();
	
	if(hijo1 == -1)//Check creacion de hijo
	{
		printf("Error no se pudo crear 1er hijo");
		return 1;
	}
	
	if(hijo1 == 0)
	{//El 1er hijo se va a ejecutar el comando por bash
		execlp("./hijoLS", NULL);
	}
	else
	{
	//Creacion 2do hijo:
		hijo2 = fork();
	
		if(hijo2 == -1)//Check creacion de hijo
		{
			printf("Error no se pudo crear 2do hijo");
			return 1;
		}
	
		if( hijo2 == 0)
		{	//El segundo hijo se va a ejecutar el programa cuenta
			execlp("./hijoCuenta", NULL);
		}
		else
		{//Estoy en padre, espero a 2 hijos e imprimo que todo termino
			wait(NULL);
			wait(NULL);
			printf("Finalizaron mis 2 procesos hijos\n");
			return 0;
		}
	}
}
