#include<iostream>
#include<vector>
#include<string>
#include<cstdlib>
#include"../include/shell.hpp"
#include"../include/parser.hpp"

using namespace std;

int builtin_cd(const std::vector<std::string>& cmd){
    const char* path;

    if(cmd.size() == 1){
        path = std::getenv("HOME");
       if(path != nullptr){
          int succ_flg = chdir(path);
          if(succ_flg == -1){
            perror("system error occurred");
            return 1;
          }
       }
       else{
        cout<<"path doesn't exists"<<endl;
        return 1;
       }
    }
    else if(cmd.size() == 2){
        path = cmd[1].c_str();
        int succ_flg = chdir(path);
        if(succ_flg == -1){
            perror("cd:path doesn't exist");
            return 1;
        }
    }
    else if(cmd.size() > 2){
        cout<<"cd:too many arguments"<<endl;
        return 1;
    }



    return 0;
}