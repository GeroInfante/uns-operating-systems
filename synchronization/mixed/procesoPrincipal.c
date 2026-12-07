#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>

struct mensaje
{
    long tipo;
    int N;
    unsigned long long resultado;
};

struct mensajeSincronizacion
{
   long tipo;
   int confirmacion; 
};


#define KEY1 ((key_t)(1234))
#define KEY2 ((key_t)(5678))
#define SIZEMSJ sizeof(struct mensaje) - sizeof(long)
#define SIZSINC sizeof(struct mensajeSincronizacion) - sizeof(long)

void* operacion1(void* arg);
void* operacion2(void* arg);
void* operacion3(void* arg);
void* operacion4(void* arg);
void cliente();



int queueRecursos, queueMensajes;
int main()
{
    //Creo las dos colas para la comunicacion y sincronizacion de los hilos
    queueRecursos = msgget(KEY1, 0666 | IPC_CREAT);
    if (queueRecursos == -1) {
        perror("Error creando la cola de recursos\n");
        exit(EXIT_FAILURE);
    }
    printf("ColaRecursos: %d\n", queueRecursos);
    
    queueMensajes = msgget(KEY2, 0666 | IPC_CREAT);
    if(queueMensajes == -1)
    {
        perror("Error creando la cola de mensajes\n");
        exit(EXIT_FAILURE);
    }
    printf("ColaMensajes: %d\n\n", queueMensajes);
    
    //Inicializo cola de recursos libres:
    struct mensajeSincronizacion sincro;
    sincro.confirmacion = 1;
   
    sincro.tipo = 1;
    msgsnd(queueRecursos, &sincro, SIZSINC, 0);
    sincro.tipo = 2;
    msgsnd(queueRecursos, &sincro, SIZSINC, 0);
    sincro.tipo = 3;
    msgsnd(queueRecursos, &sincro, SIZSINC, 0);
    sincro.tipo = 4;
    msgsnd(queueRecursos, &sincro, SIZSINC, 0);
    

    //Creo los hilos
    pthread_t hilo1, hilo2, hijo3, hijo4;
    pthread_create(&hilo1, NULL, operacion1, NULL);
    pthread_create(&hilo2, NULL, operacion2, NULL);
    pthread_create(&hijo3, NULL, operacion3, NULL);
    pthread_create(&hijo4, NULL, operacion4, NULL);


    //Creo clientes:
    for(int i = 0; i < 10; i++)
    {
        if(fork() == 0)
        {
            cliente();
            exit(0);
        }
    }

    wait(NULL);

    //Espero a que terminen los hilos
    pthread_join(hilo1, NULL);
    pthread_join(hilo2, NULL);
    pthread_join(hijo3, NULL);
    pthread_join(hijo4, NULL);

    return 0;
}

void cliente()
{
    queueRecursos = msgget(KEY1, 0666);
    if (queueRecursos == -1) {
        perror("Error conectando cola de recursos\n");
        exit(EXIT_FAILURE);
    }
    
    queueMensajes = msgget(KEY2, 0666);
    if(queueMensajes == -1)
    {
        perror("Error conectando cola de mensajes\n");
        exit(EXIT_FAILURE);
    }

    struct mensaje msj;
    struct mensajeSincronizacion sincro;
    
    srand(getpid());
    int tipoOp = rand() % 4 + 1;
    int tipoEspera = tipoOp + 4;

    msj.resultado = 0;
    msj.N = rand() % 10;
    msj.tipo = tipoOp;

    sincro.tipo = tipoOp;
    sincro.confirmacion = 1;

    for(int i = 0; i < 100; i++)
    {
        msj.resultado = 0;
        msj.tipo = tipoOp;
        if(msgrcv(queueRecursos, &sincro, SIZSINC, tipoOp, 0) == -1)
        {
            perror("Error al recibir mensaje Para mandar mensaje\n");
            exit(1);
        }
        
        if(msgsnd(queueMensajes, &msj, SIZEMSJ, 0) == -1)
        {
            perror("Error al enviar mensaje\n");
            exit(1);
        }
        //Espero a que el servidor responda:
        msgrcv(queueMensajes, &msj, SIZEMSJ, tipoEspera, 0);
        printf("RESULTADO op%ld es: %llu con iteraciones: %d proceso: %d\n", msj.tipo-4, msj.resultado, msj.N, getpid());

        if(msgsnd(queueRecursos, &sincro, SIZSINC, 0) == -1)
        {
            perror("Error al enviar mensaje\n");
            exit(1);
        }
        sleep(1);
    }
    exit(0);
}

void* operacion1(void* arg)
{
    struct mensaje msj;
    msj.resultado = 0;

    while(1)
    {
        if(msgrcv(queueMensajes, &msj, SIZEMSJ, 1, 0) == -1)
        {
            perror("Error al recibir mensaje\n");
            exit(1);
        }
        
        for(int i = 0; i < msj.N*2; i++)
        {
            if(i % 2 == 0)
            {
                msj.resultado += i;
            }
        }
        msj.tipo = 5;
        if(msgsnd(queueMensajes, &msj, SIZEMSJ, 0) == -1)
        {//Retorno el valor de la operacion
            perror("Error al enviar mensaje\n");
            exit(1);
        }  

    }
    pthread_exit(NULL);
}

void* operacion2(void* arg)
{
    struct mensaje msj;
    msj.resultado = 0;

    while(1)
    {
        if(msgrcv(queueMensajes, &msj, SIZEMSJ, 2, 0) == -1)
        {
            perror("Error al recibir mensaje");
            exit(1);
        }
        
        for(int i = 0; i <= msj.N; i++)
        {
            if(i == 0)
                msj.resultado = 1;
            else
                msj.resultado *= i;
        }
        msj.tipo = 6;
        if(msgsnd(queueMensajes, &msj, SIZEMSJ, 0) == -1)
        {//Retorno el valor de la operacion
            perror("Error al enviar mensaje\n");
            exit(1);
        }

    }
    pthread_exit(NULL);
}

void* operacion3(void* arg)
{
    struct mensaje msj;
    msj.resultado = 0;
    while(1)
    {
        if(msgrcv(queueMensajes, &msj, SIZEMSJ, 3, 0) == -1)
        {
            perror("Error al recibir mensaje");
            exit(1);
        }
        
        for(int i = 0; i < msj.N; i++)
        {
            msj.resultado += 1 << i;
        }
        msj.tipo = 7;
        if(msgsnd(queueMensajes, &msj, SIZEMSJ, 0) == -1)
        {//Retorno el valor de la operacion
            perror("Error al enviar mensaje\n");
            exit(1);
        }
    }
}

void* operacion4(void* arg)
{
    struct mensaje msj;
    msj.resultado = 0;
    while(1)
    {
        if(msgrcv(queueMensajes, &msj, SIZEMSJ, 4, 0) == -1)
        {
            perror("Error al recibir mensaje");
            exit(1);
        }
        
        for(int i = 0; i < msj.N*2; i++)
        {
            if(i % 2 == 1)
            {
                msj.resultado += i;
            }
        }
        msj.tipo = 8;
        if(msgsnd(queueMensajes, &msj, SIZEMSJ, 0) == -1)
        {//Retorno el valor de la operacion
            perror("Error al enviar mensaje\n");
            exit(1);
        }
    }
}