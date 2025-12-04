/*
CSC 139-05:
    Semaphore - Web Server Simulation
    Semaphores keep track of the available threads and automatically block creation when resources are full

    
    Assignment 6
*/

#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

//// CONSTANTS ////
#define QUEUE_SIZE 10
#define CONSUMERS_COUNT 3
#define SIMULATION_TIME 3  // seconds to run
#define MAX_LENGTH 256

//// VARS ////
typedef struct {
    int request_id;
    char type[10]; // GET, POST, PUT, DELETE  
    long timestamp;
    char url[MAX_LENGTH];
    int priority; // added for semaphore version to show advanced features
} web_req;

typedef struct {
    web_req queue[QUEUE_SIZE];
    int front; // consumer index
    int rear; // producer index  
    int count; // curr items in queue
} req_queue;


req_queue server_queue = {.front = 0, .rear = 0, .count = 0};
sem_t mutex_sem; // binary semaphore for mutual exclusion (like a mutex)
sem_t empty_slots; // counting semaphore for empty slots
sem_t full_slots; // counting semaphore for full slots
int running = 1; // status flag
int total_produced = 0;
int total_consumed = 0;
int high_priority_count = 0;

// req types for simulation
char *request_types[] = {"GET", "POST", "PUT", "DELETE"};
char *url_paths[] = {"/api/users", "/api/data", "/api/login", "/api/items", 
                     "/api/status", "/api/logout", "/api/health", "/api/metrics"};

//// HELPERS ////
long get_timestamp() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000; // milliseconds
}

void generate_req(web_req *req, int id) {
    req->request_id = id;
    strcpy(req->type, request_types[rand() % 4]);
    strcpy(req->url, url_paths[rand() % 8]);
    req->timestamp = get_timestamp();
    req->priority = (rand() % 10 < 3) ? 1 : 0; // 30% high priority
}

//// PRODUCER ////
void* produce_reqs(void* arg) {
    int producer_id = *(int*)arg;
    int request_counter = 0;
    
    printf("[PRODUCER-%d] Ready \n", producer_id);
    
    while (running) {
        // simulate varying load with bursts
        int burst = rand() % 3;
        if (burst == 0) {
            usleep(50000); // fast burst: 50ms
        } else {
            usleep((rand() % 300000) + 100000); // normal: 100-400ms
        }
        
        web_req new_req;
        generate_req(&new_req, ++request_counter);
        
        /* FLOW STEPS:
        1. wait for empty slot (decrements counter)
        2. wait for mutex (exclusive access)
        3. add to queue
        4. release mutex
        5. signal full slot (increments counter)
        */
        
        // wait for empty slot - blocks if queue full
        sem_wait(&empty_slots); // decrements empty count, blocks at 0
        
        if (!running) {
            sem_post(&empty_slots); // restore for clean shutdown
            break;
        }
        
        // get exclusive access
        sem_wait(&mutex_sem);
        
        // add to queue - guaranteed to have space due to empty_slots
        server_queue.queue[server_queue.rear] = new_req;
        server_queue.rear = (server_queue.rear + 1) % QUEUE_SIZE;
        server_queue.count++;
        total_produced++;
        if (new_req.priority) high_priority_count++;
        
        printf("[PRODUCER-%d] Generated request #%d (%s %s)%s\n", producer_id, new_req.request_id, new_req.type, new_req.url, new_req.priority ? " [PRIORITY]" : "");
        printf("[QUEUE] ++Pos: %d, size: %d/%d\n", (server_queue.rear - 1 + QUEUE_SIZE) % QUEUE_SIZE, server_queue.count, QUEUE_SIZE);
        
        // release mutex
        sem_post(&mutex_sem);
        
        // signal that there's a full slot
        sem_post(&full_slots); // increments full count, wakes consumer
    }
    
    // signal consumers on shutdown
    for (int i = 0; i < CONSUMERS_COUNT; i++) 
        sem_post(&full_slots);
    
    printf("[PRODUCER-%d] Exited. Produced %d requests (%d high priority)\n", producer_id, request_counter, high_priority_count);
    return NULL;
}

