/*
CSC 139-05:
    Conditional variable - Web Server Simulation
    Cond. vars. allow threads to be idle while waiting, minimizing any loops

    
    Assignment 6
*/

#include <string.h>
#include <pthread.h>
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
} web_req;

typedef struct {
    web_req queue[QUEUE_SIZE];
    int front; // consumer i
    int rear; // producer i 
    int count; // curr items in queue
} req_queue;

req_queue server_queue = {.front = 0, .rear = 0, .count = 0};
pthread_mutex_t queue_mutex;
pthread_cond_t not_full; // signal when queue not full
pthread_cond_t not_empty; // signal when queue not empty
int running = 1; // status flag
int total_produced = 0;
int total_consumed = 0;

// req types for simulation
char *request_types[] = {"GET", "POST", "PUT", "DELETE"};
char *url_paths[] = {"/api/users", "/api/data", "/api/login", "/api/items", "/api/status", "/api/logout", "/api/config"};

//// HELPERS ////
long get_timestamp() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000; // ms
}

void generate_req(web_req *req, int id) { 
    req->request_id = id;
    strcpy(req->type, request_types[rand() % 4]);
    strcpy(req->url, url_paths[rand() % 7]);
    req->timestamp = get_timestamp();
}

//// PRODUCER ////
void* produce_reqs(void* arg) {
    int producer_id = *(int*)arg;
    int request_counter = 0;
    
    printf("[PRODUCER-%d] Ready \n", producer_id);
    
    while (running) {
        int delay = (rand() % 2 == 0) ? (rand() % 100000) + 50000 : (rand() % 400000) + 200000;
        usleep(delay);
        
        web_req new_req;
        generate_req(&new_req, ++request_counter);
        
        pthread_mutex_lock(&queue_mutex);
        while (server_queue.count >= QUEUE_SIZE && running) {
            printf("[PRODUCER-%d] Waiting for queue space\n", producer_id);
            pthread_cond_wait(&not_full, &queue_mutex);
        }
        
        if (!running) {
            pthread_mutex_unlock(&queue_mutex);
            pthread_cond_broadcast(&not_empty);
            break;
        }
        
        server_queue.queue[server_queue.rear] = new_req;
        server_queue.rear = (server_queue.rear + 1) % QUEUE_SIZE;
        server_queue.count++;
        total_produced++;
        
        printf("[PRODUCER-%d] Generated request #%d (%s %s)\n", producer_id, new_req.request_id, new_req.type, new_req.url);
        printf("[QUEUE] ++Pos: %d, size: %d/%d\n", (server_queue.rear - 1 + QUEUE_SIZE) % QUEUE_SIZE, server_queue.count, QUEUE_SIZE);
        
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&queue_mutex);
    }
    
    printf("[PRODUCER-%d] Exited. Produced %d requests\n", producer_id, request_counter);
    return NULL;
}

//// CONSUMER ////
void* consume_reqs(void* arg) {
    int consumer_id = *(int*)arg;
    int processed_count = 0;
    
    printf("[CONSUMER-%d] Ready \n", consumer_id);
    
    while (1) {
        pthread_mutex_lock(&queue_mutex);
        
        while (server_queue.count == 0 && running) {
            printf("[CONSUMER-%d] Waiting for requests\n", consumer_id);
            pthread_cond_wait(&not_empty, &queue_mutex);
        }
        
        if (server_queue.count == 0 && !running) {
            pthread_mutex_unlock(&queue_mutex);
            break;
        }
        
        web_req req = server_queue.queue[server_queue.front];
        server_queue.front = (server_queue.front + 1) % QUEUE_SIZE;
        server_queue.count--;
        total_consumed++;

        printf("[CONSUMER-%d] Processing Request #%d (%s %s)\n", consumer_id, req.request_id, req.type, req.url);
        printf("[QUEUE] --Pos %d, size: %d/%d\n", (server_queue.front - 1 + QUEUE_SIZE) % QUEUE_SIZE, server_queue.count, QUEUE_SIZE);
        
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&queue_mutex);
        
        usleep(((rand() % 400) + 100) * 1000);
        processed_count++;
        
        if (processed_count % 5 == 0) 
            printf("[STATS] Produced: %d, Consumed: %d, Queue: %d/%d\n", total_produced, total_consumed, server_queue.count, QUEUE_SIZE);
        
    }
    
    printf("[CONSUMER-%d] Exited. Processed %d requests\n", consumer_id, processed_count);
    return NULL;
}

//// MAIN ////
int main() {
    printf("\nMultithreaded Simulation (Condition Variables)\n\n");
    
    srand(time(NULL));
    
    if (pthread_mutex_init(&queue_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to initialize mutex\n");
        exit(1);
    }
    if (pthread_cond_init(&not_full, NULL) != 0) {
        fprintf(stderr, "Failed to initialize not_full condition\n");
        exit(1);
    }
    if (pthread_cond_init(&not_empty, NULL) != 0) {
        fprintf(stderr, "Failed to initialize not_empty condition\n");
        exit(1);
    }
    
    pthread_t producer_thread;
    pthread_t consumer_threads[CONSUMERS_COUNT];
    int producer_id = 1;
    int consumer_ids[CONSUMERS_COUNT];
    
    if (pthread_create(&producer_thread, NULL, produce_reqs, &producer_id) != 0) {
        fprintf(stderr, "Failed to create producer thread\n");
        exit(1);
    }
    
    for (int i = 0; i < CONSUMERS_COUNT; i++) {
        consumer_ids[i] = i + 1;
        if (pthread_create(&consumer_threads[i], NULL, consume_reqs, &consumer_ids[i]) != 0) {
            fprintf(stderr, "Failed to create consumer thread %d\n", i);
            exit(1);
        }
    }
    
    printf("[MAIN] Starting simulation for %d seconds\n\n", SIMULATION_TIME);
    sleep(SIMULATION_TIME);
    
    printf("\n[MAIN] Exited.\n");
    running = 0;
    
    pthread_cond_broadcast(&not_empty);
    pthread_cond_broadcast(&not_full);
    
    pthread_join(producer_thread, NULL);
    for (int i = 0; i < CONSUMERS_COUNT; i++) 
        pthread_join(consumer_threads[i], NULL);
    
    pthread_mutex_destroy(&queue_mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);
    
    printf("\n[MAIN] COMPLETE\n");
    printf("Produced Requests: %d\n", total_produced);
    printf("Requests Consumed: %d\n", total_consumed);
    printf("Remaining in Queue: %d\n", server_queue.count);
    
    return 0;
}
