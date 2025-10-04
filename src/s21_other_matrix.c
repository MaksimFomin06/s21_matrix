#include "s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (s21_is_matrix_valid_arithmetic(A) && result != NULL) {
    int create = s21_create_matrix(A->columns, A->rows, result);
    if (create != S21_MATRIX_OK) {
      answer = create;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[j][i] = A->matrix[i][j];
        }
      }
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (s21_is_matrix_valid_arithmetic(A) && result != NULL) {
    if (A->rows == A->columns) {
      int create = s21_create_matrix(A->rows, A->columns, result);
      if (create != S21_MATRIX_OK) {
        answer = create;
      } else {
        if (A->rows == 1) {
          result->matrix[0][0] = 1;
        } else {
          s21_calc_operation(A, result);
        }
      }
    } else {
      answer = S21_MATRIX_CALCULATION_ERROR;
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}

void s21_calc_operation(matrix_t *A, matrix_t *result) {
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      matrix_t minor;
      s21_create_matrix(A->rows - 1, A->columns - 1, &minor);

      s21_calc_help(A, i, j, minor);

      double minor_det;
      s21_determinant(&minor, &minor_det);
      result->matrix[i][j] = pow(-1, i + j) * minor_det;
      s21_remove_matrix(&minor);
    }
  }
}

void s21_calc_help(matrix_t *A, int i, int j, matrix_t minor) {
  int minor_row = 0;
  for (int k = 0; k < A->rows; k++) {
    if (k == i) continue;

    int minor_col = 0;
    for (int l = 0; l < A->columns; l++) {
      if (l == j) continue;

      minor.matrix[minor_row][minor_col] = A->matrix[k][l];
      minor_col++;
    }
    minor_row++;
  }
}

int s21_determinant(matrix_t *A, double *result) {
  int answer = S21_MATRIX_OK;

  if (A == NULL || A->matrix == NULL || result == NULL) {
    answer = S21_MATRIX_ERROR;
  } else if (A->rows != A->columns) {
    answer = S21_MATRIX_CALCULATION_ERROR;
  } else {
    *result = s21_calculate_determinant(A);
  }

  return answer;
}

double s21_calculate_determinant(matrix_t *A) {
  if (A->rows == 1) {
    return A->matrix[0][0];
  }
  if (A->rows == 2) {
    return A->matrix[0][0] * A->matrix[1][1] -
           A->matrix[0][1] * A->matrix[1][0];
  }

  double det = 0;
  int sign = 1;

  for (int j = 0; j < A->columns; j++) {
    matrix_t minor;
    s21_create_matrix(A->rows - 1, A->columns - 1, &minor);

    for (int i = 1; i < A->rows; i++) {
      int minor_j = 0;
      for (int k = 0; k < A->columns; k++) {
        if (k != j) {
          minor.matrix[i - 1][minor_j] = A->matrix[i][k];
          minor_j++;
        }
      }
    }

    det += sign * A->matrix[0][j] * s21_calculate_determinant(&minor);
    sign *= -1;

    s21_remove_matrix(&minor);
  }

  return det;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int answer = S21_MATRIX_OK;

  if (s21_is_matrix_valid_arithmetic(A) && result != NULL) {
    if (A->rows == A->columns) {
      double det;
      s21_determinant(A, &det);
      if (fabs(det) > EPS) {
        matrix_t comps;
        s21_calc_complements(A, &comps);
        matrix_t transposed;
        s21_transpose(&comps, &transposed);
        s21_mult_number(&transposed, 1.0 / det, result);
        s21_remove_matrix(&comps);
        s21_remove_matrix(&transposed);
      } else {
        answer = S21_MATRIX_CALCULATION_ERROR;
      }
    } else {
      answer = S21_MATRIX_CALCULATION_ERROR;
    }
  } else {
    answer = S21_MATRIX_ERROR;
  }

  return answer;
}