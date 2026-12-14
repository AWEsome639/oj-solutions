#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n;
map<ll, ll> diff;
ll global3 = 0;

ll bestVal = -1;
ll bestX = 0;

bool better(ll val, ll x) {
    if (val > bestVal) return true;
    if (val < bestVal) return false;
    ll ax = x < 0 ? -x : x, bm = bestX < 0 ? -bestX : bestX;
    if (ax != bm) return ax < bm;
    return x > bestX;
}

void consider(ll val, ll lo, ll hi) {
    ll rep;
    if (lo <= 0 && 0 <= hi) rep = 0;
    else if (hi < 0) rep = hi;
    else rep = lo;
    if (better(val, rep)) { bestVal = val; bestX = rep; }
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int t; scanf("%d", &t);
        if (t == 1) {
            ll L, R, w; scanf("%lld %lld %lld", &L, &R, &w);
            diff[L] ^= w;
            diff[R + 1] ^= w;
        } else if (t == 2) {
            ll A, w; scanf("%lld %lld", &A, &w);
            diff[A] ^= w;
            diff[A + 1] ^= w;
        } else {
            ll B, w; scanf("%lld %lld", &B, &w);
            global3 ^= w;
            diff[B] ^= w;
            diff[B + 1] ^= w;
        }
    }
    vector<ll> ks;
    for (auto &p : diff) ks.push_back(p.first);

    ll cur = global3;
    if (ks.empty()) {
        consider(cur, 0, 0);
    } else {
        // unbounded before first
        consider(cur, LLONG_MIN / 4, ks[0] - 1);
        for (int i = 0; i < (int)ks.size(); i++) {
            cur ^= diff[ks[i]];
            ll lo = ks[i];
            ll hi = (i + 1 < (int)ks.size()) ? ks[i + 1] - 1 : LLONG_MAX / 4;
            consider(cur, lo, hi);
        }
    }
    printf("%lld %lld\n", bestVal, bestX);
    return 0;
}
// Time: O(n log n), Memory: O(n)
