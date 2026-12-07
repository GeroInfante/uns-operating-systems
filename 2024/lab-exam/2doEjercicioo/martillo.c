#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <stdlib.h>

#define MUTEXINSTALACIONES 1
#define MUTEXCORREDORES 2
#define SEMCORREDORES 3

struct mensaje {
    long tipo;
    char confirm;
};

int main()
{
    int msqid = msgget((key_t)1234, 0666);
    if (msqid == -1) {
        printf("No se pudo conectar a la cola de mensajes\n");
        exit(1);
    }

    struct mensaje msj;
    int longitud = sizeof(struct mensaje) - sizeof(long);

    while(1)
    {
        if (msgrcv(msqid, &msj, longitud, MUTEXINSTALACIONES, 0) == -1) {
            printf("Error al recibir mensaje\n");
            exit(1);
        }
        printf("Lanzador de martillo en instalacion\n");
        sleep(1);
        msj.tipo = MUTEXINSTALACIONES;
        if (msgsnd(msqid, &msj, longitud, 0) == -1) {
            printf("\nNo se pudo mandar mensaje\n");
            exit(1);
        }
    }

    return 0;
}