#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<int> primes;
void sieve(int lim) {
    vector<bool> comp(lim + 1, false);
    for (int i = 2; i <= lim; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((ll)i * i <= lim)
                for (ll j = (ll)i * i; j <= lim; j += i) comp[(int)j] = true;
        }
    }
}
ll countDiv(ll x) {
    if (x <= 1) return x;
    ll res = 1;
    for (int p : primes) {
        if ((ll)p * p > x) break;
        if (x % p == 0) {
            int e = 0;
            do { x /= p; e++; } while (x % p == 0);
            res *= (e + 1);
        }
    }
    if (x > 1) res *= 2;
    return res;
}
int main() {
    ll N;
    if (scanf("%lld", &N) != 1) return 0;
    sieve(1000000);
    ll x = N;
    vector<pair<ll,int>> fac;
    for (int p : primes) {
        if ((ll)p * p > x) break;
        if (x % p == 0) {
            int e = 0;
            do { x /= p; e++; } while (x % p == 0);
            fac.push_back({p, e});
        }
    }
    if (x > 1) fac.push_back({x, 1});
    vector<ll> divs;
    divs.push_back(1);
    for (auto &pe : fac) {
        int sz = (int)divs.size();
        ll pw = 1;
        for (int e = 1; e <= pe.second; e++) {
            pw *= pe.first;
            for (int i = 0; i < sz; i++) divs.push_back(divs[i] * pw);
        }
    }
    ll ans = (ll)divs.size();
    for (ll d : divs) {
        if (d >= 2) ans += countDiv(d - 1) - 1;
    }
    printf("%lld\n", ans);
    return 0;
}
