#include <ctype.h>
#include "shm.h"
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>

#define parts 15

void *sendMessage(void *arg){

    // Cast the argument to a shared memory buffer structure//
    struct shmbuf *share = (struct shmbuf *)arg;
    
    char message[BUF_SIZE];
    pthread_t id = pthread_self();
    int count = 0;

    while(1){

        // Says the user to enter a message or #BYE# to exit//
        if(strcmp(message, "#BYE#\n") != 0){
            printf("Type your message or type #BYE# to exit:");
        }
       
        // Read user input//
        fgets(message, sizeof(message), stdin);

        int length = strlen(message);
        int Chunks = length / parts;

        //if there is 17 bytes it will create 2 chunks//
        if(length % parts != 0){
            Chunks += 1;
        }

        int next = 0;
        for (int i = 0; i < Chunks; i++){
            // Copy message chunks to shared memory//
            strncpy(share->msg, message + next, parts);
            share->msg[parts] = '\0';

            printf("Sent a chunk to Consumer\n");

            // Signal Consumer and wait for a signal //
            sem_post(&share->sem2);
            sem_wait(&share->sem1);

            //add another 15 in next so we can copy the next 15 //
            next = next + parts;
            count++;
        }
        
        // If the message is #BYE#, exit the loop//
        if(strcmp(message, "#BYE#\n") == 0){
            break;
        }
    }

    // Print the number of chunks passed except from the termination message and cancel the thread//
    printf("Chunks passed %d\n", count - 1);
    pthread_cancel(id);
    return NULL;
}

int main(){
    int fd;
    char *shmpath;
    struct shmbuf *shmp;

    shmpath = "/shared_memory";
    
    // Create the shared memory object and set its size to the size of our structure//
    shm_unlink(shmpath);

    fd = shm_open(shmpath, O_CREAT | O_EXCL | O_RDWR, 0600);

    if(fd == -1){
        errExit("shm_open");
    }

    if (ftruncate(fd, sizeof(struct shmbuf)) == -1){
        errExit("ftruncate");
    }
    
    shmp = mmap(NULL, sizeof(*shmp), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    if (shmp == MAP_FAILED){
        errExit("mmap");
    }

    close(fd);

    // Initialize semaphores//
    if (sem_init(&shmp->sem1, 1, 0) == -1)
        errExit("sem_init-sem1");
    if (sem_init(&shmp->sem2, 1, 0) == -1)
        errExit("sem_init-sem2");

    pthread_t tid;
    pthread_create(&tid, NULL, &sendMessage, shmp);
    pthread_join(tid, NULL);

    // Unlink shared memory object//
    shm_unlink(shmpath);

    return 0;  
}
