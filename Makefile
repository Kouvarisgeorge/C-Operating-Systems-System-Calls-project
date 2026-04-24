CC = gcc
CFLAGS = -Wall -pthread
LDFLAGS = -lrt

all: producer consumer

producer: Producer.c shm.h
	$(CC) $(CFLAGS) Producer.c -o producer $(LDFLAGS)

consumer: Consumer.c shm.h
	$(CC) $(CFLAGS) Consumer.c -o consumer $(LDFLAGS)

clean:
	rm -f producer consumer
