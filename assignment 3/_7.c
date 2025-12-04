/* 
CSC 139-05: 
    Processes HW - program 7
    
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
    else if (pid == 0) {
        printf("before stdout close\n");
        
        // close standard output!?
        close(1); // stdout is fd 1
        
        printf("after stdout close\n");
        fprintf(stderr, "but terminal output with stderr still works!\n");
        
        exit(0);
    }
    
    // parent
    else 
        wait(&w);
    
    return 0;
}