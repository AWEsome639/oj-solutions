#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

struct PairHash {
    size_t operator()(const pair<ll, ll>& p) const {
        ull h = (ull)p.first;
        h ^= (ull)p.second + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        return (size_t)h;
    }
};

int N, Q;
// outer: (a, x-a) -> inner: (b, y-b) -> sum v
unordered_map<pair<ll, ll>, unordered_map<pair<ll, ll>, ll, PairHash>, PairHash> mp;

static ll highbit(ll x) {
    ll a = 1;
    while (a * 2 <= x) a *= 2;
    return a;
}

int main() {
    scanf("%d %d", &N, &Q);
    for (int i = 0; i < N; i++) {
        ll x, y, v;
        scanf("%lld %lld %lld", &x, &y, &v);
        ll a = highbit(x), b = highbit(y);
        mp[{a, x - a}][{b, y - b}] += v;
    }

    while (Q--) {
        ll r, c;
        scanf("%lld %lld", &r, &c);
        ll ans = 0;
        for (ll a = 1; a <= r; a *= 2) {
            auto it = mp.find({a, r % a});
            if (it == mp.end()) continue;
            const auto& inner = it->second;
            for (ll b = 1; b <= c; b *= 2) {
                auto jt = inner.find({b, c % b});
                if (jt != inner.end()) ans += jt->second;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O((N+Q) log^2 V), Memory: O(N)
