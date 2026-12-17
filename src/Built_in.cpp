#include"../include/Built_in.hpp"

using namespace std;

std::string get_current_directory(){
    const long unsigned int buf_size = 1024;
    char path_buf[buf_size] = "";

    if(getcwd(path_buf , buf_size) == nullptr){
        perror("pwd");
        return "";
    }

    std::string dir;

    dir = path_buf;

    return dir;
}

int builtin_cd(std::vector<std::string>& cmd){
    const char* path;

    if(cmd.size() == 1){
        path = std::getenv("HOME");
       if(path != nullptr){
          int succ_flg = chdir(path);
          if(succ_flg == -1){
            perror("cd");
            return 1;
          }
       }
       else{
        cerr<<"cd: HOME not set"<<endl;
        return 1;
       }
    }
    else if(cmd.size() == 2){
        path = cmd[1].c_str();
        int succ_flg = chdir(path);
        if(succ_flg == -1){
            perror("cd");
            return 1;
        }
    }
    else if(cmd.size() > 2){
        cerr<<"cd:too many arguments"<<endl;
        return 1;
    }
    return 0;
}

int builtin_pwd(){
    //current working directory
    std::string dir = get_current_directory();

    if(dir == ""){
        return 1;
    }

    cout<<dir<<'\n';
    return 0;
}


/*
########### COMMAND DISPATCHER ##############

if(is_built_in(comm_args.comp[0])){
    int builtin_succ = builtin_cd(comm_args.comp);
        if(builtin_succ == 1){
            cerr<<"cmd failed to execute"<<'\n';
            continue;
        }
}
else{
    int succ = comm_exec_eng(comm_args);
    if(succ){
        cout<<"Command execution failed"<<endl; 
        continue;
    }
}

*/