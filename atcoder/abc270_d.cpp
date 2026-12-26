#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> A(K);
    for (int i = 0; i < K; i++) cin >> A[i];

    // dp[i] = maximum stones Takahashi can remove from a pile of i stones
    // when it is his turn, assuming both play optimally to maximize their own total.
    // We use the standard "difference" trick: let f[i] = (Takahashi's stones) - (Aoki's stones)
    // when starting from i stones on the current player's turn. Then the current player
    // maximizes f[i] = max over moves a of (a - f[i-a]).
    // At the end, Takahashi's stones = (N + f[N]) / 2.
    vector<int> f(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        int best = INT_MIN;
        for (int j = 0; j < K; j++) {
            if (A[j] > i) break;
            int val = A[j] - f[i - A[j]];
            if (val > best) best = val;
        }
        f[i] = best;
    }
    cout << (N + f[N]) / 2 << endl;
    return 0;
}
