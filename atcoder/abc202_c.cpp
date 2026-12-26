#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> A(N), B(N), C(N);

    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];
    for (int i = 0; i < N; ++i) cin >> C[i];

    // freqB maps value x to the number of times x appears as B_{C_j}
    vector<int> freqB(N + 1, 0);
    for (int j = 0; j < N; ++j) {
        int idx = C[j] - 1; // C_j is 1-based
        int val = B[idx];
        freqB[val]++;
    }

    // For each A_i, add freqB[A_i] to answer
    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        ans += freqB[A[i]];
    }

    cout << ans << '\n';
    return 0;
}
