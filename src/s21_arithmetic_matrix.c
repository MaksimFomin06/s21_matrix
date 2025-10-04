#include "s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (s21_is_matrix_valid_arithmetic(A) && s21_is_matrix_valid_arithmetic(B) &&
      result != NULL) {
    if (s21_is_matrix_same_size(A, B)) {
      s21_sum_operation(A, B, result);
    } else {
      answer = S21_MATRIX_CALCULATION_ERROR;
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}

int s21_sum_operation(matrix_t *A, matrix_t *B, matrix_t *result) {
  int answer = S21_MATRIX_OK;
  int create = s21_create_matrix(A->rows, A->columns, result);
  if (create != S21_MATRIX_OK) {
    answer = create;
  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      }
    }
  }
  return answer;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (s21_is_matrix_valid_arithmetic(A) && s21_is_matrix_valid_arithmetic(B) &&
      result != NULL) {
    if (s21_is_matrix_same_size(A, B)) {
      s21_sub_operation(A, B, result);
    } else {
      answer = S21_MATRIX_CALCULATION_ERROR;
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}

int s21_sub_operation(matrix_t *A, matrix_t *B, matrix_t *result) {
  int answer = S21_MATRIX_OK;
  int create = s21_create_matrix(A->rows, A->columns, result);
  if (create != S21_MATRIX_OK) {
    answer = create;
  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
      }
    }
  }
  return answer;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (s21_is_matrix_valid_arithmetic(A) && result != NULL) {
    int create = s21_create_matrix(A->rows, A->columns, result);
    if (create != S21_MATRIX_OK) {
      answer = create;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * number;
        }
      }
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (s21_is_matrix_valid_arithmetic(A) && s21_is_matrix_valid_arithmetic(B) &&
      result != NULL) {
    if (A->columns == B->rows) {
      s21_mult_operation(A, B, result);
    } else {
      answer = S21_MATRIX_CALCULATION_ERROR;
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}

int s21_mult_operation(matrix_t *A, matrix_t *B, matrix_t *result) {
  int answer = S21_MATRIX_OK;
  int create = s21_create_matrix(A->rows, B->columns, result);
  if (create != S21_MATRIX_OK) {
    answer = create;
  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < B->columns; j++) {
        result->matrix[i][j] = 0;
        for (int k = 0; k < A->columns; k++) {
          result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        }
      }
    }
  }
  return answer;
}