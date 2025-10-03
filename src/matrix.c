#include "../include/matrix.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Matrix *createMatrix(int rows, int cols, float fill_value, bool identity) {
  if (rows <= 0 || cols <= 0) {
    fprintf(stderr, "Matrix dimensions must be positive.\n");
    return NULL;
  }

  Matrix *new_matrix = malloc(sizeof(Matrix));
  if (!new_matrix) {
    fprintf(stderr, "Allocation memory for Matrix struct failed.\n");
    return NULL;
  }
  new_matrix->rows = rows;
  new_matrix->cols = cols;

  new_matrix->values = malloc(rows * sizeof(*(new_matrix->values)));
  if (!new_matrix->values) {
    fprintf(stderr, "Allocation memory for row pointers failed.\n");
    free(new_matrix);
    return NULL;
  }

  float *data_block = malloc(rows * cols * sizeof(float));
  if (!data_block) {
    fprintf(stderr, "Allocation memory for matrix data failed.\n");
    free(new_matrix->values);
    free(new_matrix);
    return NULL;
  }

  for (int i = 0; i < rows; i++) {
    new_matrix->values[i] = data_block + i * cols;
    for (int j = 0; j < cols; j++) {
      if (identity) {
        new_matrix->values[i][j] = (i == j) ? 1.0f : 0.0f;
      } else {
        new_matrix->values[i][j] = fill_value;
      }
    }
  }

  return new_matrix;
}

Matrix *matrixAddition(Matrix *a, Matrix *b) {
  if (a->rows != b->rows || a->cols != b->cols) {
    fprintf(stderr, "Error: The matrix sizes are not the same for addition.\n");
    return NULL;
  }

  Matrix *result_matrix = createMatrix(a->rows, a->cols, 0, false);
  if (!result_matrix)
    return NULL;

  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j < a->cols; j++) {
      result_matrix->values[i][j] = a->values[i][j] + b->values[i][j];
    }
  }

  return result_matrix;
}

Matrix *matrixSubtraction(Matrix *a, Matrix *b) {
  if (a->rows != b->rows || a->cols != b->cols) {
    fprintf(stderr,
            "Error: The matrix sizes are not the same for subtraction.\n");
    return NULL;
  }

  Matrix *result_matrix = createMatrix(a->rows, a->cols, 0, false);
  if (!result_matrix)
    return NULL;

  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j < a->cols; j++) {
      result_matrix->values[i][j] = a->values[i][j] - b->values[i][j];
    }
  }

  return result_matrix;
}

Matrix *matrixMultiplication(Matrix *a, Matrix *b) {
  if (!a || !b || a->cols != b->rows) {
    fprintf(stderr, "Error: Matrix dimensions are not valid for multiplication "
                    "(a->cols must equal b->rows).\n");
    return NULL;
  }

  Matrix *result_matrix = createMatrix(a->rows, b->cols, 0, false);
  if (!result_matrix)
    return NULL;

  for (int i = 0; i < result_matrix->rows; i++) {
    for (int j = 0; j < result_matrix->cols; j++) {
      for (int k = 0; k < a->cols; k++) {
        result_matrix->values[i][j] += a->values[i][k] * b->values[k][j];
      }
    }
  }

  return result_matrix;
}

void transposeMatrix(Matrix *m) {
  if (!m || m->rows != m->cols) {
    fprintf(
        stderr,
        "Error: In-place transpose is only supported for square matrices.\n");
    return;
  }

  for (int i = 0; i < m->rows; i++) {
    for (int j = i + 1; j < m->cols; j++) {
      float temp_value = m->values[i][j];
      m->values[i][j] = m->values[j][i];
      m->values[j][i] = temp_value;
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
