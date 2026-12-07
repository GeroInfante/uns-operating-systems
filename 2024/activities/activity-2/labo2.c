#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int i;
    
    // Proceso p1
    printf("Proceso P1 (PID: %d)\n", getpid());

    // Creación de los 3 procesos hijos p2, p3, p4
    for (i = 0; i < 3; i++) {
        pid = fork();
        if(pid == 0){
            printf("Proceso hijo en ejecución con PID: %d\n", getpid());
            long long suma = 0;
            for (int j = 1; j <= 100000; j++) {
                suma += j;
            }
            sleep(2);
            exit(0);
        }else
        {
            wait(NULL);
            printf("Proceso padre (PID: %d)\n", getpid());
        }
    }
    // Retoma la ejecución p1
    printf("Todos los procesos hijos han terminado. Proceso p1 retoma la ejecución.\n");
    

    return 0;
}
