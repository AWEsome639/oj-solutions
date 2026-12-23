#include <bits/stdc++.h>
const int n = 512, N = n;

// Standard matrix multiplication: c = a * b
void multiply (int c[N][N], int a[N][N], int b[N][N]) {
    // For each row of a
    for (int i = 0; i < n; ++i) {
        // For each column of b
        for (int j = 0; j < n; ++j) {
            int sum = 0;
            // Dot product of row i of a and column j of b
            for (int k = 0; k < n; ++k) {
                sum += a[i][k] * b[k][j];
            }
            c[i][j] = sum;
        }
    }
}

int c[N][N], a[N][N], b[N][N];

int main() {
    int seedA, seedB;
    scanf("%d%d", &seedA, &seedB);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = ((i | j) + j) ^ seedA;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            b[i][j] = ((i & j) + i) ^ seedB;
    multiply(c, a, b);
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = 0; j < n; j++) sum ^= c[i][j];
        printf("%d\n", sum);
    }
}
