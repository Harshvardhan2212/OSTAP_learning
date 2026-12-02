#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_OF_THREAD 4
#define MAX_BUFF_SIZE 6

sem_t fill, empty, binary;
int buffer[MAX_BUFF_SIZE];
int count = 0;
int fill_ptr = 0;
int empty_ptr = 0;

void put(int value) {
  buffer[fill_ptr] = value;
  fill_ptr = (fill_ptr + 1) % MAX_BUFF_SIZE;
  count++;
}

int get() {
  int val = buffer[empty_ptr];
  empty_ptr = (empty_ptr + 1) % MAX_BUFF_SIZE;
  count--;
  return val;
}

void *producer(void *arg) {

  for (int i = 0; i < 4 * (NUM_OF_THREAD - 1); i++) {
    sem_wait(&empty);
    int temp = rand() % 100;
    sem_wait(&binary);
    put(temp);
    sem_post(&binary);
    printf("put in queue : %d\n", temp);
    sem_post(&fill);
  }
  return NULL;
}

void *consumer(void *arg) {

  for (int i = 0; i < 12; i++) {
    sem_wait(&fill);
    sem_wait(&binary);
    printf("get from consumer : %d\n", get());
    sem_post(&binary);
    sem_post(&empty);
  }
  return NULL;
}

int main() {
  srand(time(NULL));
  sem_init(&fill, 0, 0);
  sem_init(&empty, 0, MAX_BUFF_SIZE);
  sem_init(&binary, 0, 1);
  pthread_t pid[NUM_OF_THREAD];
  for (int i = 0; i < NUM_OF_THREAD; i++) {
    if (i % 3) {

      if (pthread_create(&pid[i], NULL, &producer, NULL) != 0) {
        exit(errno);
      }
    } else {
      if (pthread_create(&pid[i], NULL, &consumer, NULL) != 0) {
        exit(errno);
      }
    }
  }

  for (int i = 0; i < NUM_OF_THREAD; i++) {
    if (pthread_join(pid[i], NULL) != 0) {
      exit(errno);
    }
  }
  sem_destroy(&fill);
  sem_destroy(&empty);
  sem_destroy(&binary);
  return 0;
}
