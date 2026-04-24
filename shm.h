#include <fcntl.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>



#define errExit(msg)    do { perror(msg); exit(EXIT_FAILURE); \
                        } while (0)


#define BUF_SIZE 1024   /* Maximum size for exchanged string */






//Creating the struct that will be imposed on the shared memory //

struct shmbuf {
    sem_t  sem1;            /* POSIX unnamed semaphore */
    sem_t  sem2;            /* POSIX unnamed semaphore */
    size_t item;             /* Number of bytes used in 'msg' */
    char   msg[BUF_SIZE];   /* Data being transferred */
};