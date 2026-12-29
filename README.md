# Project-001
This project explores the concept of shell , how shell works. How it connects the user to the kernel and how it parse and executes the user commands. The aim of this project is to create a small working shell.

```console
    ________     _______      ________                       _ _ _ _ _ _ _                     _ _ _ _ _ 
   |            |      |     |           |\        |        |                  |         |    |            |                |
   |            |      |     |           | \       |        |                  |         |    |            |                | 
   |            |      |     |           |  \      |        |                  |         |    |            |                |
   |            |______|     |           |   \     |        |_ _ _ _ _ _ _     |         |    |            |                | 
   |_______     |\           |_______    |    \    |                      |    |_ _ _ _ _|    |_ _ _ _ _   |                |
   |            | \          |           |     \   |                      |    |         |    |            |                |
   |            |  \         |           |      \  |                      |    |         |    |            |                |
   |            |   \        |           |       \ |                      |    |         |    |            |                |
   |_______     |    \       |________   |        \|        |_ _ _ _ _ _ _|    |         |    |_ _ _ _ _   |_ _ _ _ _ _ _/  |_ _ _ _ _ _ _ _ _/
```


# Day-1
### Shell is a software which works as an internediate between the user and operating system ,  it allows user to interact with operating system efficiently. 
### Starts with building a basic command execution engine which execute the user's command effectiely and show the command ouptut.
### The execution engine comprises three basic components : 
 #### ➡️ fork() - this is a system call which creates a new process which acts as a child process for the current process.
 #### ➡️ execvp() - this is a system call coming straight from the exec family , its main aim is to replace the child process from the given process. The execvp accepts process name and an array of constant pointer , which stores the command of the user.
 #### ➡️ waitpid() - this system call is invoked in parent process , its main aim is to wait for child process to exit and stores its exit status.

# Day-2
### previously we created a command execution engine. It basically takes the command of user and execute it and then automatically exits , but  what if user want to work more on the terminal. So today we add interactive command execution engine , which opens and close on the user command.Basically we have install a while loop which iterate until either user enters "exit" or press 'ctrl+D'(EOF).The loop start with  printing user_name and wait for user command , then after user press enter it checks whether the command is empty or not , if it is empty the loop will continue from the beginning but if not , the command will be send for the parsing and after parsing the execution engine runs the command and shows output.

#### Basic commands running on the shell:
```console
    @Eren:/$ pwd
    /home/hars_030131_h/projects/Project-01/Project-001
    child exited normally with exit code : 0
    @Eren:/$ ls -l
    total 24
    -rw-r--r-- 1 hars_030131_h hars_030131_h  564 Dec 11 04:26 CMakeLists.txt
    -rw-r--r-- 1 hars_030131_h hars_030131_h 1069 Dec  7 02:48 LICENSE
    -rw-r--r-- 1 hars_030131_h hars_030131_h 1121 Dec  7 08:26 README.md
    drwxr-xr-x 3 hars_030131_h hars_030131_h 4096 Dec 12 03:45 build
    drwxr-xr-x 2 hars_030131_h hars_030131_h 4096 Dec 11 03:45 include
    drwxr-xr-x 2 hars_030131_h hars_030131_h 4096 Dec 11 03:45 src
    child exited normally with exit code : 0
    @Eren:/$ pwd
    /home/hars_030131_h/projects/Project-01/Project-001
    child exited normally with exit code : 0
    @Eren:/$ exit

```

## Day-3
### On day-3 , we added one more built-in command for EREN shell , that is export. The export command is a significant command which is used to export environment variables from the one process to its child process or the process invoked by that process.
### To export an environment variable , on bash we execute following command : 
```console
   export VAR_NAME=VALUE
```

### On EREN shell , we used similar command and syntax for execute export command.
### There is a similar command like export to delete the variable from the current process, that command is 'unset' , which delete all the variable given to command. The unset command calls unsetenv() syscall for deleting the given variables.
```console
   unset var1 var2 . . .
```

### There can be any number of variable deleted in a single unset command. The EREN shell , when unset command execute , first validate the variables i.e. they must be either start from an alphabet or '_' , they cannot contain '-' but they can contain number within the variable but not as a first character.

## Day-4
### Now we have integrate multiple small commands into our shell , today we are going to add one more command , echo , it performs variable expansion that is , it write back the value of the environment or shell variables into the terminal interface. It also prints normal quoted string literals into the terminal. This command can take three different kinds of arguments - 
###   - first is normal arguments which contains environment/shell variable without any quotation and the output contains the value of the given   variable.
###   - Second type is single quoted arguments which consist of variable or strings within a single quotes. The string print same as given. But the variable which is expected to be expand and return back with its value , does not perform expansion as the single quotes rstrict the variable expansion and treats the variable as a normal string.
###   - Third type is the double quoted argument , this allows variables to be expand and print their values. It also print normal string.