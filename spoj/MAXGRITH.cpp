#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;

// Fast input
void fast_io() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

int main() {
    fast_io();
    int T;
    cin >> T;
    while (T--) {
        long long N;
        cin >> N;
        // Compute floor((N+1)/3)
        long long ans = (2 * (N + 1) / 3) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
