#include<iostream>
#include<vector>
#include<string>

int var_Expansion(std::string& args){
    unsigned int n = args.size();

    unsigned int i;
    for(i=0 ; i<n ; i++){
        if(args[i] == '$'){
            unsigned int j = i;
            unsigned int del_pos = args.find('/');

            if(del_pos == std::string::npos){
              cerr<<"invalid position"<<'\n';
            }

            j++;
            std::string var1;
            if(std::isalpha((unsigned char)args[j]) || args[j] == '_'){
                var1.push_back(args[j]);
                j++;
                while(j<n &&(std::alnum((unsigned char)args[j]) || args[j] == '_')){
                    var1.push_back(args[j]);
                    j++;
                }
            }

            if(j != del_pos){
                cerr<<"Invalid variable name"<<'\n';
            }


            unsigned int var_len = var1.size();
            args.replace(i , var_len , var1);
        }
    }
}