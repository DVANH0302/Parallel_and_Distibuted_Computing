#include <stdio.h>
#include <stdlib.h>
/*
Exercise 2: Write a program based that performs the following steps:
4
1. Ask the user to enter the size of a matrix with n rows and m columns;
2. Initializes a matrix with n rows and m columns;
3. Populates each element in this matrix with random decimal fractions between 0
and 1; and
4. Prints this matrix.
*/
int main(void) {
  int n, m;
  printf("Enter size of rows and columns: ");
  scanf("%d %d", &n, &m);

  double **arr = malloc(n * sizeof(double *));

  for (int i = 0; i < n; i++) {
    arr[i] = (double *)malloc(m * sizeof(double));
    for (int j = 0; j < m; j++) {
      arr[i][j] = (double)rand() / RAND_MAX;
    }
  }

  for (int i = 0; i < n; i++) {

    for (int j = 0; j < m; j++) {
      printf("%.2f ", arr[i][j]);
    }
    printf("\n");
  }

  return 0;
}