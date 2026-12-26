#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC292 C: count (A,B,C,D) positive with AB + CD = N.
// Let d[x] = number of ordered positive pairs (u,v) with u*v = x.
// Then answer = sum_{s=1}^{N-1} d[s] * d[N-s]. Compute d by a divisor sieve
// (for each u add 1 to all multiples of u), O(N log N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<ll> d(N + 1, 0);
    for (int u = 1; u <= N; ++u)
        for (int m = u; m <= N; m += u) ++d[m];
    ll ans = 0;
    for (int s = 1; s < N; ++s) ans += d[s] * d[N - s];
    cout << ans << '\n';
    return 0;
}
