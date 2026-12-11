#include<iostream>
#include<isstringstream>
#include"../include/parser.hpp"


comm_struct *parse_command(const std::string& command , comm_struct& args){
    std::string comm = command;
    std::isstringstream stream(command);

    std::string word;
    while(stream >> word){
        args->comp.push_back(word);
        args->arg_c++;
    }

    return args;
}
