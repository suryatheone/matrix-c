#include "../include/matrix.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Matrix *createMatrix(int rows, int cols, float elemen, bool identity) {
  if (rows <= 0 || cols <= 0) {
    fprintf(stderr, "Matrix dimensions must be positive.");
    return NULL;
  }

  Matrix *matrix = malloc(sizeof(Matrix));
  if (!matrix) {
    fprintf(stderr, "Allocation memory for Matrix struct failed.");
    return NULL;
  }
  matrix->rows = rows;
  matrix->cols = cols;

  matrix->values = malloc(rows * sizeof(*(matrix->values)));
  if (!matrix->values) {
    fprintf(stderr, "Allocation memory for row pointers failed.");
    free(matrix);
    return NULL;
  }

  float *data_block = malloc(rows * cols * sizeof(float));
  if (!data_block) {
    fprintf(stderr, "Allocation memory for matrix data failed.");
    free(matrix->values);
    free(matrix);
    return NULL;
  }

  for (int i = 0; i < rows; i++) {
    matrix->values[i] = data_block + i * cols;
    for (int j = 0; j < cols; j++) {
      if (identity) {
        matrix->values[i][j] = (i == j) ? 1.0f : 0.0f;
      } else {
        matrix->values[i][j] = elemen;
      }
    }
  }

  return matrix;
}

Matrix *matrixAddition(Matrix *a, Matrix *b) {
  if (a->rows != b->rows || a->cols != b->cols) {
    fprintf(stderr, "Error: The matrix sizes are not the same for addition.");
    return NULL;
  }

  Matrix *matrix = createMatrix(a->rows, a->cols, 0, false);
  if (!matrix)
    return NULL;

  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j < a->cols; j++) {
      matrix->values[i][j] = a->values[i][j] + b->values[i][j];
    }
  }

  return matrix;
}

Matrix *matrixSubtraction(Matrix *a, Matrix *b) {
  if (a->rows != b->rows || a->cols != b->cols) {
    fprintf(stderr, "Error: The matrix sizes are not the same for subtraction.");
    return NULL;
  }

  Matrix *matrix = createMatrix(a->rows, a->cols, 0, false);
  if (!matrix)
    return NULL;

  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j < a->cols; j++) {
      matrix->values[i][j] = a->values[i][j] - b->values[i][j];
    }
  }

  return matrix;
}

Matrix *matrixMultiplication(Matrix *a, Matrix *b) {
  if (!a || !b || a->cols != b->rows) {
    fprintf(stderr, "Error: Matrix dimensions are not valid for multiplication (a->cols must equal b->rows).");
    return NULL;
  }

  Matrix *matrix = createMatrix(a->rows, b->cols, 0, false);
  if (!matrix)
    return NULL;

  for (int i = 0; i < matrix->rows; i++) {
    for (int j = 0; j < matrix->cols; j++) {
      for (int k = 0; k < a->cols; k++) {
        matrix->values[i][j] += a->values[i][k] * b->values[k][j];
      }
    }
  }

  return matrix;
}

void transposeMatrix(Matrix *m) {
  if (!m || m->rows != m->cols) {
    fprintf(stderr, "Error: In-place transpose is only supported for square matrices.");
    return;
  }

  for (int i = 0; i < m->rows; i++) {
    for (int j = i + 1; j < m->cols; j++) {
      float tmp = m->values[i][j];
      m->values[i][j] = m->values[j][i];
      m->values[j][i] = tmp;
    }
  }
}

void scalarMultiplication(Matrix *m, float scalar) {
  if (!m)
    return;

  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->cols; j++) {
      m->values[i][j] *= scalar;
    }
  }
}

void freeMatrix(Matrix *m) {
  if (!m)
    return;

  if (m->values) {
    free(m->values[0]); 
  }

  free(m->values);
  free(m);
}
