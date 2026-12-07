#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "memoriaCompartida.h"

int idMemoriaCompartida;
struct memoriaCompartida* ctrl;

void consumidor();

void main()
{
    fflush(stdout);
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
    consumidor();

    exit(1);
}

void consumidor()
{
    int consumido = 0;
    while(1)
    {
        sem_wait(&(ctrl->lleno));
        pthread_mutex_lock(&(ctrl->mutex));
        consumido = ctrl->buffer[ctrl->posLectura];
        ctrl->posLectura = (ctrl->posLectura + 1) % N;
        ctrl->cant--;
        printf("Consumidor consumio: %d y cant: %d\n", consumido, ctrl->cant);
        fflush(stdout);
        sleep(1);
        pthread_mutex_unlock(&(ctrl->mutex));
        sem_post(&(ctrl->vacio));
    }
}

