# Project-001
This project explores the concept of shell , how shell works. How it connects the user to the kernel and how it parse and executes the user commands. The aim of this project is to create a small working shell.


# Day-1
### Shell is a software which works as an internediate between the user and operating system ,  it allows user to interact with operating system efficiently. 
### Starts with building a basic command execution engine which execute the user's command effectiely and show the command ouptut.
### The execution engine comprises three basic components : 
 #### ➡️ fork() - this is a system call which creates a new process which acts as a child process for the current process.
 #### ➡️ execvp() - this is a system call coming straight from the exec family , its main aim is to replace the child process from the given process. The execvp accepts process name and an array of constant pointer , which stores the command of the user.
 #### ➡️ waitpid() - this system call is invoked in parent process , its main aim is to wait for child process to exit and stores its exit status.