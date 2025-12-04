/*
CSC 139 - 05
    Context Switching HW
    
    9/23/2025
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <limits.h>
#include <sys/time.h>
#include <sys/wait.h>

#define TEST_SAMPLE_SIZE 1390

// helper func
long long time_duration(struct timeval start, struct timeval end);

//// TESTS ////

// 'learn something about how precise the timer really is'
void test_timer_accuracy() {
    struct timeval time_1, time_2;
    long long duration, time_min = LLONG_MAX, time_max = 0, time_diff = 0;
    int zeros = 0;

    // doing back to back system calls to see how often we get 0 duration
    for (int i = 0; i < TEST_SAMPLE_SIZE; i++) {
        // get times at "same time"
        gettimeofday(&time_1, NULL);
        gettimeofday(&time_2, NULL);
        
        // helper func that gets the time in micro seconds
        duration = time_duration(time_1, time_2);

        if (duration == 0)
            zeros++;

        if (duration < time_min) 
            time_min = duration;
        
        if (duration > time_max) 
            time_max = duration;
        
        time_diff += duration;
    }

    printf("Timer call accuracy test (in microseconds):\n  Min diff: %.2fus\n  Max diff: %.2fus\n  Avg diff: %.2fus\n  Instant: %d/%d\n\n", 
        (float) time_min,
        (float) time_max,
        (float) time_diff / TEST_SAMPLE_SIZE,
        zeros,
        TEST_SAMPLE_SIZE
    );
}

// system call test
void test_syscalls() {
    long long duration;
    struct timeval time_1, time_2;

    // use standard in for the for 0-byte read testing instead of file system
    int stdin_fd = 0;

    gettimeofday(&time_1, NULL); // start timer

    for (int i = 0; i < TEST_SAMPLE_SIZE; i++) 
        (void) read(stdin_fd, NULL, 0);  // performing a 0-byte read
    
    gettimeofday(&time_2, NULL); // end timer

    printf("System call overhead test (in microseconds):\n  Avg read time: %.2fus\n\n",
        (double) time_duration(time_1, time_2) / TEST_SAMPLE_SIZE
    );
}

/*
test_context_switch::
Flow:
    0) Child is blocked off start
    1) Parent writes to the child, removing the block, causing the context to switch to the child: p__c
    2) Child reads and then writes to the parent, making the parent ready: c__p
    3) Parent lastly reads and we switch back to the parent to repeat the process

Notes:
    When msg in the pipe arrives, the kernel starts the next reader and the context is swtiched
    On each switch, it is the kernel that saves each process's state and restores the other's
*/

void test_context_switch() {
    int p__c[2];  // Parent --> Child
    int c__p[2];  // Child --> Parent
    int w;

    pid_t pid;
    struct timeval time_1, time_2;
    char class_id = 139;
    long long duration;

    if (pipe(p__c) == -1 || pipe(c__p) == -1) {
        return; // pipe failed
    }

    // fork
    pid = fork();
    if (pid < 0) { 
        return; // fork failed
    }

    if (pid == 0) { 
        // child
        for (int i = 0; i < TEST_SAMPLE_SIZE; i++) {
            // wait for parent to write to p__c
            if (read(p__c[0], &class_id, 1) != 1) {
                fprintf(stderr, "child read failed\n");
                break;
            }
            
            // write back to make the parent's blocked status wake up to switch back to the parent
            if (write(c__p[1], &class_id, 1) != 1) {
                fprintf(stderr, "child write failed\n");
                break;
            }
        }

        close(p__c[0]);
        close(p__c[1]);
        close(c__p[0]);
        close(c__p[1]);
        exit(0);
    } else {
        // parent
        gettimeofday(&time_1, NULL);

        for (int i = 0; i < TEST_SAMPLE_SIZE; i++) {
            // write to the child to remove its block
            if (write(p__c[1], &class_id, 1) != 1) {
                fprintf(stderr, "parent write failed\n");
                break;
            }
            
            // read child reply to block parent until child writes back through the pipe
            if (read(c__p[0], &class_id, 1) != 1) {
                fprintf(stderr, "parent read failed\n");
                break;
            }
        }

        gettimeofday(&time_2, NULL);

        close(p__c[0]);
        close(p__c[1]);
        close(c__p[0]);
        close(c__p[1]);
        wait(&w);

        printf("Context switching overhead (in microseconds):\n  Avg context switch time: %.2fus\n\n",
            (double) time_duration(time_1, time_2) / (TEST_SAMPLE_SIZE * 2) // two for loops
        );
    }
}

//// MAIN ////

int main() {
    printf("\n"); // test gap
    test_timer_accuracy();
    test_syscalls(); 
    test_context_switch();
    return 0;
}

//// HELPERSS ////

// use time vals to calc duration between times
long long time_duration(struct timeval start, struct timeval end) {
    // 'long long' is used to prevent issues with during high precision microsecond calculations
    return (end.tv_usec - start.tv_usec) + (end.tv_sec - start.tv_sec) * 1000000LL;
}

 