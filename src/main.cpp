#include"../include/shell.hpp"

using namespace std;

void display_prompt(){
    cout<<"@Eren:/$ ";
}

bool is_arg_empty(const std::string& input){
    return std::all_of(input.begin() , input.end() , [](unsigned char ch){
        return isspace(ch);
    });
}

void clean_vector(std::vector<string>& vec){
    vec.clear();
}



int comm_exec_eng(comm_struct& args){
    if(args.comp.size() == 0){
        return 0;
    }

    std::vector<char *> argv;

    for(auto& arg: args.comp){
        argv.push_back(arg.data());
    }

    argv.push_back(nullptr);

    pid_t pid = fork();

    if(pid == 0){
        //child process
        //cout<<"child pid : "<<getpid()<<endl;

        //cout<<"the number of argument is "<<args.comp.size()<<endl;
        int cmd = execvp(argv[0] , &argv[0]);

        if(cmd == -1){
            cout<<"the execvp is failed due to error "<<std::strerror(errno)<<"with error code : "<<errno<<endl;
            _exit(EXIT_FAILURE);
        }
    }
    else if(pid > 0){
        //parent process
        //cout<<"the parent pid : "<<getpid()<<endl;

        int status;
        int wt_status = waitpid(pid , &status , 0);

        while(wt_status == -1){
            if(errno == EINTR){
                cout<<"the waitpid is interrupted by a signal causing the error "<<std::strerror(errno)<<"("<<errno<<")"<<endl;
                wt_status = waitpid(pid , &status , 0);
            }
            else{
                cout<<"The waitpid terminated due to error"<<std::strerror(errno)<<"(error code : "<<errno<<")"<<endl;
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
        cout<<"the fork system call failed due to error"<<std::strerror(errno)<<"with error code "<<errno<<endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

int main(void){
    comm_struct comm_args;

    string input_com = " ";

    while(input_com != "exit"){
        display_prompt();

        if(!std::getline(std::cin , input_com)){
            break;
        }

        if(is_arg_empty(input_com)){
            continue;
        }
        else if(input_com == "exit"){
            break;
        }

        clean_vector(comm_args.comp);

        bool instr = parse_command(input_com , comm_args);

        if(instr == false){
            cout<<"No command enter"<<endl;
            continue;
        }
        else{
            int succ = comm_exec_eng(comm_args);
            if(succ){
               cout<<"Command execution failed"<<endl; 
               continue;
            }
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