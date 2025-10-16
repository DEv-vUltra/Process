#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(){
    int status;
    printf("Before fork\n");
    pid_t parent_pid;

    parent_pid  = fork();

    if(parent_pid < 0){
        perror("fork failed");
        return 1;
    } else if(parent_pid == 0){
        printf("\n");
        printf(" ===================== This is the CHILD process =====================\n");
        printf("This is child process. My PID = %d\n", getpid());
        exit(10);
    } else{
        wait(&status);
        printf("\n");   
        printf(" ===================== This is the PARENT process =====================\n");
        printf("This is parent process. My PID = %d. My child PID = %d. My parent's PID = %d\n", getpid(), parent_pid);
                
        if(WIFEXITED(status)){
            printf("Child process exit with normal termination status %d\n", WEXITSTATUS(status));
            // WIFEXITED() cho phép trả về true nếu tiến trình con kết thúc bình thường     
        }
        else if(WIFSIGNALED(status)){
            printf("killed by signal, value = %d\n",WTERMSIG(status));
            //WIFSIGNAL() cho phép trả về true nếu tiến trình con bị giết bởi tín hiệu
            //WTERMSIG() cho phép trả về  số tín hiệu khi tiến trình con kết thúc
        }
        else{
            printf("Wait failed\n");
        }
    }
    printf("Both process continue here.\n\n");
    return 0;
}