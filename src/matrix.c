#include "../include/matrix.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Matrix *createMatrix(int rows, int cols, float elemen, bool identity) {
  Matrix *matrix = malloc(sizeof(Matrix));
  if (!matrix) {
    fprintf(stderr, "Allocation memory failed.\n");
    exit(EXIT_FAILURE);
  }

  matrix->rows = rows;
  matrix->cols = cols;

  matrix->values = malloc(rows * sizeof(*(matrix->values)));
  if (!matrix->values) {
    fprintf(stderr, "Allocation memory failed.\n");
    free(matrix);
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < rows; i++) {
    matrix->values[i] = malloc(cols * sizeof(**(matrix->values)));
    if (!matrix->values[i]) {
      fprintf(stderr, "Allocation memory failed.\n");
      for (int k = 0; k < i; k++)
        free(matrix->values[k]);
      free(matrix->values);
      free(matrix);
      exit(EXIT_FAILURE);
    }

    for (int j = 0; j < cols; j++) {
      matrix->values[i][j] = elemen;
    }
  }

  if (identity && rows == cols && elemen == 1) {
    for (int i = 0; i < rows; i++) {
      matrix->values[i][i] = 1;
    }
  }

  return matrix;
}

Matrix *matrixAddition(Matrix *a, Matrix *b) {
  Matrix *matrix = NULL;

  if (a->rows == b->rows && a->cols == b->cols) {
    matrix = createMatrix(a->rows, a->cols, 0, false);

    for (int i = 0; i < a->rows; i++) {
      for (int j = 0; j < a->cols; j++) {
        matrix->values[i][j] = a->values[i][j] + b->values[i][j];
      }
    }
  }

  else {
    printf("Error: the matrix sizes are not the same for addition.\n");
    return NULL;
  }

  return matrix;
}

Matrix *matrixSubtraction(Matrix *a, Matrix *b) {
  Matrix *matrix = NULL;

  if (a->rows == b->rows && a->cols == b->cols) {
    matrix = createMatrix(a->rows, a->cols, 0, false);

    for (int i = 0; i < a->rows; i++) {
      for (int j = 0; j < a->cols; j++) {
        matrix->values[i][j] = a->values[i][j] - b->values[i][j];
      }
    }
  }

  else {
    printf("Error: the matrix sizes are not the same for addition.\n");
    return NULL;
  }

  return matrix;
}

Matrix *matrixMultiplication(Matrix *a, Matrix *b) {
  if (!a || !b || a->rows != b->cols) {
    return NULL;
  }

  Matrix *matrix = createMatrix(a->rows, b->cols, 0, false);
  if (!matrix || !matrix->values) {
    fprintf(stderr, "Allocation memory failed.\n");
    exit(EXIT_FAILURE);
  }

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
  if (!m || m->rows != m->cols)
    return;

  if (m->rows == m->cols) {
    for (int i = 0; i < (m->rows - 1); i++) {
      for (int j = 0; j < (m->cols - 1); j++) {
        int tmp = m->values[i][j];

        m->values[i][j] = m->values[j][i];
        m->values[j][i] = tmp;
      }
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

  for (int i = 0; i < m->rows; i++) {
    free(m->values[i]);
  }
}
