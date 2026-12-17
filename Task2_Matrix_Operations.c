#include <stdio.h>

#define MAX 10

void readMatrix(int matrix[MAX][MAX], int rows, int cols, const char *name);
void displayMatrix(int matrix[MAX][MAX], int rows, int cols);
void addMatrices(int a[MAX][MAX], int b[MAX][MAX], int rows, int cols);
void multiplyMatrices(int a[MAX][MAX], int b[MAX][MAX],
                      int r1, int c1, int r2, int c2);
void transposeMatrix(int a[MAX][MAX], int rows, int cols);

int main(void) {
    int a[MAX][MAX], b[MAX][MAX];
    int r1, c1, r2, c2;
    int choice;

    do {
        printf("\n===== MATRIX OPERATIONS =====\n");
        printf("1. Matrix Addition\n");
        printf("2. Matrix Multiplication\n");
        printf("3. Transpose of a Matrix\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                printf("Enter rows and columns for both matrices: ");
                scanf("%d %d", &r1, &c1);
                if (r1 < 1 || r1 > MAX || c1 < 1 || c1 > MAX) {
                    printf("Dimensions must be between 1 and %d.\n", MAX);
                    break;
                }
                readMatrix(a, r1, c1, "first");
                readMatrix(b, r1, c1, "second");
                addMatrices(a, b, r1, c1);
                break;

            case 2:
                printf("Enter rows and columns of first matrix: ");
                scanf("%d %d", &r1, &c1);
                printf("Enter rows and columns of second matrix: ");
                scanf("%d %d", &r2, &c2);

                if (r1 < 1 || r1 > MAX || c1 < 1 || c1 > MAX ||
                    r2 < 1 || r2 > MAX || c2 < 1 || c2 > MAX) {
                    printf("Dimensions must be between 1 and %d.\n", MAX);
                    break;
                }
                if (c1 != r2) {
                    printf("Multiplication is not possible: columns of the "
                           "first matrix must equal rows of the second.\n");
                    break;
                }
                readMatrix(a, r1, c1, "first");
                readMatrix(b, r2, c2, "second");
                multiplyMatrices(a, b, r1, c1, r2, c2);
                break;

            case 3:
                printf("Enter rows and columns: ");
                scanf("%d %d", &r1, &c1);
                if (r1 < 1 || r1 > MAX || c1 < 1 || c1 > MAX) {
                    printf("Dimensions must be between 1 and %d.\n", MAX);
                    break;
                }
                readMatrix(a, r1, c1, "the");
                transposeMatrix(a, r1, c1);
                break;

            case 4:
                printf("Exiting Matrix Operations.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}

void readMatrix(int matrix[MAX][MAX], int rows, int cols, const char *name) {
    int i, j;
    printf("Enter elements of %s matrix (%d x %d):\n", name, rows, cols);
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
}

void displayMatrix(int matrix[MAX][MAX], int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int a[MAX][MAX], int b[MAX][MAX], int rows, int cols) {
    int result[MAX][MAX], i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
    printf("Sum of the matrices:\n");
    displayMatrix(result, rows, cols);
}

void multiplyMatrices(int a[MAX][MAX], int b[MAX][MAX],
                      int r1, int c1, int r2, int c2) {
    int result[MAX][MAX] = {0};
    int i, j, k;
    (void)r2;

    for (i = 0; i < r1; i++) {
        for (j = 0; j < c2; j++) {
            for (k = 0; k < c1; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    printf("Product of the matrices:\n");
    displayMatrix(result, r1, c2);
}

void transposeMatrix(int a[MAX][MAX], int rows, int cols) {
    int result[MAX][MAX], i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            result[j][i] = a[i][j];
        }
    }
    printf("Transpose of the matrix:\n");
    displayMatrix(result, cols, rows);
}
