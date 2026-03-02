#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
void *myturn(void *arg) {
  int *iptr = (int *)malloc(sizeof(int));
  *iptr = 5;
  for (int i = 0; i < 5; i++) {
    sleep(1);
    printf("My turn \n");
    (*iptr)++;
  }

  return iptr;
}

void *yourturn() {
  for (int i = 0; i < 1; i++) {
    sleep(2);
    printf("Your turn \n");
  }
  return NULL;
}

int main() {
  pthread_t newthread;
  int *result;

  pthread_create(&newthread, NULL, myturn, NULL);
  // myturn();
  yourturn();
  pthread_join(newthread, (void *)&result);
  printf("thread's done v=%d\n", *result);
}
