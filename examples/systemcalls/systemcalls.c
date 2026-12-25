#include "systemcalls.h"
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>

/**
 * @param cmd the command to execute with system()
 * @return true if the command in @param cmd was executed
 *   successfully using the system() call, false if an error occurred,
 *   either in invocation of the system() call, or if a non-zero return
 *   value was returned by the command issued in @param cmd.
*/
bool do_system(const char *cmd)
{

/*
 * TODO  add your code here
 *  Call the system() function with the command set in the cmd
 *   and return a boolean true if the system() call completed with success
 *   or false() if it returned a failure
*/
    bool result = false; //return value of do_system
    int  ret = -1; //return value from system()

    if (cmd == NULL)
    {
        result = false;
    }
    else
    {
        ret = system (cmd);

        if(ret == -1)
        {
            result = false;
        }
        //check whether it exited normally and it exited with no error
        else if( (WIFEXITED(ret)) && (WEXITSTATUS(ret) == 0))
        {
            result = true;
        }
    }
    
    return result;
}

/**
* @param count -The numbers of variables passed to the function. The variables are command to execute.
*   followed by arguments to pass to the command
*   Since exec() does not perform path expansion, the command to execute needs
*   to be an absolute path.
* @param ... - A list of 1 or more arguments after the @param count argument.
*   The first is always the full path to the command to execute with execv()
*   The remaining arguments are a list of arguments to pass to the command in execv()
* @return true if the command @param ... with arguments @param arguments were executed successfully
*   using the execv() call, false if an error occurred, either in invocation of the
*   fork, waitpid, or execv() command, or if a non-zero return value was returned
*   by the command issued in @param arguments with the specified arguments.
*/

bool do_exec(int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    int i;
    for(i=0; i<count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;
    // this line is to avoid a compile warning before your implementation is complete
    // and may be removed
    //command[count] = command[count];

/*
 * TODO:
 *   Execute a system command by calling fork, execv(),
 *   and wait instead of system (see LSP page 161).
 *   Use the command[0] as the full path to the command to execute
 *   (first argument to execv), and use the remaining arguments
 *   as second argument to the execv() command.
 *
*/
    //flush the standard output buffer
    //Forces any pending printf() text waiting in memory to print immediately before cloning the process. 
    //Without this, fork() copies the buffered text into the child process, causing test output to print twice.
    fflush(stdout);

    //fork() returns -1 if creating the child failed, 
    //0 inside the newly created child process, and the child's positive Process ID (PID) inside the parent process.
    pid_t pid = fork();

    //if fork failed
    if (pid == -1) 
    {
        va_end(args);
        return false;
    }
    //if it is a child process 
    else if (pid == 0) 
    {
        //int execv(const char *pathname, char *const argv[])
        execv(command[0], command);
        exit(EXIT_FAILURE);
    }

    int status;
    //Pauses the parent process until the specific child (pid) finishes running, 
    //writing its termination details into status, 0 means default blocking behavior.
    pid_t wait_ret = waitpid(pid, &status, 0);
    va_end(args);

    if (wait_ret == -1) 
    {
        return false;
    }

    if ((WIFEXITED(status)) && (WEXITSTATUS(status) == 0)) 
    {
        return true;
    }

    return false;
}

/**
* @param outputfile - The full path to the file to write with command output.
*   This file will be closed at completion of the function call.
* All other parameters, see do_exec above
*/
bool do_exec_redirect(const char *outputfile, int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    int i;
    for(i=0; i<count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;
    // this line is to avoid a compile warning before your implementation is complete
    // and may be removed
    //command[count] = command[count];


/*
 * TODO
 *   Call execv, but first using https://stackoverflow.com/a/13784315/1446624 as a refernce,
 *   redirect standard out to a file specified by outputfile.
 *   The rest of the behaviour is same as do_exec()
 *
*/
    int fd = open(outputfile, O_WRONLY | O_TRUNC | O_CREAT, 0644);
    if (fd < 0) {
        va_end(args);
        return false;
    }

    fflush(stdout);
    pid_t pid = fork();

    if (pid == -1) 
    {
        close(fd);
        va_end(args);
        return false;
    } 
    else if (pid == 0) 
    {
        //Duplicates fd onto file descriptor 1 (STDOUT_FILENO). 
        //From this moment on, anything the child writes to standard output (printfetc.) goes directly into outputfile instead of the terminal. 
        //If dup2 fails (< 0), closes fd and exits with failure.
        if (dup2(fd, STDOUT_FILENO) < 0) 
        {
            close(fd);
            exit(EXIT_FAILURE);
        }
        close(fd);
        execv(command[0], command);
        exit(EXIT_FAILURE);
    }

    close(fd);

    int status;
    pid_t wait_ret = waitpid(pid, &status, 0);
    va_end(args);

    if (wait_ret == -1) 
    {
        return false;
    }

    if ((WIFEXITED(status)) && (WEXITSTATUS(status) == 0)) 
    {
        return true;
    }

    return false;
}
