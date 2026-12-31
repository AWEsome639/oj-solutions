#include <bits/stdc++.h>
using namespace std;
// AGC024 C - Sequence Growing Easy
// Operation: choose i (1<=i<=N-1), set X_{i+1} = X_i + 1. Start from all zeros.
// Feasible iff A_1 = 0 and A_i <= A_{i-1} + 1 for every i >= 2.
// Cost: each step either continues a run (A_i = A_{i-1}+1, cost 1) or starts a
// fresh value at this position (cost A_i), because it must be built from a
// zero-valued position at or before i.
int main() {
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    if (A[0] != 0) { printf("-1\n"); return 0; }
    long long ans = 0;
    for (int i = 1; i < N; i++) {
        if (A[i] > A[i - 1] + 1) { printf("-1\n"); return 0; }
        if (A[i] == A[i - 1] + 1) ans += 1;
        else ans += A[i];
    }
    printf("%lld\n", ans);
    return 0;
}
