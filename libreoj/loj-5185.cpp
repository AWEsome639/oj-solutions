#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

template <typename F>
static void gen(const vector<int> &primes, ll limit, F &f, ll x, int i) {
    if (!f(x)) return;
    int k = (int)primes.size();
    while (i < k) {
        int p = primes[i];
        if (x > limit / p) break;
        gen(primes, limit, f, x * p, i);
        ++i;
    }
}

int main() {
    int k;
    ll N;
    if (!(cin >> k >> N)) return 0;
    vector<int> primes(k);
    for (int i = 0; i < k; ++i) cin >> primes[i];
    sort(primes.begin(), primes.end());

    vector<int> p1, p2;
    for (int i = 0; i < k; ++i) {
        if (i < 4) p1.push_back(primes[i]);
        else p2.push_back(primes[i]);
    }

    vector<ll> small;
    small.reserve(70000);
    {
        auto f = [&](ll x) -> bool { small.push_back(x); return true; };
        gen(p1, N, f, 1, 0);
    }
    sort(small.begin(), small.end());

    ll res = 0;
    auto f2 = [&](ll x) -> bool {
        ll y = N / x;
        if (x * y <= res) return false;
        vector<ll>::iterator it = lower_bound(small.begin(), small.end(), y + 1);
        if (it != small.begin()) {
            --it;
            ll cand = x * (*it);
            if (cand > res) res = cand;
        }
        return true;
    };
    gen(p2, N, f2, 1, 0);

    cout << res << '\n';
    return 0;
}
