#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

void procesoA();
void procesoB();

struct mensaje
{
	long tipo;
	char confirm;
};


int main()
{
	int msqid = msgget((key_t)1234, 0666 | IPC_CREAT);
	struct mensaje msj;
	int longitud = sizeof(msj) - sizeof(long);
	
	if(msqid == -1)
	{
		printf("No se pudo crear cola de mensajes\n");
		return 1;
	}
	
	//Inicio la secuencia:
	msj.tipo = 1;//Primer mensaje para proceso A
	msgsnd(msqid, &msj, longitud, 0);
	
	//Creo hijos:
	pid_t pid = fork();
	
	if(pid == 0)
	{
		execv("./procesoA", NULL);
		exit(1);
	}else{
		pid = fork();
		if(pid == 0)
		{
			execv("./procesoB", NULL);
			exit(1);
		}
	}
	
	wait(NULL);
	wait(NULL);
	
	printf("\nse termino che\n");
	msgctl(msqid, IPC_RMID, NULL); //Elimina la cola de mensajes al finalizar
	return 0;
}
