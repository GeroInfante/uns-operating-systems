#include <semaphore.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define N 20
#define KEY ((key_t)(1234))
#define SIZE sizeof(struct memoriaCompartida)

struct memoriaCompartida{
    int buffer[N];
    int posLectura;
    int posEscritura;
    int cant;

    sem_t lleno, vacio;
    pthread_mutex_t mutex;
};