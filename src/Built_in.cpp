#include"Built_in.hpp"
#include"echo.hpp"


using namespace std;

char **env;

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


int builtin_export(const std::vector<std::string>& cmd){
    if(cmd.size() == 1){
        env = environ;
        while(*env != nullptr){
            cout<<*env<<'\n';
            env++;
        }
    }
    else{
        for(size_t j=1 ; j<cmd.size() ; j++){
            unsigned int pos = cmd[j].find("=");
            if(pos != std::string::npos){
                std::string name = cmd[j].substr(0 , pos);
                std::string value = cmd[j].substr(pos+1);

                if(name.empty()){
                    return 1;
                }
                
                const char* name_env = name.c_str();
                
                if(value.empty()){
                    int _env = setenv(name_env , "" , 1);
                    if(_env == -1){
                        cerr<<"environment variable export failed"<<'\n';
                        return 1;
                    }
                }

                const char* value_env = value.c_str();

                if(isalpha((unsigned char)name_env[0]) || name_env[0] == '_'){
                    int i=1;
                    int n = strlen(name_env);
                    while(i < n && (isalnum((unsigned char)name_env[i]) || name_env[i] == '_')){
                        i++; 
                    }
                    
                    if(i == n){
                        int env_ = setenv(name_env , value_env , 1);
                        if(env_ == -1){
                           cerr<<"Setting environment failed"<<'\n';
                           return 1;
                        }
                    }
                    else{
                        cerr<<name_env<<" is invalid command"<<'\n';
                        return 1;
                    }
                }
                else{
                    return 1;
                }
            }
            else{
                return 1;
            }
        }  

    }
    

    return 0;
}

int builtin_unset(std::vector<std::string>& cmd_args){
    if(cmd_args.size() < 2){
        return 0;
    }
    else if(cmd_args.size() > 1){
        
        for(long unsigned int i=1 ; i<cmd_args.size() ; i++){
            const char *var1 = cmd_args[i].c_str();
            if(isalpha((unsigned char)var1[0]) || var1[0] == '_'){
                int j=1;
                int n = strlen(var1);
                while(j<n && (isalnum((unsigned char)var1[j]) || var1[j] == '_')){
                    j++;
                }

                if(j == n){
                    int unset_env = unsetenv(var1);
                    if(unset_env == -1){
                        cerr<<"unset failed"<<'\n';
                        return -1;
                    }
                    else{
                        continue;
                    }
                    
                }
                else{
                    cerr<<"Invalid environment variable "<<'\n';
                }
            }
            else{
                cerr<<"Invalid environment variable"<<'\n';
            }
        }
    }
    return 0;
}


int builtin_echo(std::vector<std::string>& args){
    std::string expand_var =  var_Expansion(args[1]);

    cout<<expand_var<<'\n';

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



while(environ != NULL){
    cout<<*environ++<<'\n';
}

*/