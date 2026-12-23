#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int LIM = 31623;
    vector<bool> comp(LIM + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIM)
                for (long long j = 1LL * i * i; j <= LIM; j += i) comp[(int)j] = true;
        }
    }
    auto factorize = [&](ll x, map<ll, int> &mp) {
        for (int p : primes) {
            if (1LL * p * p > x) break;
            while (x % p == 0) { mp[p]++; x /= p; }
        }
        if (x > 1) mp[x]++;
    };
    int N, M;
    if (!(cin >> N)) return 0;
    map<ll, int> fa, fb;
    for (int i = 0; i < N; ++i) { ll x; cin >> x; factorize(x, fa); }
    cin >> M;
    for (int i = 0; i < M; ++i) { ll x; cin >> x; factorize(x, fb); }
    const ll MOD = 1000000000LL;
    ll res = 1;
    bool big = false;
    for (auto &kv : fa) {
        ll p = kv.first;
        int e = min(kv.second, fb[p]);
        for (int i = 0; i < e; ++i) {
            __int128 tmp = (__int128)res * p;
            if (tmp >= MOD) big = true;
            res = (ll)(tmp % MOD);
        }
    }
    if (big) cout << setw(9) << setfill('0') << res << '\n';
    else cout << res << '\n';
    return 0;
}
