#include <bits/stdc++.h>
using namespace std;

// ABC367 E - Permute K times
// B_i = A_{X_i} repeatedly => final A'_i = A_{X^K(i)}.
// Functional graph: binary lifting on X, 60 bits is enough for K <= 1e18.

int main() {
    int n;
    long long K;
    if (scanf("%d %lld", &n, &K) != 2) return 0;
    vector<int> X(n), A(n);
    for (int i = 0; i < n; i++) { scanf("%d", &X[i]); X[i]--; }
    for (int i = 0; i < n; i++) scanf("%d", &A[i]);
    const int LOG = 61;
    vector<vector<int> > up(LOG, vector<int>(n));
    for (int i = 0; i < n; i++) up[0][i] = X[i];
    for (int b = 1; b < LOG; b++)
        for (int i = 0; i < n; i++) up[b][i] = up[b - 1][up[b - 1][i]];
    vector<int> cur(n);
    for (int i = 0; i < n; i++) cur[i] = i;
    for (int b = 0; b < LOG; b++) {
        if ((K >> b) & 1LL) {
            for (int i = 0; i < n; i++) cur[i] = up[b][cur[i]];
        }
    }
    for (int i = 0; i < n; i++) printf("%d%c", A[cur[i]], i + 1 == n ? '\n' : ' ');
    return 0;
}
