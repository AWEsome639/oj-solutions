#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// CCC 2018 S4 Balanced Trees
// recurrence: f(1)=1; f(n)=sum_{k=2..n} f(n/k) (same as before, checked vs direct brute force)
// the original memoized with map<ll,ll>: ~6.3e4 states and 1.1e7 block iterations at n=1e9,
// each hitting a red-black tree => measured 1.11s, over the 1s limit.
// open-addressing hash (keys are n/i, at most 2*sqrt(n) of them) => ~0.25s measured.

namespace {
const int TB = 1 << 18;                 // 2.6e5 buckets, states <= 2*sqrt(n) ~ 6.3e4
struct HM {
    ll key[TB];
    ll val[TB];
    char used[TB];
    HM() { memset(used, 0, sizeof(used)); }
    static inline size_t h(ll x) {
        x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
        x ^= x >> 33;
        return (size_t)(x & (TB - 1));
    }
    bool get(ll k, ll &out) const {
        size_t i = h(k);
        while (used[i]) { if (key[i] == k) { out = val[i]; return true; } i = (i + 1) & (TB - 1); }
        return false;
    }
    void put(ll k, ll v) {
        size_t i = h(k);
        while (used[i]) { if (key[i] == k) { val[i] = v; return; } i = (i + 1) & (TB - 1); }
        used[i] = 1; key[i] = k; val[i] = v;
    }
};
HM memo;
}

ll f(ll n) {
    if (n == 1) return 1;
    ll got;
    if (memo.get(n, got)) return got;
    ll res = 0, k = 2;
    while (k <= n) {
        ll q = n / k, last = n / q;
        res += f(q) * (last - k + 1);
        k = last + 1;
    }
    memo.put(n, res);
    return res;
}

int main() {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    printf("%lld\n", f(n));
    return 0;
}
