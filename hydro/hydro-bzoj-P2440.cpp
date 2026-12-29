#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<ll> Ks(T);
    ll maxK = 0;
    for (int i = 0; i < T; i++) { cin >> Ks[i]; maxK = max(maxK, Ks[i]); }
    ll high = 2 * maxK + 20;
    int S = (int)sqrt((long double)high) + 5;
    vector<int> mu(S + 1, 0), primes;
    vector<bool> comp(S + 1, false);
    if (S >= 1) mu[1] = 1;
    for (int i = 2; i <= S; i++) {
        if (!comp[i]) { primes.push_back(i); mu[i] = -1; }
        for (int p : primes) {
            long long v = 1LL * i * p;
            if (v > S) break;
            comp[(int)v] = true;
            if (i % p == 0) { mu[(int)v] = 0; break; }
            mu[(int)v] = -mu[i];
        }
    }
    auto countSquarefree = [&](ll x) -> ll {
        ll res = 0;
        for (ll i = 1; i * i <= x; i++) {
            if (mu[(int)i] == 0) continue;
            res += (ll)mu[(int)i] * (x / (i * i));
        }
        return res;
    };
    for (ll k : Ks) {
        ll lo = 1, hi = 2 * k + 10;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            if (countSquarefree(mid) >= k) hi = mid;
            else lo = mid + 1;
        }
        cout << lo << "\n";
    }
    return 0;
}
