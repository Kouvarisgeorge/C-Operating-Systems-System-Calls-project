# Producer-Consumer Problem in C

## Description

This project implements the classic "Producer-Consumer problem" using the C programming language.

It demonstrates inter-process communication and synchronization using shared memory and semaphores.

The producer process reads user input, splits it into chunks, and writes them to shared memory, while the consumer process reads and processes these chunks.

---

## Technologies

- C
- POSIX Threads (pthreads)
- Shared Memory
- Semaphores
- Operating Systems concepts

---

## Project Structure

```text
producer-consumer-c/
├── Producer.c
├── Consumer.c
├── shm.h
├── Makefile
└── README.md