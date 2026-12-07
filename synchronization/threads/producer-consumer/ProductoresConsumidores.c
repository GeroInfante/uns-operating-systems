#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 20

struct buffer_est{
    int buffer[N];
    int posLectura;
    int posEscritura;
    int cant;
};

void* productor (void* arg);
void* consumidor (void* arg);

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
sem_t lleno, vacio;

struct buffer_est buffer;

int main()
{
    pthread_t productorH[3];
    pthread_t consumidorH[3];

    buffer.posEscritura = 0;
    buffer.posLectura = 0;
    buffer.cant = 0;
    for(int i =0 ; i<N; i++)
    {
        buffer.buffer[i] = 0;
    }

    sem_init(&lleno, 0, 0);
    sem_init(&vacio, 0, N);



    for (int i = 0; i < 3; i++)
    {
        pthread_create(&productorH[i], NULL, productor, NULL);
        pthread_create(&consumidorH[i], NULL, consumidor, NULL);
    }


    for(int i = 0 ; i<3; i++)
    {
        pthread_join(productorH[i], NULL);
        pthread_join(consumidorH[i], NULL);
    }
    
    return 0;
}


void* productor (void* arg)
{
    int produccion = 0;
    while(1)
    {
        sem_wait(&vacio);
        printf("Productor produce valor: %d\n", produccion = rand() % 101);
        pthread_mutex_lock(&mutex);
        printf("Productor agrega al buffer\n");
        buffer.buffer[buffer.posEscritura] = produccion;
        buffer.posEscritura = (buffer.posEscritura + 1) % N;
        buffer.cant++;
        printf("Cantidad de elementos en buffer: %d\n", buffer.cant);
        sleep(1);
        pthread_mutex_unlock(&mutex);
        sem_post(&lleno);
    }
}

void* consumidor (void* arg)
{
    int consumo = 0;
    while(1)
    {
        sem_wait(&lleno);
        pthread_mutex_lock(&mutex);
        consumo = buffer.buffer[buffer.posLectura];
        buffer.posLectura = (buffer.posLectura + 1) % N;
        buffer.cant--;
        printf("Cantidad de elementos en buffer: %d\n", buffer.cant);
        printf("Consumidor consume: %d\n", consumo);
        sleep(1);
        pthread_mutex_unlock(&mutex);
        sem_post(&vacio);
    }
}