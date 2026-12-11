// boring pairs: parity of popcount(x xor y) equals the xor of both parities, answer = odd * even
#include <cstdio>
#include <map>
using namespace std;

typedef long long ll;

/* how many integers in [1,x] have an odd number of set bits */
static ll oddPop(ll x) {
    if (x <= 0) return 0;
    ll res = 0;
    int par = 0;
    for (int b = 32; b >= 0; --b) {
        if ((x >> b) & 1LL) {
            /* this bit 0, lower bits free */
            int need = 1 ^ par;              /* parity the free lower bits must contribute */
            if (b == 0) { if (need == 0) ++res; }
            else res += 1LL << (b - 1);
            par ^= 1;                        /* take this bit as 1 and continue */
        }
    }
    if (par) ++res;                          /* x itself */
    return res;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    map<ll, ll> seg;          /* left endpoint -> right endpoint; disjoint and non-adjacent */
    ll odd = 0, all = 0;
    for (int i = 0; i < n; ++i) {
        ll l, r;
        scanf("%lld %lld", &l, &r);
        ll nl = l, nr = r;
        map<ll, ll>::iterator it = seg.lower_bound(l);
        if (it != seg.begin()) {
            map<ll, ll>::iterator pv = it; --pv;
            if (pv->second + 1 >= l) it = pv;
        }
        while (it != seg.end() && it->first <= nr + 1) {
            if (it->first < nl) nl = it->first;
            if (it->second > nr) nr = it->second;
            odd -= oddPop(it->second) - oddPop(it->first - 1);
            all -= it->second - it->first + 1;
            seg.erase(it++);
        }
        odd += oddPop(nr) - oddPop(nl - 1);
        all += nr - nl + 1;
        seg[nl] = nr;
        printf("%lld\n", odd * (all - odd));
    }
    return 0;
}
