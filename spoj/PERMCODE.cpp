#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x;
    while (cin >> x) {
        if (x == 0) break;
        string S, P, C;
        cin >> S >> P >> C;

        int n = (int)C.size();
        int nS = (int)S.size();

        // compute d = floor(sqrt(n^3)) + x mod n
        // n <= 60, n^3 <= 216000, sqrt fits in int
        long long n3 = 1LL * n * n * n;
        long long sq = (long long)sqrt((double)n3);
        // adjust for possible rounding errors
        while ((sq + 1) * (sq + 1) <= n3) ++sq;
        while (sq * sq > n3) --sq;
        int d = (int)((sq + x) % n);

        // posS: char -> index in S
        vector<int> posS(256, -1);
        for (int i = 0; i < nS; ++i) posS[(unsigned char)S[i]] = i;

        // sigma[p] = posS[P[p]]
        vector<int> sigma(nS);
        for (int p = 0; p < nS; ++p) sigma[p] = posS[(unsigned char)P[p]];

        // A[j] = posS[C[j]]
        vector<int> A(n);
        for (int j = 0; j < n; ++j) A[j] = posS[(unsigned char)C[j]];

        // B array
        vector<int> B(n, -1);
        B[d] = A[d];

        // walk backwards
        int cur = B[d];
        for (int step = 1; step < n; ++step) {
            int j = (d - step + n) % n;
            cur = A[j] ^ sigma[cur];
            B[j] = cur;
        }

        // reconstruct M
        string M(n, '?');
        for (int j = 0; j < n; ++j) {
            M[j] = P[B[j]];
        }

        cout << M << "\n";
    }

    return 0;
}
