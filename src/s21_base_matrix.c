#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (rows >= 0 && columns >= 0 && result != 0) {
    result->rows = rows;
    result->columns = columns;

    result->matrix = (double **)calloc(rows, sizeof(double *));
    if (result->matrix != NULL) {
      s21_create_operation(rows, columns, result);
    } else {
      answer = S21_MATRIX_ERROR;
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}

int s21_create_operation(int rows, int columns, matrix_t *result) {
  int answer = S21_MATRIX_OK;
  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));

    if (result->matrix[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(result->matrix[i]);
      }
      free(result->matrix);
      result->matrix = NULL;
      answer = S21_MATRIX_ERROR;
    }
  }

  return answer;
}

void s21_remove_matrix(matrix_t *A) {
  if (A != NULL && A->matrix != NULL) {
    for (int i = 0; i < A->rows; i++) {
      free(A->matrix[i]);
    }
    free(A->matrix);
    A->matrix = NULL;
  }
  if (A != NULL) {
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int answer = SUCCESS;

  if (!s21_is_matrix_valid(A, B)) {
    answer = FAILURE;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    answer = FAILURE;
  } else {
    answer = s21_eq_operation(A, B);
  }

  return answer;
}

int s21_eq_operation(matrix_t *A, matrix_t *B) {
  int answer = SUCCESS;
  for (int i = 0; i < A->rows && answer == SUCCESS; i++) {
    for (int j = 0; j < A->columns && answer == SUCCESS; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPS) {
        answer = FAILURE;
      }
    }
  }
  return answer;
}