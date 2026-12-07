#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <pthread.h>

void* hombre(void* arg);
void* mujer(void* arg);

sem_t bano, hombres, mujeres;
pthread_mutex_t mutexHombre = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutexMujer = PTHREAD_MUTEX_INITIALIZER;

int main(int artvc, char* argv[])
{
    pthread_t hombreH[10];
    pthread_t mujerH[10];

    sem_init(&bano, 0, 1);
    sem_init(&hombres, 0, 0);
    sem_init(&mujeres, 0, 0);

    //Creo los hilos:
    for(int i = 0; i < 10; i++)
    {
        pthread_create(&mujerH[i], NULL, mujer, NULL);
        pthread_create(&hombreH[i], NULL, hombre, NULL);
    }

    for(int i = 0; i < 10; i++)
    {
        pthread_join(hombreH[i], NULL);
        pthread_join(mujerH[i], NULL);
    }

    return 0;
}

void* hombre(void* arg)
{
    while(1)
    {
        //Seccion de entrada:
        pthread_mutex_lock(&mutexHombre);
        if(sem_trywait(&hombres) == -1)
        {
            sem_wait(&bano);
        }else
        {
            sem_post(&hombres);
        }
        sem_post(&hombres);
        pthread_mutex_unlock(&mutexHombre);
        //Cierre seccion de entrada;
        printf("Hombre en el baño\n");
        sleep(1);
        //Seccion de salida:
        pthread_mutex_lock(&mutexHombre);
        if(sem_trywait(&hombres) == -1)
        {
            sem_post(&bano);
        }else
        {
            sem_post(&hombres);
            printf("Hombre salio\n");
        }
        sleep(5);
        pthread_mutex_unlock(&mutexHombre);
        //Cierre seccion de salida;
    }   
}

void* mujer(void* arg)
{
    while(1)
    {       
        //Seccion de entrada:
        pthread_mutex_lock(&mutexMujer);
        if(sem_trywait(&mujeres) == -1)
        {
            printf("Mujer esperando\n");
            sem_wait(&bano);
        }else
        {
            sem_post(&mujeres);
        }
        sem_post(&mujeres);
        pthread_mutex_unlock(&mutexMujer);
        //Cierre seccion de entrada;
        printf("Mujer en el baño\n");
        sleep(1);
        //Seccion de salida:
        pthread_mutex_lock(&mutexMujer);
        if(sem_trywait(&mujeres) == -1)
        {
            sem_post(&bano);
        }else
        {
            sem_post(&mujeres);
        }
        sleep(5);
        pthread_mutex_unlock(&mutexMujer);
        //Cierre seccion de salida;
    }   
}