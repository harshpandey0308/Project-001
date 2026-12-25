#ifndef BUILT_IN_HPP
#define BUILT_IN_HPP

#include<iostream>
#include<vector>
#include<string>
#include<cctype>
#include<cstdlib>
#include"../include/shell.hpp"
#include"../include/parser.hpp"

extern char **env;

std::string get_current_directory();

int builtin_cd(std::vector<std::string>& cmd);

int builtin_pwd();

int builtin_export(const std::vector<std::string>& cmd);

int builtin_unset(std::vector<std::string>& cmd_Args);

#endif