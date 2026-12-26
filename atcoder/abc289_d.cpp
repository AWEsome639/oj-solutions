#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    int M;
    cin >> M;
    vector<int> B(M);
    for (int i = 0; i < M; ++i) cin >> B[i];

    int X;
    cin >> X;

    // trap[i] is true if step i has a trap
    vector<bool> trap(X + 1, false);
    for (int i = 0; i < M; ++i) {
        if (B[i] <= X) trap[B[i]] = true;
    }

    // dp[i] is true if step i is reachable
    vector<bool> dp(X + 1, false);
    dp[0] = true;

    for (int i = 1; i <= X; ++i) {
        if (trap[i]) continue;
        for (int j = 0; j < N; ++j) {
            int prev = i - A[j];
            if (prev >= 0 && dp[prev]) {
                dp[i] = true;
                break;
            }
        }
    }

    cout << (dp[X] ? "Yes" : "No") << "\n";

    return 0;
}
