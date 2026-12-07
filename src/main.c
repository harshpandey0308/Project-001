#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>
#include<stdlib.h>
#include<sys/wait.h>

int main(int argc , char *argv[]){
    pid_t pid = fork();

    if(pid == 0){
        //child process
        printf("child pid : %d\n",getpid());

        printf("the number of argument is %d\n",argc);
        int cmd = execvp(argv[1] , &argv[1]);

        if(cmd == -1){
            printf("the execvp is failed due to error %s with error code : %d\n", strerror(errno) , errno);
            _exit(EXIT_FAILURE);
        }
    }
    else if(pid > 0){
        //parent process
        printf("the parent pid : %d\n",getpid());

        int status;

        int wt_status = waitpid(pid , &status , 0);

        if(wt_status > 0){
            if(WIFEXITED(status)){
                int exit_code = WEXITSTATUS(status);
                printf("child exited normally with exit code : %d\n",exit_code);
            }
            else if(WIFSIGNALED(status)){
                int sig_code = WTERMSIG(status);

                printf("child is terminated by a signal and its signal number : %d\n",sig_code);
            }
            else if(WIFSTOPPED(status)){
                int stop_sig = WSTOPSIG(status);
                printf("child is stopped due to a stop signal : %d\n",stop_sig);
            }
        }
        else if(wt_status == -1){
            printf("the waitpid is failed due to %s with error code : %d.\n",strerror(errno) , errno);
            _exit(EXIT_FAILURE);
        }
    }
    else{
        //fork failed

        printf("the fork system call failed due to error %s with error code %d.\n",strerror(errno) , errno);
        _exit(EXIT_FAILURE);
    }



    return 0;
}