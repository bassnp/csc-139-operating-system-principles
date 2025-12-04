/* 
CSC 139-05: 
    Processes HW - program 2
    
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

void write_child_data(FILE *output);
void write_parent_data(FILE *output, pid_t child_pid);

int main() {
    // vars
    int fd;
    int w;
    pid_t pid;
    FILE *output_file;
    char *output = "_2.txt";
    
    // setup files
    // the flags open a file for writing even if it isn't there
    fd = open(output, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "reverse: cannot open file '%s'\n", output);
        exit(1);
    }
    printf("File '%s' has fd %d\n", output, fd);

    output_file = fdopen(fd, "w");
    if (output_file == NULL) {
        fprintf(stderr, "fdopen failed\n");
        close(fd);
        exit(1);
    }

    // fork the process
    pid = fork();
    if (pid < 0) {
        fprintf(stderr, "fork failed\n");
        close(fd);
        exit(1);
    }
    
    // child
    else if (pid == 0) {
        printf("Child fd %d\n", fd);
        
        // write data from child process
        write_child_data(output_file);
        fclose(output_file);

        printf("Child process end\n");
        exit(0);
    }
    
    // parent
    else {
        printf("Parent fd %d\n", fd);

        // write data from parent process
        write_parent_data(output_file, pid);
        
        // wait for child
        wait(&w);
        fclose(output_file);
        printf("Parent process end\n");

        // output file now has concurrent writes
    }
    
    return 0;
}

//// HELPERS ////

// write lines from child process
void write_child_data(FILE *output) {
    for (int i = 0; i < 4; i++) {
        // fprintf returns number of characters written, or negative on error
        int result = fprintf(output, "Child write #%d\n", i + 1);
        if (result < 0) {
            fprintf(stderr, "Child write failed\n");
            exit(1);
        }
    }
}

// write lines from parent process
void write_parent_data(FILE *output, pid_t child_pid) {
    for (int i = 0; i < 4; i++) {
        int result = fprintf(output, "Parent write #%d\n", i + 1);
        if (result < 0) {
            fprintf(stderr, "Parent write failed\n");
            exit(1);
        }
    }
}