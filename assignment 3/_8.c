/* 
CSC 139-05: 
    Processes HW - program 8
    
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

void child_pipe_input(int pipe_fd[]);
void child_pipe_output(int pipe_fd[]);

int main() {
    int w;
    int pipe_fd[2]; // the pipe array holds two file descriptors
    pid_t pid1, pid2;
     
    //  pipe
    if (pipe(pipe_fd) < 0) {
        // failed
        exit(1);
    }
    
    // first fork - output
    pid1 = fork();
    if (pid1 < 0) {
        // failed
        exit(1);
    }
    
    // first child - writes output to the pipe
    else if (pid1 == 0) {
        child_pipe_output(pipe_fd);
        exit(0);
    }
    
    // parent
    else {
        // second fork - input
        pid2 = fork();
        if (pid2 < 0) {
            // failed
            exit(1);
        }
        
        // second child - reads input from the pipe
        else if (pid2 == 0) {
            child_pipe_input(pipe_fd);
            exit(0);
        }
        
        // parent
        else {
            // waiting on children
            wait(&w);
            wait(&w);

            close(pipe_fd[0]);
            close(pipe_fd[1]);
        }
    }
    
    return 0;
}

//// HELPERS ////

// the second child reads from pipe
void child_pipe_input(int pipe_fd[]) {
    // redirect the pipe read to standard input
    dup2(pipe_fd[0], 0); // stdin is fd 0

    close(pipe_fd[0]);
    close(pipe_fd[1]);
    
    // read the input from pipe
    char buffer[32];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        printf("input child read: %s", buffer);
    }
}

// the first child writes to pipe
void child_pipe_output(int pipe_fd[]) {
    // redirect the pipe write to standard output
    dup2(pipe_fd[1], 1); // stdout is fd 1

    close(pipe_fd[0]);
    close(pipe_fd[1]);
    
    printf("helloo\n");
    printf("139\n");
    printf("@!@^$#\n");
}

