#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;

static inline ll overlap(ll lo, ll hi, ll l, ll r) {
    if (lo < l) lo = l;
    if (hi > r) hi = r;
    return lo <= hi ? (hi - lo + 1) : 0;
}

static ll withLeading(ll l, ll r, int g) {
    if (l > r) return 0;
    ll res = 0, pw = 1;
    while (pw <= r) {
        res += overlap((ll)g * pw, (ll)(g + 1) * pw - 1, l, r);
        if (pw > r / 10) break;
        pw *= 10;
    }
    return res;
}

static ll divisorsUpTo(ll N, int g) {
    ll res = 0;
    for (ll l = 1; l <= N; ) {
        ll q = N / l;
        ll r = N / q;
        res += q * withLeading(l, r, g);
        l = r + 1;
    }
    return res;
}

int main() {
    ll l, r;
    if (scanf("%lld %lld", &l, &r) != 2) return 0;
    for (int g = 1; g <= 9; ++g)
        printf("%lld\n", divisorsUpTo(r, g) - divisorsUpTo(l - 1, g));
    return 0;
}
