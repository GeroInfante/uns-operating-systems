#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <stdlib.h>
#define MUTEXINSTALACIONES 1
#define MUTEXCORREDORES 2
#define SEMCORREDORES 3

struct mensaje
{
	long tipo;
	char confirm;
};

int main()
{
    int msqid = msgget((key_t)1234, 0666 | IPC_CREAT);
	struct mensaje msj;
	int longitud = sizeof(struct mensaje) - sizeof(long);

    if(msqid == -1)
	{
		printf("No se pudo crear cola de mensajes\n");
		return 1;
	}
    msj.confirm =1;

    msj.tipo = MUTEXINSTALACIONES;
    msgsnd(msqid, &msj, longitud, 0);
    msj.tipo = MUTEXCORREDORES;
    msgsnd(msqid, &msj, longitud, 0);

    if(fork() == 0)
    {
        execv("./jabalina", NULL);
        exit(1);
    }
    if(fork() == 0)
    {
        execv("./martillo", NULL);
        exit(1);
    }
    if(fork() == 0)
    {
        execv("./corredor", NULL);
        exit(1);
    }

    return 0;
}