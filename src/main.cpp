#include"../include/shell.hpp"

void display_prompt(){
    cout<<"@Eren:/$";
}

bool is_empty(const string& input){
    return std::all_of(input.begin() , input.end() , [](unsigned char ch){
        return isspace(ch);
    });
}

void comm_exec_eng(const comm_struct& args){
    if(args.arg_c == 0){
        return;
    }

    std::vector<char *> argv;

    for(auto& arg: args){
        argv.push_back(arg.comp.data());
    }

    argv.push_back(nullptr);

    pid_t pid = fork();

    if(pid == 0){
        //child process
        cout<<"child pid : "<<getpid()<<endl;

        cout<<"the number of argument is "<<arg_count<<endl;
        int cmd = execvp();

        if(cmd == -1){
            cout<<"the execvp is failed due to error "<<strerror(errno)<<"with error code : "<<errno<<endl;
            _exit(EXIT_FAILURE);
        }
    }
    else if(pid > 0){
        //parent process
        cout<<"the parent pid : "<<getpid()<<endl;

        int status;
        int wt_status = waitpid(pid , &status , 0);

        while(wt_status == -1){
            if(errno == EINTR){
                cout<<"the waitpid is interrupted by a signal causing the error "<<strerror(errno)<<"("<<errno<<")"<<endl;
                wt_status = waitpid(pid , &status , 0);
            }
            else{
                cout<<"The waitpid terminated due to error"<<strerror(errno)<<"(error code : "<<errno<<")"<<endl;
                return EXIT_FAILURE;
            }
        }

        if(wt_status > 0){
            if(WIFEXITED(status)){
                int exit_code = WEXITSTATUS(status);
                cout<<"child exited normally with exit code : "<<exit_code<<endl;
            }
            else if(WIFSIGNALED(status)){
                int sig_code = WTERMSIG(status);

                cout<<"child is terminated by a signal and its signal number : "<<sig_code<<endl;
            }
            else if(WIFSTOPPED(status)){
                int stop_sig = WSTOPSIG(status);
                cout<<"child is stopped due to a stop signal : "<<stop_sig<<endl;
            }
        }

        
    }
    else{
        //fork failed

        cout<<"the fork system call failed due to error"<<strerror(errno)<<"with error code "<<errno<<endl;
        return EXIT_FAILURE;
    }
}

int main(void){
    comm_struct comm_args;

    string input_com = " ";

    while(input_com != "exit"){
        display_prompt();

        if(!std::getline(std::cin , input_com)){
            break;
        }

        if(is_empty(input_com)){
            continue;
        }
        else if(input_com == "exit"){
            break;
        }

        comm_struct instr = parse_command(input_com , &comm_args);

        if(instr == NULL){
            cout<<"Invalid command, TRY other commands"<<endl;
            continue;
        }
        else{
            com_exe_eng(comm_args);
        }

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