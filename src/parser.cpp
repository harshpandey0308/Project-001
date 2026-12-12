#include<iostream>
#include<sstream>
#include<string>
#include"../include/parser.hpp"


bool parse_command(const std::string& command , comm_struct& args){
    std::istringstream stream(command);

    std::string word;
    while(stream >> word){
        args.comp.push_back(word);
    }

    if(args.comp.size() > 0){
        return true;
    }

    return false;
}
