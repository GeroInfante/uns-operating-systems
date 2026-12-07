#include <semaphore.h>

#define KEY ((key_t) (1234))
#define SEGSIZE sizeof(struct shmem_data)

struct shmem_data{
	int matriz[9][9];
    int cumpleFilas;
    int cumpleColumnas;
    int cumpleBloques;
};
