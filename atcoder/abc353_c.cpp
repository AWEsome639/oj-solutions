#include <bits/stdc++.h>
// Problem: Sum of f(A_i, A_j) for all 1 <= i < j <= N, where f(x, y) = (x + y) % 1e8

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MOD = 100000000;
    int N;
    cin >> N;
    vector<int> A(N);
    ll total_sum = 0;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        total_sum += A[i];
    }

    // Sort A for binary search
    sort(A.begin(), A.end());

    // Precompute prefix sums
    vector<ll> prefix(N + 1, 0); // prefix[i]: sum of A[0]..A[i-1]
    for (int i = 0; i < N; ++i) {
        prefix[i + 1] = prefix[i] + A[i];
    }

    ll ans = 0;
    for (int i = 0; i < N - 1; ++i) {
        // For each i, count pairs (i, j) with j > i
        // For A[i], find first j > i such that A[i] + A[j] >= MOD
        int l = i + 1, r = N;
        int pos = N;
        while (l < r) {
            int m = (l + r) / 2;
            if (A[i] + A[m] >= MOD) {
                r = m;
                pos = m;
            } else {
                l = m + 1;
            }
        }
        // For j in [i+1, pos-1]: A[i] + A[j] < MOD
        // For j in [pos, N-1]:  A[i] + A[j] >= MOD

        // First group: (A[i] + A[j])
        ll cnt1 = pos - (i + 1);
        if (cnt1 > 0) {
            ll sum1 = prefix[pos] - prefix[i + 1];
            ans += cnt1 * A[i] + sum1;
        }
        // Second group: (A[i] + A[j]) - MOD
        ll cnt2 = N - pos;
        if (cnt2 > 0) {
            ll sum2 = prefix[N] - prefix[pos];
            ans += cnt2 * A[i] + sum2 - cnt2 * MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
