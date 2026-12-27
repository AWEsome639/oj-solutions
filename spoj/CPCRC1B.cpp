#include <bits/stdc++.h>
using namespace std;

// Count squares in N x N grid: sum_{k=1}^N k^2 = N(N+1)(2N+1)/6

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;
        // Use long long to avoid overflow
        long long n = N;
        long long ans = n * (n + 1) * (2 * n + 1) / 6;
        cout << ans << '\n';
    }
    return 0;
}
