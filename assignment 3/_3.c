/* 
CSC 139-05: 
    Processes HW - program 3
    
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
    // fork
    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    }
    
    // child first
    else if (pid == 0) {
        printf("hellooo\n");
        exit(0);
    }
    
    // parent
    else {
        // let child print first without wait()
        sleep(1);
        printf("goodbye.\n");
    }
    
    return 0;
}