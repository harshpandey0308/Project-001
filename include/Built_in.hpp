#ifndef BUILT_IN_HPP
#define BUILT_IN_HPP

#include<iostream>
#include<vector>
#include<string>
#include<cstdlib>
#include"../include/shell.hpp"
#include"../include/parser.hpp"

std::string get_current_directory();

int builtin_cd(std::vector<std::string>& cmd);

int builtin_pwd();

#endif