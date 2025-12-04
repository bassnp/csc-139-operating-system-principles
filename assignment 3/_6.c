/* 
CSC 139-05: 
    Processes HW - program 6
    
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
        printf("Child process pid: %d\n", getpid());
        sleep(1);  // stuff happens or whatever
        exit(1);
    }
    
    // parent
    else {
        printf("Parent process waiting for pid: %d\n", pid);
        
        // using waitpid by waiting for child pid
        pid_t parent_w = waitpid(pid, &w, 0);
        
        printf("waitpid returned: %d\n", parent_w);
    }
    
    return 0;
}