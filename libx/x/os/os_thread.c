#include "os_thread.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int              id;
  int              iterations;
  int              use_mutex;
  long            *shared_counter;
  pthread_mutex_t *mutex;
} ThreadArg;

static void *worker_fn(void *arg) {
  ThreadArg *t = (ThreadArg *)arg;
  for (int i = 0; i < t->iterations; ++i) {
    if (t->use_mutex) {
      pthread_mutex_lock(t->mutex);
      (*t->shared_counter)++;
      pthread_mutex_unlock(t->mutex);
    } else {
      (*t->shared_counter)++;
    }
  }
  return NULL;
}

static long run_batch(int num_threads, int iterations, int use_mutex) {
  long counter = 0;
  pthread_mutex_t mutex;
  pthread_mutex_init(&mutex, NULL);

  pthread_t *threads = (pthread_t *)calloc((size_t)num_threads, sizeof(pthread_t));
  ThreadArg *args = (ThreadArg *)calloc((size_t)num_threads, sizeof(ThreadArg));
  if (!threads || !args) {
    free(threads);
    free(args);
    pthread_mutex_destroy(&mutex);
    return -1;
  }

  for (int i = 0; i < num_threads; ++i) {
    args[i].id = i;
    args[i].iterations = iterations;
    args[i].use_mutex = use_mutex;
    args[i].shared_counter = &counter;
    args[i].mutex = &mutex;
    pthread_create(&threads[i], NULL, worker_fn, &args[i]);
  }
  for (int i = 0; i < num_threads; ++i) {
    pthread_join(threads[i], NULL);
  }

  free(threads);
  free(args);
  pthread_mutex_destroy(&mutex);
  return counter;
}

int xOsThreadDemo(char *buf, size_t cap, int num_threads, int iterations) {
  if (!buf || cap == 0) return -1;
  if (num_threads <= 0) num_threads = 4;
  if (num_threads > 32) num_threads = 32;
  if (iterations <= 0) iterations = 100000;

  long expected = (long)num_threads * (long)iterations;
  long without_lock = run_batch(num_threads, iterations, 0);
  long with_lock = run_batch(num_threads, iterations, 1);

  return snprintf(
      buf, cap,
      "=== Thread Management & Mutex Demo ===\n"
      "Threads        : %d\n"
      "Iterations/thr : %d\n"
      "Expected count : %ld\n"
      "No mutex (race): %ld (lost %ld)\n"
      "With mutex     : %ld (lost %ld)\n",
      num_threads, iterations, expected, without_lock,
      expected - without_lock, with_lock, expected - with_lock);
}
