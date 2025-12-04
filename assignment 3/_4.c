/* 
CSC 139-05: 
    Processes HW - program 4
    
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

// i like my main functions cleann
void test_execl();
void test_execle();
void test_execlp();
void test_execv();
void test_execvp();

int main() {
    // run each test
    // i realize as im uplaoding these i shouldve looped these with some cool logic but oh well
    test_execl();
    test_execle();
    test_execlp();
    test_execv();
    test_execvp();
    return 0;
}

//// TESTS ////

// execl
void test_execl() {
    int w;

    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    } else if (pid == 0) {
        // child
        // execl replaces the process it is called from unless it fails
        execl("/bin/ls", "ls", "-l", NULL);

        // default case
        exit(1);
    } else {
        // parent
        wait(&w);
        printf("\n");
    }
}

// execle
void test_execle() {
    int w;
    // specify further args
    char* envp[] = {"PATH=/bin:/usr/bin", NULL};

    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    } else if (pid == 0) {
        // child
        // execle replaces the process it is called from unless it fails
        execle("/bin/ls", "ls", "-l", NULL, envp);
        
        // default case
        exit(1);
    } else {
        wait(&w);
        printf("\n");
    }
}

// execlp
void test_execlp() {
    int w;

    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    } else if (pid == 0) {
        // child
        // execlp uses PATH 
        execlp("ls", "ls", "-l", NULL);
        
        // default case
        exit(1);
    } else {
        // parent
        wait(&w);
        printf("\n");
    }
}

// execv
void test_execv() {
    int w;
    // specify further args
    char* argv[] = {"ls", "-l", NULL};
    
    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    } else if (pid == 0) {
        // child
        // execv uses the exact path
        execv("/bin/ls", argv);

        // default case
        exit(1);
    } else {
        // parent
        wait(&w);
        printf("\n");
    }
}

// execvp
void test_execvp() {
    int w;
    char* argv[] = {"ls", "-l", NULL};
    
    pid_t pid = fork();
    if (pid < 0) {
        // failed
        exit(1);
    } else if (pid == 0) {
        // child
        // execvp uses PATH
        execvp("ls", argv);

        // default case
        exit(1);
    } else {
        // parent
        wait(&w);
        printf("\n");
    }
}