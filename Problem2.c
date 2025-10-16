#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>




int main(){
    setenv("MY_COMMAND", "ls", 1);
    pid_t pid = fork();

    if(pid < 0){
        perror("fork failed");
        exit(1);

    } else if(pid == 0){
        // Child process
        char *value = getenv("MY_COMMAND");
        if (value == NULL){
            printf("Variables are not found in MY_COMMAND\n");
            exit(1);
        }

        printf("Child process see MY_COMMAND = %s\n", value);
        execlp(value, value, NULL);

        perror("execlp error");
        exit(1);
    } else{
        char *value = getenv("MY_COMMAND");
        printf("Parent process see MY_COMMAND = %s\n",value);
        
        wait(NULL);
        printf("Child process has completed\n");
    }
    return 0;
}

