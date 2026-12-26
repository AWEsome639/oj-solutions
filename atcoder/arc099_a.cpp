#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, K;
    if (!(cin >> N >> K)) return 0;
    for (long long i = 0, x; i < N; ++i) cin >> x;
    // Every operation containing a 1 can turn at most K-1 new positions into 1.
    long long ans = (N + K - 3) / (K - 1);
    cout << ans << '\n';
    return 0;
}
