#include <stdio.h>
#include <stdlib.h>

/*
Exercise 1: Write a program based on the above program that performs the
following steps:
1. Ask the user to enter the size n of the array;
2. Initializes an array with n elements;
3. Populates each element in this array with random decimal fractions between 0
and 1; and
4. Prints the array.
Note: If you are not sure how to generate random decimal fractions between 0 and
1, please refer to the Generating Random Numbers subsection in the Further
Reading and Practice at Home section. It is recommended that you use
arc4random() , not rand() .
*/

int main(void) {
  int n;
  printf("Enter the size of the array: ");
  scanf("%d", &n);
  printf("\n");
  double *arr = (double *)malloc(n * sizeof(double));

  for (int i = 0; i < n; i++) {
    arr[i] = (double)rand() / RAND_MAX;
  }

  for (int i = 0; i < n; i++) {
    printf("%f, ", arr[i]);
  }
  printf("\n");
  return 0;
}