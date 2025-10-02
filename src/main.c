#include "../include/matrix.h"
#include <stdio.h>
#include <stdlib.h>

void printMatrix(const char *name, const Matrix *m) {
  if (!m) {
    printf("%s is NULL.\n", name);
    return;
  }

  printf("%s (%dx%d):\n", name, m->rows, m->cols);
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->cols; j++) {
      printf("%f ", m->values[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

int main(void) {
  system("clear");

  printf("Simple Matrix Operations Demo\n\n");

  Matrix *A = createMatrix(3, 3, 1, false);
  Matrix *B = createMatrix(3, 3, 2, false);

  printf("Initial Matrices:\n");
  printMatrix("Matrix A", A);
  printMatrix("Matrix B", B);

  Matrix *C = matrixAddition(A, B);
  printf("Matrix C = A + B:\n");
  printMatrix("Matrix C", C);

  Matrix *D = matrixSubtraction(A, B);
  printf("Matrix D = A - B:\n");
  printMatrix("Matrix D", D);

  Matrix *E = matrixMultiplication(A, B);
  printf("Matrix E = A * B:\n");
  printMatrix("Matrix E", E);

  transposeMatrix(A);
  printf("Matrix A transposed:\n");
  printMatrix("Matrix A", A);

  scalarMultiplication(B, 5);
  printf("Matrix B after scalar multiplication by 5:\n");
  printMatrix("Matrix B", B);

  freeMatrix(A);
  freeMatrix(B);
  freeMatrix(C);
  freeMatrix(D);
  freeMatrix(E);

  return 0;
}
