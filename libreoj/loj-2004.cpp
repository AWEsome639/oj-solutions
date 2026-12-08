// LOJ 2004 「SDOI2017」硬币游戏
// 经典结论：设 p_i 为第 i 个串获胜概率，E 为停时期望，则
//   for each i:  sum_j p_j * C(j,i) = E ,  C(j,i)=sum_{k: suf_k(s_j)==pref_k(s_i)} 2^k
// 加上 sum p_j = 1，共 n+1 个方程。把权重改为 2^{k-m} 避免溢出。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>

static int n, m;
static char pat[305][305];
static int failA[305][305];

// 高斯消元：A 为 (n+1) x (n+2) 增广矩阵
static double A[306][307];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++) {
        scanf("%s", pat[i]);
        // KMP fail for pattern i
        int *f = failA[i];
        f[0] = 0;
        for (int j = 1; j < m; j++) {
            int k = f[j - 1];
            while (k > 0 && pat[i][j] != pat[i][k]) k = f[k - 1];
            if (pat[i][j] == pat[i][k]) k++;
            f[j] = k;
        }
    }
    if (n == 1) { printf("1.0000000000\n"); return 0; }

    int N = n + 1;   // unknowns: p_0..p_{n-1}, E
    for (int i = 0; i < n; i++) {  // n 个方程
        for (int j = 0; j < n; j++) {
            // C(j,i): overlaps of s_j's suffixes with s_i's prefixes
            const char *si = pat[i], *sj = pat[j];
            const int *f = failA[i];
            int q = 0;
            double val = 0.0;
            for (int c = 0; c < m; c++) {
                char ch = sj[c];
                while (q > 0 && ch != si[q]) q = f[q - 1];
                if (ch == si[q]) q++;
                if (q == m) { val += ldexp(1.0, 0); q = f[m - 1]; }
            }
            int k = q;
            while (k > 0) { val += ldexp(1.0, k - m); k = f[k - 1]; }
            A[i][j] = val;
        }
        A[i][n] = -1.0;  // -E
        A[i][N] = 0.0;
    }
    for (int j = 0; j <= n; j++) A[n][j] = (j < n ? 1.0 : 0.0);
    A[n][N] = 1.0;

    // gaussian elimination with partial pivoting
    for (int col = 0; col < N; col++) {
        int piv = col;
        for (int r = col + 1; r < N; r++)
            if (fabs(A[r][col]) > fabs(A[piv][col])) piv = r;
        if (piv != col) for (int c = 0; c <= N; c++) { double t = A[piv][c]; A[piv][c] = A[col][c]; A[col][c] = t; }
        double d = A[col][col];
        if (fabs(d) < 1e-15) d = 1e-15 * (d < 0 ? -1 : 1);
        for (int c = col; c <= N; c++) A[col][c] /= d;
        for (int r = 0; r < N; r++) {
            if (r == col) continue;
            double f = A[r][col];
            if (f == 0.0) continue;
            for (int c = col; c <= N; c++) A[r][c] -= f * A[col][c];
        }
    }
    for (int i = 0; i < n; i++) {
        double v = A[i][N];
        if (v < 0 && v > -1e-9) v = 0;
        printf("%.10f\n", v);
    }
    return 0;
}
