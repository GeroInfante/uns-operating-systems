#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

void* jabalina(void* arg);
void* martillo(void* arg);
void* corredor(void* arg);

sem_t corredores;
pthread_mutex_t mutexInstalaciones = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutexCorredores = PTHREAD_MUTEX_INITIALIZER;

int main()
{
    pthread_t jabalina_thread, martillo_thread, corredor_thread[3];

    sem_init(&corredores, 0, 0);

    pthread_create(&jabalina_thread, NULL, jabalina, NULL);
    pthread_create(&martillo_thread, NULL, martillo, NULL);
    pthread_create(&corredor_thread[0], NULL, corredor, NULL);
    pthread_create(&corredor_thread[1], NULL, corredor, NULL);
    pthread_create(&corredor_thread[2], NULL, corredor, NULL);


    pthread_join(jabalina_thread, NULL);
    pthread_join(martillo_thread, NULL);
    pthread_join(corredor_thread[0], NULL);
    pthread_join(corredor_thread[1], NULL);
    pthread_join(corredor_thread[2], NULL);

    return 0;
}

void* jabalina(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutexInstalaciones);
        printf("Lanzador de jabalina en instalacion\n");
        sleep(1);
        pthread_mutex_unlock(&mutexInstalaciones);
    }
}

void* martillo(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutexInstalaciones);
        printf("Lanzador de martillo en instalacion\n");
        sleep(1);
        pthread_mutex_unlock(&mutexInstalaciones);
    }
}

void* corredor(void* arg)
{
    while(1)
    {
        //Seccion de entrada:
        pthread_mutex_lock(&mutexCorredores);
        if(sem_trywait(&corredores) == -1)
        {
            pthread_mutex_lock(&mutexInstalaciones);
        }else
        {
            sem_post(&corredores);
        }
        sem_post(&corredores);
        pthread_mutex_unlock(&mutexCorredores);
        printf("Corredor en instalacion\n");
        sleep(1);
        //Seccion de salida:
        pthread_mutex_lock(&mutexCorredores);
        if(sem_trywait(&corredores) == -1)
        {
            pthread_mutex_unlock(&mutexInstalaciones);
        }else
        {
            sem_post(&corredores);
        }
        pthread_mutex_unlock(&mutexCorredores);
    }
}