#include<iostream>
#include<vector>
#include<string>
#include<cctype>
#include"echo.hpp"


std::string var_Expansion(std::string& args){
    unsigned int n = args.size();

    std::string str;
    unsigned int i;
    for(i=0 ; i<n ; i++){
        if(args[i] == '$'){
            unsigned int j = i;

            j++;
            std::string var1;
            if(j<n && (std::isalpha((unsigned char)args[j]) || args[j] == '_')){
                var1.push_back(args[j]);
                j++;
                while(j<n &&(std::isalnum((unsigned char)args[j]) || args[j] == '_')){
                    var1.push_back(args[j]);
                    j++;
                }
            }

            const char *path = getenv(var1.c_str());
            if(path == nullptr){
               path = "";
            }

            std::string value(path);

            unsigned int value_len = value.size();
            str += value;
            
            i = j;
            i--;
        }
        else{
            str.push_back(args[i]);
        }
    }
    
    return str;
}