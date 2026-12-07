#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "memoriaCompartida.h"

int main()
{
    int idMemoriaCompartida;
    struct memoriaCompartida* ctrl;
    //Creamos la memoria compartida:
    idMemoriaCompartida = shmget(KEY, SIZE, 0666 | IPC_CREAT);
    if(idMemoriaCompartida < 0)
    {
        printf("Falla el shmget\n");
        return 1;
    }
    //Mapeamos la memoria Compartida:
    ctrl = (struct memoriaCompartida*) shmat(idMemoriaCompartida, 0, 0);
    if(ctrl <= (struct memoriaCompartida*)(0))
    {
        printf("Falla el shmat\n");
        return 1;
    }

    //Inicializacion de cosas en memoria compartida:
    for (int i = 0; i < N; i++)
    {
        ctrl->buffer[i] = 0;
    }
    ctrl->posEscritura = 0;
    ctrl->posLectura = 0;
    ctrl->cant = 0;
    
    sem_init(&(ctrl->lleno), 1, 0);
    sem_init(&(ctrl->vacio), 1, N);

    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setpshared(&attr, PTHREAD_PROCESS_SHARED);
    pthread_mutex_init(&(ctrl->mutex), &attr);

    //creo procesos consumidores y productores:

    for(int i = 0; i < 3; i++)
    {
        if(fork() == 0)
        {
            execv("./productor", NULL);
            printf("Falla creando hijo productor\n");
            return 1;
        }
    }

    for(int i = 0; i < 5; i++)
    {
        if(fork() == 0)
        {
            execv("./consumidor", NULL);
            printf("Falla creando hijo consumidor\n");
            return 1;
        }
    }
    
    for(int i = 0; i < 8; i++)
    {
        wait(NULL);
    }
    return 0;
}

