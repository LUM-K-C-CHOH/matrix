#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 20          // Matrix dimension (20 x 20)
#define NUM_THREADS 10  // Total number of threads

// Global matrices
int A[MAX][MAX];
int B[MAX][MAX];
int sum[MAX][MAX];
int diff[MAX][MAX];
int prod[MAX][MAX];

// Struct for passing row range to each thread
typedef struct {
    int startRow;   // inclusive
    int endRow;     // inclusive
} ThreadData;

// Function prototypes
void fillMatrix(int m[MAX][MAX]);
void printMatrix(const char *label, int m[MAX][MAX]);

void *computeSum(void *arg);
void *computeDiff(void *arg);
void *computeProduct(void *arg);

int main(void) {
    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    int i;

    // Optional: deterministic values instead of rand() if you want
    srand(0);

    // Fill A and B with some values
    fillMatrix(A);
    fillMatrix(B);

    // --------- PARALLEL MATRIX SUM (A + B) ---------
    {
        int rowsPerThread = MAX / NUM_THREADS;    // 20 / 10 = 2
        int currentRow = 0;

        for (i = 0; i < NUM_THREADS; i++) {
            threadData[i].startRow = currentRow;
            threadData[i].endRow = currentRow + rowsPerThread - 1;
            currentRow += rowsPerThread;

            if (pthread_create(&threads[i], NULL, computeSum, &threadData[i]) != 0) {
                perror("pthread_create (sum)");
                exit(EXIT_FAILURE);
            }
        }

        for (i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
    }

    // --------- PARALLEL MATRIX DIFF (A - B) ---------
    {
        int rowsPerThread = MAX / NUM_THREADS;
        int currentRow = 0;

        for (i = 0; i < NUM_THREADS; i++) {
            threadData[i].startRow = currentRow;
            threadData[i].endRow = currentRow + rowsPerThread - 1;
            currentRow += rowsPerThread;

            if (pthread_create(&threads[i], NULL, computeDiff, &threadData[i]) != 0) {
                perror("pthread_create (diff)");
                exit(EXIT_FAILURE);
            }
        }

        for (i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
    }

    // --------- PARALLEL MATRIX PRODUCT (A x B) ---------
    {
        int rowsPerThread = MAX / NUM_THREADS;
        int currentRow = 0;

        for (i = 0; i < NUM_THREADS; i++) {
            threadData[i].startRow = currentRow;
            threadData[i].endRow = currentRow + rowsPerThread - 1;
            currentRow += rowsPerThread;

            if (pthread_create(&threads[i], NULL, computeProduct, &threadData[i]) != 0) {
                perror("pthread_create (product)");
                exit(EXIT_FAILURE);
            }
        }

        for (i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
    }

    // Print results (if your template already prints, you can remove these)
    printf("Matrix A:\n");
    printMatrix("A", A);

    printf("\nMatrix B:\n");
    printMatrix("B", B);

    printf("\nA + B (Sum):\n");
    printMatrix("Sum", sum);

    printf("\nA - B (Difference):\n");
    printMatrix("Diff", diff);

    printf("\nA x B (Product):\n");
    printMatrix("Prod", prod);

    return 0;
}

// Fill a matrix with some test values
void fillMatrix(int m[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            // Small integers so output is readable; change if your template says otherwise
            m[i][j] = (i + j) % 10;
        }
    }
}

// Nicely print a matrix
void printMatrix(const char *label, int m[MAX][MAX]) {
    (void)label; // label is unused, but kept in case your template wants it
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%4d", m[i][j]);
        }
        printf("\n");
    }
}

// Thread function to compute A + B into sum for a range of rows
void *computeSum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->startRow; i <= data->endRow; i++) {
        for (int j = 0; j < MAX; j++) {
            sum[i][j] = A[i][j] + B[i][j];
        }
    }
    return NULL;
}

// Thread function to compute A - B into diff for a range of rows
void *computeDiff(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->startRow; i <= data->endRow; i++) {
        for (int j = 0; j < MAX; j++) {
            diff[i][j] = A[i][j] - B[i][j];
        }
    }
    return NULL;
}

// Thread function to compute matrix product A x B into prod for a range of rows
void *computeProduct(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->startRow; i <= data->endRow; i++) {
        for (int j = 0; j < MAX; j++) {
            int sumVal = 0;
            for (int k = 0; k < MAX; k++) {
                sumVal += A[i][k] * B[k][j];
            }
            prod[i][j] = sumVal;
        }
    }
    return NULL;
}