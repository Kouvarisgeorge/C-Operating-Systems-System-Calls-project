#include "shm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <time.h>

#define parts 15

void *receiveMessage(void *arg) {
    struct shmbuf *share = (struct shmbuf *)arg;
    
    char receivedMsg[BUF_SIZE];
    time_t start_time, end_time;
    double total_wait_time = 0.0;
    int count = 0;

    while (1) {
        sem_wait(&share->sem2);
        
        // Record start time only once when the first chunk is received
        if (count == 0) {
            time(&start_time);
        }

        // Copy the received message
        strncpy(receivedMsg, share->msg, parts);

        // Check for termination signal
        if (strcmp(receivedMsg, "#BYE#\n") == 0) {
            break;
        }

        printf("Received chunk from Producer: %s\n", receivedMsg);
        count++;

        // Signal the to the Producer that a chunk has been received
        sem_post(&share->sem1);

        // Record end time for each chunk reception
        time(&end_time);
        total_wait_time += difftime(end_time, start_time);
    }
    
    // Calculate and print the average wait time for chunk reception
    double average_wait_time = total_wait_time / CLOCKS_PER_SEC;
    printf("Average wait time for receiving the first chunk: %.6f seconds\n", average_wait_time);
    printf("Chunks received: %d\n", count);

    // Signal to the Producer//
    sem_post(&share->sem1);
    return NULL;
}

int main() {
    int fd;
    char *shmpath;
    struct shmbuf *shmp;

    shmpath = "/shared_memory";
    
    // open the shared memory object//
    fd = shm_open(shmpath, O_RDWR, 0);

    if (fd == -1) {
        errExit("shm_open");
    }

    // Map shared memory object//
    shmp = mmap(NULL, sizeof(*shmp), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    if (shmp == MAP_FAILED) {
       errExit("mmap");
    }

    close(fd);

    // Create thread//
    pthread_t tid;
    pthread_create(&tid, NULL, &receiveMessage, shmp);
    pthread_join(tid, NULL);

    // Unlink shared memory//
    shm_unlink(shmpath);

    return 0;
}
