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
    msj.confirm = 1;
    int longitud = sizeof(struct mensaje) - sizeof(long);

    while(1)
    {
        //Seccion entrada
        if (msgrcv(msqid, &msj, longitud, MUTEXCORREDORES, 0) == -1) {
            printf("Error al recibir mensaje\n");
            exit(1);
        }
        if (msgrcv(msqid, &msj, longitud, SEMCORREDORES, IPC_NOWAIT) == -1) {
            msgrcv(msqid, &msj, longitud, MUTEXINSTALACIONES, 0);
        }else
        {
            msj.tipo = SEMCORREDORES;
            msgsnd(msqid, &msj, longitud, 0);
        }
        msj.tipo = SEMCORREDORES;
        msgsnd(msqid, &msj, longitud, 0);

        msj.tipo = MUTEXCORREDORES;
        msgsnd(msqid, &msj, longitud, 0);
        //Cierre de seccion entrada
        printf("Corredor en instalacion\n");
        sleep(1);
        //Seccion salida
        msgrcv(msqid, &msj, longitud, MUTEXCORREDORES, 0);
        if (msgrcv(msqid, &msj, longitud, SEMCORREDORES, IPC_NOWAIT) == -1) {
            msj.tipo = MUTEXINSTALACIONES;
            msgsnd(msqid, &msj, longitud, 0);
        }else
        {
            msj.tipo = SEMCORREDORES;
            msgsnd(msqid, &msj, longitud, 0);
        }
        msj.tipo = MUTEXCORREDORES;
        msgsnd(msqid, &msj, longitud, 0);
    }
    return 0;
}