/* 
CSC 139-05: 
    Processes HW - program 5
    
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>


int main() {
    int w;
    
    // fork
    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    }
    
    // child
    if (pid == 0) {
        // wait in the child?!
        printf("Child wait...\n");
        pid_t child_w = wait(&w);
        printf("Child wait: %d\n", child_w);
        
        exit(1);
    }
    
    // parent
    else {
        printf("Parent wait...\n");
        pid_t parent_w = wait(&w);
        printf("Parent wait: %d\n", parent_w);
    }
    
    return 0;
}