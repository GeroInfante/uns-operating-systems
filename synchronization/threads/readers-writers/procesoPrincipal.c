#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/types.h>
#define _GNU_SOURCE
sem_t lectores;
pthread_mutex_t mutexEscritura = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutexLectores = PTHREAD_MUTEX_INITIALIZER;
FILE* fichero;


void* lector(void* arg);
void* escritor(void* arg);

int main()
{   
    pthread_t escritoresH[2], lectoresH[5];
    fichero = fopen("buffer.txt", "r+");

    //Inicializacion de lectores:
    sem_init(&lectores, 0, 0);

    pthread_create(&escritoresH[0], NULL, escritor, NULL);
    pthread_create(&escritoresH[1], NULL, escritor, NULL);

    for(int i=0; i<5; i++)
    {
        pthread_create(&lectoresH[i], NULL, lector, NULL);
    }
    for(int i=0; i<5; i++)
    {
        pthread_join(lectoresH[i], NULL);
    }
    pthread_join(lectoresH[0], NULL);
    pthread_join(lectoresH[1], NULL);
    fclose(fichero);
    return 0;
}

void* escritor(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutexEscritura);
        printf("Escribiendo en buffer\n");
        char string[50] = "ESTOY ESCRIBIENDO EN EL BUFFER\n";
        fputs(string, fichero);
        sleep(1);
        pthread_mutex_unlock(&mutexEscritura);
    }

    exit(1);
}

void* lector(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutexLectores);
        if(sem_trywait(&lectores) == -1)
        {//Primer lector, pelea con los escritores para leer el buffer
            pthread_mutex_lock(&mutexEscritura);
        }else{
            sem_post(&lectores);
        }   
        sem_post(&lectores);
        pthread_mutex_unlock(&mutexLectores);
        printf("Leyendo buffer pid: %d\n", gettid());
        sleep(1);
        pthread_mutex_lock(&mutexLectores);
        if(sem_trywait(&lectores) == -1)
        {
            pthread_mutex_unlock(&mutexEscritura);
        }else{
            sem_post(&lectores);
        }
        pthread_mutex_unlock(&mutexLectores);
    }

    exit(1);
}