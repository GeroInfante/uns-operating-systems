#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main()
{
	pid_t pid;
	char cadena[13];
	printf("Ingrese una cadena de char: ");
	scanf("%s", &cadena);
	int i=0;
	while(cadena[i]!='\0')
	{
		printf("%c ", cadena[i]);
		i++;
	}
	printf("\n");
	for(int j=0; j<=i; j++)
	{
		pid = fork();
		if(pid == 0)
		{
			sleep(rand());
			printf("%c",cadena[j]);
			exit(0);
		}
	}
	for(int k=0; k<=i; k++)
	{
		wait(NULL);
	}
	
	printf("\n");
	return 0;
	
}
