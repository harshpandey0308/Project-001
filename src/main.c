#include"../include/shell.h"

int main(int argc , char *argv[]){

    if(argc < 2){
        printf("No command is stated so the process is going to abort.");
        return EXIT_FAILURE;
    }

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

        while(wt_status == -1){
            if(errno == EINTR){
                printf("the waitpid is interrupted by a signal causing the error %s(%d).\n",strerror(errno) , errno);
                wt_status = waitpid(pid , &status , 0);
            }
            else{
                printf("The waitpid terminated due to error %s (error code : %d).\n",strerror(errno) , errno);
                return EXIT_FAILURE;
            }
        }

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

        
    }
    else{
        //fork failed

        printf("the fork system call failed due to error %s with error code %d.\n",strerror(errno) , errno);
        return EXIT_FAILURE;
    }

    return 0;
}




/*
string in_com = " ";
while(in_com != "exit"){
    display_prompt();
    
    if(!std::getline(std::cin , in_com)){
      break;
    }

    if(is_empty(in_com)){
      continue;
    }
    else if(in_com == "exit"){
       break;
    }

    bool pars_succ = parse_comm(string in_com);

    if(pars_succ){
      com_exe_eng(char *arg[]);    
    }
    else{
       cout<<"Invalid command"<<endl;
    }
    
}

*/