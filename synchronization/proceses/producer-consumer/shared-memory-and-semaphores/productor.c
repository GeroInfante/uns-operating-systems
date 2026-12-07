#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "memoriaCompartida.h"
#include <sys/types.h>

int idMemoriaCompartida;
struct memoriaCompartida* ctrl;

void productor();

void main()
{
    //Conecta a memoria compartida:
    if((idMemoriaCompartida = shmget(KEY, SIZE, 0666)) < 0)
    {
        printf("Falla el shmget\n");
        exit(1);
    }

    if((ctrl = shmat(idMemoriaCompartida, 0, 0)) <= (struct memoriaCompartida*)(0))
    {
        printf("Falla el shmat\n");
        exit(1);
    }

    productor();

    exit(1);
}

void productor()
{
    int producto = 0;
    while(1)
    {
        sem_wait(&(ctrl->vacio));
        printf("Productor produce %d, pid:%d \n", producto = rand() % 101, getpid());
        fflush(stdout);
        pthread_mutex_lock(&ctrl->mutex);
        printf("Productor agrega al buffer\n");
        fflush(stdout);
        ctrl->buffer[ctrl->posEscritura] = producto;
        ctrl->posEscritura = (ctrl->posEscritura + 1) % N;
        ctrl->cant++;
        printf("Productor agrega producto %d y cant: %d\n", producto, ctrl->cant);
        fflush(stdout);
        sleep(1);
        pthread_mutex_unlock(&ctrl->mutex);
        sem_post(&ctrl->lleno);
    }
}