#include "s21_matrix.h"

int s21_is_matrix_valid(matrix_t *A, matrix_t *B) {
  int answer = SUCCESS;
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL) {
    answer = FAILURE;
  }

  return answer;
}

int s21_is_matrix_valid_arithmetic(matrix_t *M) {
  return (M != NULL && M->matrix != NULL && M->rows > 0 && M->columns > 0);
}

int s21_is_matrix_same_size(matrix_t *A, matrix_t *B) {
  return (A->rows == B->rows && A->columns == B->columns);
}