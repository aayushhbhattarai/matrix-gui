#include "matrix.h"

int matrix_multiply(const Matrix *a, const Matrix *b, Matrix *result)
{
    if (a->cols != b->rows)
        return 0;

    result->rows = a->rows;
    result->cols = b->cols;

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            result->data[i][j] = 0;
            for (int k = 0; k < a->cols; k++)
                result->data[i][j] += a->data[i][k] * b->data[k][j];
        }
    }
    return 1;
}
