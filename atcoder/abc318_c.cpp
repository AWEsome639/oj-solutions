#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N, D;
    long long P;
    cin >> N >> D >> P;
    vector<long long> F(N);
    for (int i = 0; i < N; ++i) {
        cin >> F[i];
    }

    // Sort fares in descending order
    sort(F.rbegin(), F.rend());

    // Prefix sum for fares
    vector<long long> prefix(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        prefix[i + 1] = prefix[i] + F[i];
    }

    // Try buying k batches of passes (k from 0 to (N+D-1)/D)
    long long ans = prefix[N];
    for (int k = 1; k <= (N + D - 1) / D; ++k) {
        int covered = min(N, k * D);
        long long cost = k * P + prefix[N] - prefix[covered];
        ans = min(ans, cost);
    }

    cout << ans << '\n';
    return 0;
}
