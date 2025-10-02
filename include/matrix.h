#ifndef MATRIX_H
#define MATRIX_H

#include <stdbool.h>

typedef struct {
  int rows, cols;
  float **values;
} Matrix;

Matrix *createMatrix(int rows, int cols, float fill_value, bool identity);
Matrix *matrixAddition(Matrix *a, Matrix *b);
Matrix *matrixSubtraction(Matrix *a, Matrix *b);
Matrix *matrixMultiplication(Matrix *a, Matrix *b);
void transposeMatrix(Matrix *m);
void scalarMultiplication(Matrix *m, float scalar);
void freeMatrix(Matrix *m);

#endif
