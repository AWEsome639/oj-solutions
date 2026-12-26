#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    // dp0: max total when the number of defeated monsters so far is even
    // dp1: max total when the number of defeated monsters so far is odd
    // Initialize with -1 meaning unreachable state
    long long dp0 = 0;   // 0 defeated -> even -> total 0
    long long dp1 = LLONG_MIN / 4; // unreachable

    for (int i = 0; i < N; i++) {
        long long x = A[i];
        long long ndp0 = dp0, ndp1 = dp1;

        // Option: let the monster go (no change in parity)
        // already covered by initializing ndp with dp

        // Option: defeat the monster
        // If currently even count (dp0), this defeat is odd-numbered -> gain x
        if (dp0 > LLONG_MIN / 8) {
            ndp1 = max(ndp1, dp0 + x);
        }
        // If currently odd count (dp1), this defeat is even-numbered -> gain 2x
        if (dp1 > LLONG_MIN / 8) {
            ndp0 = max(ndp0, dp1 + 2 * x);
        }

        dp0 = ndp0;
        dp1 = ndp1;
    }

    cout << max(dp0, dp1) << "\n";
    return 0;
}
