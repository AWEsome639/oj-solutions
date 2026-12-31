#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static int A[505][505];
int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int M, N;
        scanf("%d %d", &M, &N);
        for (int j = 0; j < N; j++) {
            for (int i = 0; i < M; i++) {
                if (i == 0 && j == 0) { A[0][0] = 1; continue; }
                long long v = 0;
                if (i >= 1) v += A[i-1][j];
                if (i >= 2) v += 2LL * A[i-2][j];
                if (j >= 1) v += A[i][j-1];
                if (j >= 2) v += 2LL * A[i][j-2];
                A[i][j] = (int)(v % MOD);
            }
        }
        printf("%d\n", A[M-1][N-1]);
    }
    return 0;
}
