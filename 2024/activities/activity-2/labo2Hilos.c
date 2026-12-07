
#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>




void* funcionHilo(void* param);

int main()
{
	int i=0;
	pthread_t tid[3];
	printf("Proceso P1 (PID: %d)\n", getpid());
	for(i=0; i<3; i++){
		pthread_create(&tid[i],NULL, funcionHilo,NULL);
	}
	for(i=0; i<3; i++)
	{
		pthread_join(tid[i], NULL);
	}
	printf("Todos los procesos hijos han terminado. Proceso p1 retoma la ejecución.\n");
}


void* funcionHilo(void* param)
{
	long long suma = 0;
    for (int j = 1; j <= 100000; j++) {
		suma += j;
    }
    printf("Identificacion del del hilo hijo es %d y la identificacion del proceso creador es: %d\n", gettid(), getpid());
    pthread_exit(0);
}
