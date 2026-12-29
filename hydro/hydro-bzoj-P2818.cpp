#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int8_t> mu(N + 1, 0);
    vector<bool> comp(N + 1, false);
    vector<int> primes;
    if (N >= 1) mu[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (!comp[i]) { primes.push_back(i); mu[i] = -1; }
        for (int p : primes) {
            ll v = 1LL * i * p;
            if (v > N) break;
            comp[(int)v] = true;
            if (i % p == 0) { mu[(int)v] = 0; break; }
            mu[(int)v] = (int8_t)(-mu[i]);
        }
    }
    ll ans = 0;
    for (int p : primes) {
        for (int d = 1; 1LL * d * p <= N; d++) {
            if (mu[d] == 0) continue;
            ll q = N / (1LL * p * d);
            ans += (ll)mu[d] * q * q;
        }
    }
    cout << ans << "\n";
    return 0;
}
