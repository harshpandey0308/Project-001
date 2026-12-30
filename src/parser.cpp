#include<iostream>
#include<sstream>
#include<string>
#include"parser.hpp"

void clear_prev_ARGS(comm_struct& args){
    args.comp.clear();
}

void _init_ARGS_STATE(comm_struct& args){
    args.ARGS_STATE::NORMAL;
}

bool parse_command(const std::string& command , comm_struct& args){
    /*std::istringstream stream(command);

    std::string word;
    while(stream >> word){
        args.comp.push_back(word);
    }

    if(args.comp.size() > 0){
        return true;
    }

    return false;*/

    size_t pos = command.find(" ");

    if(pos != std::string::npos){
       args.comp[0] = command::substr(0 , pos-1);
    }

    unsigned long int length = command.length();

    pos++;
    while(pos != length){
        if(command[pos] == '\''){
            args.ARGS_STATE::SINGLE_QUOTED;
            size_t quote_end = command.find('\'' , pos + 1);

            if(quote_end != std::string::npos){
                args.comp[1] = command::substr(pos + 1 , quote_end - pos);
            }
        }
        args.ARGS_STATE::NORMAL;

        if()
    }
}
