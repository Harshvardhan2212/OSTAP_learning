#include <pthread.h>
#include <sched.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_OF_FORK 5

sem_t dining_fork[NUM_OF_FORK];
int dine_count[NUM_OF_FORK];
pthread_cond_t cond[NUM_OF_FORK];
int stop_flag = 1;

void init_forks() {
  for (int i = 0; i < NUM_OF_FORK; i++) {
    sem_init(&dining_fork[i], 0, 1);
  }
}

void destroy_forks() {
  for (int i = 0; i < NUM_OF_FORK; i++) {
    sem_destroy(&dining_fork[i]);
  }
}

int left(int i) { return (i + 1) % NUM_OF_FORK; }

void pick_fork(int i) {
  sem_wait(&dining_fork[left(i)]);
  sem_wait(&dining_fork[i]);
}

void put_fork(int i) {
  sem_post(&dining_fork[left(i)]);
  sem_post(&dining_fork[i]);
}
void *dine(void *arg) {
  while (stop_flag) {
    pthread_exit(arg);
    int i = *(int *)arg;
    pick_fork(i);
    dine_count[i]++;
    put_fork(i);
  }
  return arg;
}

int main() {
  init_forks();
  pthread_t pid[NUM_OF_FORK];
  for (int i = 0; i < NUM_OF_FORK; i++) {
    int *arg = malloc(sizeof(int));
    *arg = i;
    if (pthread_create(&pid[i], NULL, &dine, arg) != 0) {
      exit(1);
    };
  }

  sleep(5);

  stop_flag = 0;

  for (int i = 0; i < NUM_OF_FORK; i++) {
    int *arg;
    if (pthread_join(pid[i], (void **)&arg) != 0) {
      exit(2);
    }
    free(arg);
  }

  for (int i = 0; i < NUM_OF_FORK; i++) {
    printf("dined %d val %d\n", i, dine_count[i]);
  }
  destroy_forks();
  return 0;
}
