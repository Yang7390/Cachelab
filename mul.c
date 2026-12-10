/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, ii, kk, kk0;
    int a, c0, c1, c2, c3, c4, c5, c6, c7;

    if (M == 32 && N == 32) {
        for (i = 0; i < 32; i += 8) {               /* 输出行块 */
            for (j = 0; j < 32; j += 8) {           /* 输出列块 */
                for (kk0 = 0; kk0 < 32; kk0 += 8) { /* k 块 */
                    for (ii = i; ii < i + 8; ii++) {
                        /* 该输出行的 8 个部分和驻留寄存器 */
                        c0 = 0; c1 = 0; c2 = 0; c3 = 0;
                        c4 = 0; c5 = 0; c6 = 0; c7 = 0;

                        /* 只扫本 k 块的 8 行：B 的 8 个块占 8 个不同组 */
                        for (kk = kk0; kk < kk0 + 8; kk++) {
                            a = A[ii][kk];           /* 连续用 8 次 */
                            c0 += a * B[kk][j];
                            c1 += a * B[kk][j + 1];
                            c2 += a * B[kk][j + 2];
                            c3 += a * B[kk][j + 3];
                            c4 += a * B[kk][j + 4];
                            c5 += a * B[kk][j + 5];
                            c6 += a * B[kk][j + 6];
                            c7 += a * B[kk][j + 7];
                        }

                        if (kk0 == 0) {              /* 第一个 k 块：写入 */
                            C[ii][j]     = c0;  C[ii][j + 1] = c1;
                            C[ii][j + 2] = c2;  C[ii][j + 3] = c3;
                            C[ii][j + 4] = c4;  C[ii][j + 5] = c5;
                            C[ii][j + 6] = c6;  C[ii][j + 7] = c7;
                        } else {                     /* 后续 k 块：累加 */
                            C[ii][j]     += c0;  C[ii][j + 1] += c1;
                            C[ii][j + 2] += c2;  C[ii][j + 3] += c3;
                            C[ii][j + 4] += c4;  C[ii][j + 5] += c5;
                            C[ii][j + 6] += c6;  C[ii][j + 7] += c7;
                        }
                    }
                }
            }
        }
        return;
    }

    /* 其他尺寸：朴素三重循环，保证正确性 */
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            c0 = 0;
            for (kk = 0; kk < M; kk++)
                c0 += A[i][kk] * B[kk][j];
            C[i][j] = c0;
        }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
