#include <sys/types.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main()
{
	pid_t hijo1;
	pid_t hijo2;
	int count;
	
	hijo1 = fork();
	
	if(hijo1 == -1){
		printf("Error al crear el hijo 1");
		return 1;
	}
	
	if(hijo1 == 0) //Caso de 1er hijo
	{
		system("cd /etc && ls");
		exit(0);
	}
	else//Sigue padre
	{
		hijo2 = fork();
		
		if(hijo2 == -1){
			printf("Error al crear el hijo 2");
			return 1;
		}
		
		if(hijo2 == 0 )//Caso 2do hijo
		{
			count = 1;
			for (count=1; count<=10000; count++){
				printf("%d ", count);
			}
			exit(0);			
		}
		else
		{
			
			wait(NULL);
			wait(NULL);
			printf("\nProceso padre finaliza \n");
		}	 
	}
	return 0;
	
}
