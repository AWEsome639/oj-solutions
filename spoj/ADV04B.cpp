#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 1000003;
// Maximum n in input is 1000, so we need D[1000][1000]
const int MAXN = 1000;

// Delannoy numbers
int D[MAXN + 1][MAXN + 1];

int main() {
    // Precompute Delannoy numbers
    // D[0][0] = 1
    D[0][0] = 1;
    for (int i = 0; i <= MAXN; ++i) {
        for (int j = 0; j <= MAXN; ++j) {
            if (i == 0 && j == 0) continue;
            int val = 0;
            if (i > 0) val = (val + D[i - 1][j]) % MOD;
            if (j > 0) val = (val + D[i][j - 1]) % MOD;
            if (i > 0 && j > 0) val = (val + D[i - 1][j - 1]) % MOD;
            D[i][j] = val;
        }
    }

    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        printf("%d\n", D[n - 1][n - 1]);
    }
    return 0;
}
