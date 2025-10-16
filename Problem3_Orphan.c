#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>



int main(){

    pid_t pid = fork();

    if(pid < 0){
        perror("fork failed");
        exit(1);
    }
    else if(pid == 0){
        printf("Child process (PID %d), Parent process (PID %d)\n",getpid(), getppid());
        while(1){
            sleep(1);
            printf("Parent process (PID %d)\n",getppid());
        }
    } else{
        printf("Parent process (PID %d), Child process (PID %d)\n", getpid(), pid);
        exit(0);
    }
    return 0;
}