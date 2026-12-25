#include <bits/stdc++.h>
// Strictly increasing sequences of length N from 1..M
// No boost, no GCC builtins, C++14

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> seq(N);
    // Initialize first combination: 1,2,...,N
    for (int i = 0; i < N; ++i) seq[i] = i + 1;
    while (true) {
        // Output current sequence
        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << seq[i];
        }
        cout << '\n';
        // Generate next combination
        int idx = N - 1;
        while (idx >= 0 && seq[idx] == M - N + idx + 1) --idx;
        if (idx < 0) break;
        ++seq[idx];
        for (int j = idx + 1; j < N; ++j) {
            seq[j] = seq[j - 1] + 1;
        }
    }
    return 0;
}
