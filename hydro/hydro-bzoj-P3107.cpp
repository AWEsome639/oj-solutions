// bzoj-P3107 [CQOI2013] binary a+b
// Statement (translated): given a,b,c, pad each to L bits (L = max bit length),
// then arbitrarily permute the bits of each of a,b,c to get a',b',c' with
// a'+b'=c'.  Minimize c'.  If impossible print -1.
//
// Let pa,pb,pc be popcounts of a,b,c and L their common padded length.
// Bit i of the sum is (x_i + y_i + carry_i) mod 2, with carry_{i+1} =
// floor((x_i+y_i+carry_i)/2), where x,y are the chosen bits of a',b'.
// DP over bits from LSB to MSB: f(i, ra, rb, rc, carry) = minimum value of the
// number formed by bits i..L-1, given that ra/rb/rc one-bits of a/b/c are still
// unused and the carry entering bit i is `carry`.  Only valid end state is all
// counters zero and carry zero at i = L (so the sum must fit in L bits).
//
// Complexity: O(L * pa * pb * pc * 2 * 4), L <= 31, well within 400 ms.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll INF = (ll)1 << 62;

// bit length with bitlen(0) = 1 (the statement strips leading zeros, so 0 is "0")
static int bitlen(ll x) {
    int l = 0;
    do { ++l; x >>= 1; } while (x > 0);
    return l;
}

int main() {
    ll a, b, c;
    if (scanf("%lld %lld %lld", &a, &b, &c) != 3) return 0;

    int pa = __builtin_popcountll((unsigned long long)a);
    int pb = __builtin_popcountll((unsigned long long)b);
    int pc = __builtin_popcountll((unsigned long long)c);
    int L = bitlen(a);
    if (bitlen(b) > L) L = bitlen(b);
    if (bitlen(c) > L) L = bitlen(c);

    const int R = 33;                       // counters 0..32
    const size_t SZ = (size_t)R * R * R * 2;
    vector<ll> nxt(SZ, INF), cur(SZ, INF);

    // state index
#define IDX(ra, rb, rc, cr) (size_t)(((((size_t)(ra) * R) + (rb)) * R + (rc)) * 2 + (cr))
    nxt[IDX(0, 0, 0, 0)] = 0;               // i == L: nothing left

    for (int i = L - 1; i >= 0; --i) {
        fill(cur.begin(), cur.end(), INF);
        const ll w = (ll)1 << i;
        for (int ra = 0; ra <= pa; ++ra) {
            for (int rb = 0; rb <= pb; ++rb) {
                for (int rc = 0; rc <= pc; ++rc) {
                    for (int cr = 0; cr < 2; ++cr) {
                        ll best = INF;
                        for (int x = 0; x < 2; ++x) {
                            if (x > ra) continue;
                            for (int y = 0; y < 2; ++y) {
                                if (y > rb) continue;
                                int s = x + y + cr;
                                int bit = s & 1;
                                int nc = s >> 1;
                                if (bit > rc) continue;
                                ll v = nxt[IDX(ra - x, rb - y, rc - bit, nc)];
                                if (v >= INF) continue;
                                ll cand = v + (bit ? w : 0);
                                if (cand < best) best = cand;
                            }
                        }
                        cur[IDX(ra, rb, rc, cr)] = best;
                    }
                }
            }
        }
        nxt.swap(cur);
    }
#undef IDX

    ll ans = nxt[(size_t)((((size_t)pa * R + pb) * R + pc) * 2 + 0)];
    if (ans >= INF) puts("-1");
    else printf("%lld\n", ans);
    return 0;
}
