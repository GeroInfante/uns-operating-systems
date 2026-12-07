#include <semaphore.h>

#define KEY ((key_t) (1234))
#define SEGSIZE sizeof(struct shmem_data)

struct shmem_data{
	int valor;
	sem_t semA, semB;
};