//// CONSUMER ////
void* consume_reqs(void* arg) {
    int consumer_id = *(int*)arg;
    int processed_count = 0;
    int priority_processed = 0;
    
    printf("[CONSUMER-%d] Ready \n", consumer_id);
    
    while (1) {
        /*
        /* FLOW STEPS:
        1. wait for full slot (something to consume)
        2. wait for mutex (exclusive access)  
        3. remove from queue
        4. release mutex
        5. signal empty slot (space available)
        */
        
        // wait for full slot - blocks if queue empty
        sem_wait(&full_slots); // decrements full count, blocks at 0
        
        // check shutdown condition
        if (!running) {
            // check if actually have work
            sem_wait(&mutex_sem);
            if (server_queue.count == 0) {
                sem_post(&mutex_sem);
                sem_post(&full_slots); // restore for other consumers
                break;
            }
            sem_post(&mutex_sem);
        }
        
        // get exclusive access
        sem_wait(&mutex_sem);
        
        // defensive check (shouldn't happen with semaphores but good practice)
        if (server_queue.count == 0) {
            sem_post(&mutex_sem);
            sem_post(&empty_slots);
            continue;
        }
        
        // get request from queue
        web_req req = server_queue.queue[server_queue.front];
        server_queue.front = (server_queue.front + 1) % QUEUE_SIZE;
        server_queue.count--;
        total_consumed++;
        
        // calculate wait time
        long current_time = get_timestamp();
        long wait_time = current_time - req.timestamp;
        
        printf("[CONSUMER-%d] Processing Request #%d (%s %s)%s\n", consumer_id, req.request_id, req.type, req.url, req.priority ? " [PRIORITY]" : "");
        printf("[QUEUE] --Pos %d, size: %d/%d\n", (server_queue.front - 1 + QUEUE_SIZE) % QUEUE_SIZE, server_queue.count, QUEUE_SIZE);
        
        // release mutex
        sem_post(&mutex_sem);
        
        // signal empty slot available
        sem_post(&empty_slots); // increments empty count, wakes producer
        
        // simulate processing - priority requests processed faster
        int process_time = req.priority ? (rand() % 200) + 50 : (rand() % 400) + 100; // 50-250ms for priority, 100-500ms for normal
        usleep(process_time * 1000);
        
        processed_count++;
        if (req.priority) 
            priority_processed++;
        
        // periodic stats showing semaphore counts
        if (processed_count % 5 == 0) {
            int empty_val, full_val;
            sem_getvalue(&empty_slots, &empty_val);
            sem_getvalue(&full_slots, &full_val);
            printf("[STATS] Produced: %d, Consumed: %d, Queue: %d/%d, Empty: %d, Full: %d\n", total_produced, total_consumed, server_queue.count, QUEUE_SIZE, empty_val, full_val);
        }
    }
    
    printf("[CONSUMER-%d] Exited. Processed %d requests (%d priority)\n", consumer_id, processed_count, priority_processed);
    return NULL;
}

//// MAIN ////
int main() {
    printf("\nMultithreaded Simulation (Semaphores)\n\n");
    srand(time(NULL));
    
    // initialize semaphores
    if (sem_init(&mutex_sem, 0, 1) != 0) {  // binary semaphore (mutex)
        fprintf(stderr, "Failed to initialize mutex semaphore\n");
        exit(1);
    }
    if (sem_init(&empty_slots, 0, QUEUE_SIZE) != 0) {  // initially all slots empty
        fprintf(stderr, "Failed to initialize empty_slots semaphore\n");
        exit(1);
    }
    if (sem_init(&full_slots, 0, 0) != 0) {  // initially no full slots
        fprintf(stderr, "Failed to initialize full_slots semaphore\n");
        exit(1);
    }
    
    printf("[MAIN] Semaphores initialized: mutex=1, empty=%d, full=0\n", QUEUE_SIZE);
    
    // thread handles
    pthread_t producer_thread;
    pthread_t consumer_threads[CONSUMERS_COUNT];
    int producer_id = 1;
    int consumer_ids[CONSUMERS_COUNT];
    
    // create producer
    if (pthread_create(&producer_thread, NULL, produce_reqs, &producer_id) != 0) {
        fprintf(stderr, "Failed to create producer thread\n");
        exit(1);
    }
    
    // create consumers  
    for (int i = 0; i < CONSUMERS_COUNT; i++) {
        consumer_ids[i] = i + 1;
        if (pthread_create(&consumer_threads[i], NULL, consume_reqs, &consumer_ids[i]) != 0) {
            fprintf(stderr, "Failed to create consumer thread %d\n", i);
            exit(1);
        }
    }
    
    // run simulation
    printf("[MAIN] Starting simulation for %d seconds\n\n", SIMULATION_TIME);
    sleep(SIMULATION_TIME);
    
    // signal shutdown
    printf("\n[MAIN] Exited.\n");
    running = 0;
    
    // wait for threads to complete
    pthread_join(producer_thread, NULL);
    for (int i = 0; i < CONSUMERS_COUNT; i++) 
        pthread_join(consumer_threads[i], NULL);
    
    
    // cleanup semaphores - proper resource management
    sem_destroy(&mutex_sem);
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    
    printf("\n[MAIN] COMPLETE\n");
    printf("Produced Requests: %d\n", total_produced);
    printf("Requests Consumed: %d\n", total_consumed);
    printf("High Priority Requests: %d\n", high_priority_count);
    printf("Remaining in Queue: %d\n", server_queue.count);
    
    return 0;
}
