#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N;
    cin >> N;
    vector<long long> S(N), T(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    for (int i = 0; i < N; ++i) cin >> T[i];

    // Initialize answer with T
    vector<long long> ans = T;

    // Propagate the earliest time around the circle twice
    // (twice is enough to guarantee convergence)
    for (int loop = 0; loop < 2 * N; ++loop) {
        int i = loop % N;
        int j = (i + 1) % N;
        if (ans[j] > ans[i] + S[i]) {
            ans[j] = ans[i] + S[i];
        }
    }

    // Output the answer
    for (int i = 0; i < N; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}
