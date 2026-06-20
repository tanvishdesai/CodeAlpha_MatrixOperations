#include <stdio.h>

#define MAX_SIZE 10

void readMatrix(int rows, int cols, int matrix[MAX_SIZE][MAX_SIZE], const char *name) {
    printf("\nEnter elements of %s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("  [%d][%d]: ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
}

void displayMatrix(int rows, int cols, int matrix[MAX_SIZE][MAX_SIZE], const char *name) {
    printf("\n%s:\n", name);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int r1, int c1, int a[MAX_SIZE][MAX_SIZE],
                 int r2, int c2, int b[MAX_SIZE][MAX_SIZE],
                 int result[MAX_SIZE][MAX_SIZE]) {
    if (r1 != r2 || c1 != c2) {
        printf("Error: Matrices must have the same dimensions for addition.\n");
        return;
    }

    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c1; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }

    displayMatrix(r1, c1, result, "Sum Matrix");
}

void multiplyMatrices(int r1, int c1, int a[MAX_SIZE][MAX_SIZE],
                      int r2, int c2, int b[MAX_SIZE][MAX_SIZE],
                      int result[MAX_SIZE][MAX_SIZE]) {
    if (c1 != r2) {
        printf("Error: Columns of first matrix must equal rows of second matrix.\n");
        return;
    }

    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            result[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    displayMatrix(r1, c2, result, "Product Matrix");
}

void transposeMatrix(int rows, int cols, int matrix[MAX_SIZE][MAX_SIZE],
                     int result[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }

    displayMatrix(cols, rows, result, "Transpose Matrix");
}

int main(void) {
    int choice;
    int matrixA[MAX_SIZE][MAX_SIZE];
    int matrixB[MAX_SIZE][MAX_SIZE];
    int result[MAX_SIZE][MAX_SIZE];
    int rowsA, colsA, rowsB, colsB;

    printf("=== Matrix Operations ===\n");
    printf("1. Matrix Addition\n");
    printf("2. Matrix Multiplication\n");
    printf("3. Matrix Transpose\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter rows and columns for Matrix A: ");
            scanf("%d %d", &rowsA, &colsA);
            printf("Enter rows and columns for Matrix B: ");
            scanf("%d %d", &rowsB, &colsB);
            readMatrix(rowsA, colsA, matrixA, "Matrix A");
            readMatrix(rowsB, colsB, matrixB, "Matrix B");
            displayMatrix(rowsA, colsA, matrixA, "Matrix A");
            displayMatrix(rowsB, colsB, matrixB, "Matrix B");
            addMatrices(rowsA, colsA, matrixA, rowsB, colsB, matrixB, result);
            break;

        case 2:
            printf("Enter rows and columns for Matrix A: ");
            scanf("%d %d", &rowsA, &colsA);
            printf("Enter rows and columns for Matrix B: ");
            scanf("%d %d", &rowsB, &colsB);
            readMatrix(rowsA, colsA, matrixA, "Matrix A");
            readMatrix(rowsB, colsB, matrixB, "Matrix B");
            displayMatrix(rowsA, colsA, matrixA, "Matrix A");
            displayMatrix(rowsB, colsB, matrixB, "Matrix B");
            multiplyMatrices(rowsA, colsA, matrixA, rowsB, colsB, matrixB, result);
            break;

        case 3:
            printf("Enter rows and columns for Matrix: ");
            scanf("%d %d", &rowsA, &colsA);
            readMatrix(rowsA, colsA, matrixA, "Matrix");
            displayMatrix(rowsA, colsA, matrixA, "Original Matrix");
            transposeMatrix(rowsA, colsA, matrixA, result);
            break;

        default:
            printf("Invalid choice.\n");
            return 1;
    }

    return 0;
}
