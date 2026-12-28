#include"shell.hpp"
#include"Built_in.hpp"

using namespace std;

void display_prompt(){
    std::string cur_dir = get_current_directory();
    if(cur_dir == ""){
        cerr<<"Directory not available"<<endl;
        cout<<"@Eren:"<<"$ ";
        return;
    }

    const char * home = std::getenv("HOME");
    unsigned int len = strlen(home);
    
    size_t pos = cur_dir.find(home);
    if(pos != std::string::npos){
        cur_dir.replace(pos , len , "~");
    }

    
    cout<<"@Eren:"<<cur_dir<<"$ ";
}

bool is_arg_empty(const std::string& input){
    return std::all_of(input.begin() , input.end() , [](unsigned char ch){
        return isspace(ch);
    });
}

void clean_vector(std::vector<string>& vec){
    vec.clear();
}

bool is_built_in(const std::string& cmd){
    if(cmd == "cd" || cmd == "exit" || cmd == "pwd" || cmd == "export" || cmd == "unset" || cmd == "echo"){
        return true;
    }

    return false;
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
                //cout<<"child exited normally with exit code : "<<exit_code<<endl;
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


COMM_STAT command_Dispatcher(comm_struct& cmd){
    if(cmd.comp.size() == 0){
        return COMM_STAT::FAILURE;
    }
    if(is_built_in(cmd.comp[0])){
        int builtin_succ;
        if(cmd.comp[0] == "cd"){
          builtin_succ = builtin_cd(cmd.comp);
        }
        else if(cmd.comp[0] == "pwd"){
            builtin_succ = builtin_pwd();
        }
        else if(cmd.comp[0] == "exit"){
            return COMM_STAT::EXIT_REQUESTED;
        }
        else if(cmd.comp[0] == "export"){
            builtin_succ = builtin_export(cmd.comp);
        }
        else if(cmd.comp[0] == "unset"){
            builtin_succ = builtin_unset(cmd.comp);
        }
        else if(cmd.comp[0] == "echo"){
            builtin_succ = builtin_echo(cmd.comp);
        }
        else{
            cout<<"No commands in the terminal"<<endl;
            return COMM_STAT::FAILURE;
        }
         
        if(builtin_succ != 0){
            cerr<<cmd.comp[0]<<": cmd failed to execute"<<'\n';
            return COMM_STAT::FAILURE;
        }
    }
    else{
        int succ = comm_exec_eng(cmd);
        if(succ){
            cout<<"Command execution failed"<<endl;
            return COMM_STAT::FAILURE;
        }
    }

    return COMM_STAT::SUCCESS;
}

int main(void){
    comm_struct comm_args;

    string input_com = " ";

    COMM_STAT status = COMM_STAT::SUCCESS;

    while(status != COMM_STAT::EXIT_REQUESTED){
        display_prompt();

        if(!std::getline(std::cin , input_com)){
            break;
        }

        if(is_arg_empty(input_com)){
            continue;
        }

        clean_vector(comm_args.comp);

        bool instr = parse_command(input_com , comm_args);

        if(instr == false){
            cout<<"No command enter"<<endl;
            continue;
        }
        else{
            status = command_Dispatcher(comm_args);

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