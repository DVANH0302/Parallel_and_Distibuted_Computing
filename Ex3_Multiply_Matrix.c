#include <stdio.h>
#include <stdlib.h>

double **buildMatrix(int rows, int cols) {
  double **A = malloc(rows * sizeof(double *));

  for (int i = 0; i < rows; i++) {
    A[i] = (double *)malloc(cols * sizeof(double));
    for (int j = 0; j < cols; j++) {
      A[i][j] = (double)rand() / RAND_MAX;
    }
  }

  return A;
}

double **multiply(double **A, double **B, int ar, int ac, int br, int bc) {
  int cr = ar;
  int cc = bc;
  int k = ac;
  double **C = buildMatrix(cr, cc);

  for (int i = 0; i < cr; i++) {
    for (int j = 0; j < cc; j++) {
      double s = 0;
      for (int k = 0; k < ac; k++) {
        s += A[i][k] * B[k][j];
      }
      C[i][j] = s;
    }
  }
  return C;
}

int main(void) {
  int ar, ac;
  int br, bc;

  printf("Rows and Columns of A:");
  scanf("%d %d", &ar, &ac);
  printf("\nRows and Columns of B:");
  scanf("%d %d", &br, &bc);

  if (ac != br) {
    printf("Invalid multiplication of A and B");
    return 0;
  }

  double **A = buildMatrix(ar, ac);
  double **B = buildMatrix(br, bc);

  double **C = multiply(A, B, ar, ac, br, bc);

  for (int i = 0; i < ar; i++) {
    for (int j = 0; j < bc; j++) {
      printf("%.2f ", C[i][j]);
    }
    printf("\n");
  };

  for (int i = 0; i < ar; i++)
    free(A[i]);
  free(A);

  for (int i = 0; i < br; i++)
    free(B[i]);
  free(B);

  for (int i = 0; i < ar; i++)
    free(C[i]);
  free(C);
  return 0;
}