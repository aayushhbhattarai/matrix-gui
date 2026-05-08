#ifndef MATRIX_H
#define MATRIX_H

#define MAX_DIM 8

typedef struct {
    int data[MAX_DIM][MAX_DIM];
    int rows;
    int cols;
} Matrix;

/* Returns 1 on success, 0 if dimensions are incompatible */
int matrix_multiply(const Matrix *a, const Matrix *b, Matrix *result);

#endif /* MATRIX_H */
