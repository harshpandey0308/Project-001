#ifndef PARSER_HPP
#define PARSER_HPP

#include<vector>
#include<string>

typedef struct comm_struct{
    std::vector<std::string> comp; // command parsed into multiple components and store in comp vector as a string.
}comm_struct;

// function returns the structure comm_struct and also it accepts comm_struct and the command
// The main aim is to parse the command and store its each part in the vector

bool parse_command(const std::string& command , comm_struct& args); 

#endif
