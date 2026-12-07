#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

struct mensaje {
    long tipo;
    char confirm;
};

int main() {
    int msqid = msgget((key_t)1234, 0666);
    if (msqid == -1) {
        printf("No se pudo conectar a la cola de mensajes\n");
        exit(1);
    }

    struct mensaje msj;
    int longitud = sizeof(msj) - sizeof(long);

    while (1) {
        if (msgrcv(msqid, &msj, longitud, 2, 0) == -1) {
            printf("Error al recibir mensaje en Proceso B\n");
            exit(1);
        }

        printf("B");
        fflush(stdout);
        msj.tipo = 1; // Cambiando el tipo para el mensaje de respuesta

        if (msgsnd(msqid, &msj, longitud, 0) == -1) {
            printf("\nNo se pudo mandar mensaje desde B\n");
            printf("%s\n", strerror(errno));
        }
    }

    return 0;
}
