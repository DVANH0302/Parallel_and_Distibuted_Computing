#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
  char *digits;
  int n;
} Digits;

int collapsing_sum(Digits D) {
  char *digits = D.digits;
  int n = D.n;
  int sum = 0;
  char digit[2];

  for (int i = 0; i < n; i++) {
    digit[0] = digits[i];
    digit[1] = '\0';
    sum += atoi(digit);
  }
  if (sum < 10) {
    return sum;
  }
  char *newSum = (char *)malloc(8 * sizeof(char));
  sprintf(newSum, "%d", sum);

  // Recursively call
  Digits newD = {newSum, strlen(newSum)};
  int result = collapsing_sum(newD);

  // Free allocated memory after use
  free(newSum);

  return result;
}

void *thread_func(void *arg) {
  char *digits = (char *)arg;
  int *result = malloc(sizeof(int));

  Digits D = {digits, strlen(digits)};
  *result = collapsing_sum(D);

  return result;
}

int main(void) {

  char *num =
      "774189203748912379480712890374892013748902719347890127340891273498127";

  int len = strlen(num);
  int thread_nums = len / 8 + 1;

  pthread_t threads[thread_nums];

  char **threads_data = malloc(thread_nums * sizeof(char *));
  int **res = malloc(thread_nums * sizeof(int *));
  //   for (int i = 0; i < thread_nums; i++) {
  //     threads_data[i] = num + 8 * i;
  //   }

  for (int i = 0; i < thread_nums; i++) {
    int start = 8 * i;
    int chunk_len = (start + 8 <= len) ? 8 : (len - start);

    threads_data[i] = malloc(chunk_len + 1);
    strncpy(threads_data[i], num + start, chunk_len);
    threads_data[i][chunk_len] = '\0';
  }
  for (int i = 0; i < thread_nums; i++) {
    pthread_create(&threads[i], NULL, thread_func, threads_data[i]);
  }

  for (int i = 0; i < thread_nums; i++) {
    pthread_join(threads[i], (void *)&res[i]);
  }

  int final = 0;
  for (int i = 0; i < thread_nums; i++) {
    final += *res[i];
    free(res[i]);
  }
  free(res);
  free(threads_data);

  char str[thread_nums];
  sprintf(str, "%d", final);
  Digits d = {str, strlen(str)};
  final = collapsing_sum(d);
  printf("This is the final result: %d \n", final);

  Digits c = {num, strlen(num)};
  int check = collapsing_sum(c);
  printf("this is the check result: %d \n", check);
  return 0;
}