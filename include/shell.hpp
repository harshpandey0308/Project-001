#ifndef SHELL_HPP
#define SHELL_HPP

#include<unistd.h>
#include<iostream>
#include<string>
#include<cstring>
#include<cstdio>
#include<errno.h>
#include<cstdlib>
#include<sys/wait.h>
#include<algorithm>
#include"parser.hpp"

enum class COMM_STAT{
    SUCCESS = 0,
    FAILURE = 1,
    EXIT_REQUESTED = -1
};

bool is_arg_empty(const std::string& input);

int comm_exec_eng(comm_struct& args);

#endif