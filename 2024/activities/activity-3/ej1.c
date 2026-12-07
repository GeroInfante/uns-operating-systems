#include <stdio.h>
#include <semaphore.h>
#include <pthread.h>

void* hiloAF(void* attr);
void* hiloBF(void* attr);
void* hiloCF(void* attr);

sem_t semA, semB, semC, semCantB;

void main()
{
	pthread_t hiloA, hiloB, hiloC;
	
	sem_init(&semA, 0, 1);
	sem_init(&semCantB, 0, 3);
	sem_init(&semB, 0, 0);
	sem_init(&semC, 0, 0);
	
	pthread_create(&hiloA, NULL, hiloAF, NULL);
	pthread_create(&hiloB, NULL, hiloBF, NULL);
	pthread_create(&hiloC, NULL, hiloCF, NULL);
	
	
	pthread_join(hiloA, NULL);
	pthread_join(hiloB, NULL);
	pthread_join(hiloC, NULL);
}

void* hiloAF(void* attr)
{
	while(1)
	{
		sem_wait(&semA);
		printf("A");
		sem_post(&semB);
		sem_post(&semC);
	}
}

void* hiloBF(void* attr)
{
	while(1)
	{
		sem_wait(&semCantB);
		sem_wait(&semB);
		printf("B");
		sem_post(&semA);
	}
}

void* hiloCF(void* attr)
{
	while(1)
	{
		sem_wait(&semC);
		sem_wait(&semC);
		sem_wait(&semC);
		sem_wait(&semC);
		printf("C");
		sem_wait(&semB);
		sem_post(&semCantB);
		sem_post(&semCantB);
		sem_post(&semCantB);
		sem_post(&semA);
	}
}

