#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>

#define SIZE sizeof(struct mensaje) - sizeof(long)

#define TYPE_A 1
#define TYPE_B 2
#define TYPE_C 3

void procesoAF();
void procesoBF();
void procesoCF();

struct mensaje {
    long tipo;
    char confirm;
};

void exit_signal(int num_signal);

void main()
{
	
	key_t key;
	int msgid;
    pid_t pid;

    // ftok to generate unique key
    key = 1;

    // msgget creates a message queue
    // and returns identifier
    msgid = msgget(key, 0666 | IPC_CREAT);

	//Creo procesos hijos:
	pid = fork();//Creo procesoA
	
	if(pid == 0)
	{
		procesoAF();
		exit(0);
	}else
	{
		pid = fork();//Creo procesoB
		if(pid == 0)
		{
			procesoBF();
		}else
		{
			pid = fork();//Creo procesoC
			if(pid == 0)
			{
				procesoCF();
			}		
		}
	}
	//Arranco la secuencia:
	struct mensaje mimensaje;
	mimensaje.tipo = TYPE_A;
	msgsnd(msgid, &mimensaje, SIZE, 0);
	
	mimensaje.tipo = TYPE_B;
	msgsnd(msgid, &mimensaje, SIZE, 0);
	msgsnd(msgid, &mimensaje, SIZE, 0);
	msgsnd(msgid, &mimensaje, SIZE, 0);
	
    

	
	for(int i=0; i<3; i++)
	{
		wait(NULL);
	}
	printf("\nse termino che\n");
	msgctl(msgid, IPC_RMID, NULL); //Elimina la cola de mensajes al finalizar
}

void procesoAF()
{
	int msgid;
	msgid = msgget(1, 0666); //se conecta a cola de mensajes
	struct mensaje msg;
	while(1)
	{
		msgrcv(msgid, &msg, SIZE, 1, 0);
		
		printf("A");
		fflush(stdout);
		
		msg.tipo = TYPE_B;
		msgsnd(msgid, &msg, SIZE, 0);
		msgsnd(msgid, &msg, SIZE, 0);
		msgsnd(msgid, &msg, SIZE, 0);
		
		msg.tipo = TYPE_C;
		msgsnd(msgid, &msg, SIZE, 0);
	}
}

void procesoBF()
{
	int msgid;
	msgid = msgget(1, 0666); //se conecta a cola de mensajes
	struct mensaje msg;
	while(1)
	{
		
		msgrcv(msgid, &msg, SIZE, 2, 0);
		msgrcv(msgid, &msg, SIZE, 2, 0);
		msgrcv(msgid, &msg, SIZE, 2, 0);
		msgrcv(msgid, &msg, SIZE, 2, 0);
		
		printf("B");
		fflush(stdout);
		
		msg.tipo = TYPE_A;
		msgsnd(msgid, &msg, SIZE, 0);
	}
}

void procesoCF()
{
	int msgid;
	msgid = msgget(1, 0666); //se conecta a cola de mensajes
	struct mensaje msg;
	while(1)
	{
		msgrcv(msgid, &msg, SIZE, 3, 0);
		msgrcv(msgid, &msg, SIZE, 3, 0);
		msgrcv(msgid, &msg, SIZE, 3, 0);
		msgrcv(msgid, &msg, SIZE, 3, 0);
		
		printf("C");
		fflush(stdout);
		
		msg.tipo = TYPE_A;
		msgsnd(msgid, &msg, SIZE, 0);
	}
}

