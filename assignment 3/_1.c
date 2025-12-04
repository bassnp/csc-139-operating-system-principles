/* 
CSC 139-05: 
    Processes HW - program 1
    
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int x = 139;
    int w;

    printf("Before fork: x = %d\n", x);

    // fork
    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    }
    
   // child
    else if (pid == 0) {
        printf("Child before: x = %d\n", x);
        x = 140;
        printf("Child after: x = %d\n", x);
        exit(0);
    }
    
    // parent
    else {
        printf("Parent before: x = %d\n", x);
        x = 138;
        printf("Parent after: x = %d\n", x);
        wait(&w);
    }
    
    return 0;
}