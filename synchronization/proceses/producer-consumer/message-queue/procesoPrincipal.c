#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define KEY ((key_t)(1234))
#define SIZE sizeof(struct mensaje) - sizeof(long)
#define VACIO 1
#define LLENO 2
#define MUTEX 3
#define N 10
struct mensaje{
    long tipo;
    int confirmacion;
};

void productor();
void consumidor();

int main()
{
    int queueId;
    //Creamos la cola de mensajes:
    queueId = msgget(KEY, 0666 | IPC_CREAT); 
    struct mensaje msj;

    //VACIO inicializado en 20
    msj.tipo = VACIO;
    msj.confirmacion = 1;
    for(int i = 0; i < N; i++)
    {
        if(msgsnd(queueId, &msj, SIZE, 0) == -1)
        {
            printf("error en enviado\n");
            exit(1);
        }
    }

    msj.tipo = MUTEX;
    if(msgsnd(queueId, &msj, SIZE, 0) == -1)
    {
        printf("error en enviado\n");
        exit(1);
    }


    //Creo procesos consumidores y productores:
    if(fork() == 0){
        productor();
        printf("Error al crear productor\n");
    }
    if(fork() == 0){
        consumidor();
        printf("Error al crear productor\n");
    }
    wait(NULL);
    wait(NULL);
    return 0;
}

void productor()
{
    int queueId;
    //Conectarme a la cola:
    queueId = msgget(KEY, 0666);
    struct mensaje msj;

    while(1)
    {
        if(msgrcv(queueId, &msj, SIZE, VACIO, 0) == -1)
        {
            printf("error en recivido vacio productor\n");
            exit(1);
        }
        printf("Produciendo pid :%d\n", getpid());
        if(msgrcv(queueId, &msj, SIZE, MUTEX, 0) == -1)
        {
            printf("error en recivido mutex productor\n");
            exit(1);
        }
        printf("AGREGA  pid :%d\n", getpid());
        sleep(1);
        msj.tipo = MUTEX;
        if(msgsnd(queueId, &msj, SIZE, 0) == -1)
        {
            printf("error en envio mutex productor\n");
            exit(1);
        }
        msj.tipo = LLENO;
        if(msgsnd(queueId, &msj, SIZE, 0) == -1)
        {
            printf("error en envio lleno productor\n");
            exit(1);
        }
    }
}


void consumidor()
{
    //Conectarse a la cola:
    int queueId;
    queueId = msgget(KEY, 0666);
    struct mensaje msj;

    while(1)
    {
        if(msgrcv(queueId, &msj, SIZE, LLENO, 0) == -1)
        {
            printf("error en recivido vacio productor\n");
            exit(1);
        }
        if(msgrcv(queueId, &msj, SIZE, MUTEX, 0) == -1)
        {
            printf("error en recivido vacio productor\n");
            exit(1);
        }
        printf("CONSUMIDOR pid: %d consumiendo\n", getpid());
        sleep(1);

        msj.tipo = MUTEX;
        if(msgsnd(queueId, &msj, SIZE, 0) == -1)
        {
            printf("error en envio mutex productor\n");
            exit(1);
        }
        msj.tipo = VACIO;
        if(msgsnd(queueId, &msj, SIZE, 0) == -1)
        {
            printf("error en envio lleno productor\n");
            exit(1);
        }
    }

}


