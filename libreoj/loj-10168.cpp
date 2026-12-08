// ===========================================================================
//  LOJ #10168  "Hen 7 Bu Cheng Qi"  (hate 7, not wife) -- Yi Ben Tong 5.3 ex.3
//  Original: HDU 4507 (digit DP).
//
//  Task: a positive integer is "7-related" if ANY of:
//    (1) some decimal digit is 7;
//    (2) the digit sum is a multiple of 7;
//    (3) the integer itself is a multiple of 7.
//  For each query [L, R] print  ( sum of x*x over 1 <= x <= R, x not
//  7-related, x >= L )  modulo 1e9+7.   1 <= L <= R <= 1e18, T <= 50.
//  TL 1000 ms, ML 512 MiB, checker = lines (exact), no file IO.
//
//  ---------------------------------------------------------------------
//  ALGORITHM: digit DP over the decimal string of the bound, one pass
// ---------------------------------------------------------------------
//  Define S(N) = sum of x^2 mod M over 0 <= x <= N that are NOT 7-related.
//  Answer for a query = (S(R) - S(L-1)) mod M  (values x >= 1 are the only
//  ones that can survive, see below, so this is exactly the requested sum).
//
//  Scan the L digits of N from the most significant one.  A partial state
//  is (a, b): a = digit sum so far mod 7, b = value so far mod 7 (leading
//  zeros are ordinary digits 0, they change neither a nor b).  Each state
//  keeps three aggregates over ALL numbers sharing that prefix:
//      cnt = how many,  sum = sum of their values,  sq = sum of their squares
//  (all stored mod M).  Appending digit x maps value v -> 10v + x, hence
//      cnt' = cnt
//      sum' = 10*sum + x*cnt
//      sq'  = 100*sq + 20*x*sum + x^2*cnt
//  which is why two aggregates (not just cnt) are needed.
//
//  Validity is decided ONLY at the end: a number is 7-related iff
//  (a == 0) or (b == 0); digit 7 is never appended, so a guard on x
//  enforces rule (1).  Therefore no "started" flag is required: the L-digit
//  string with leading zeros is the unique representation of every
//  0 <= x <= N, and x = 0 is rejected by a == 0 (digit sum 0).
//
//  Two kinds of states are kept while scanning:
//    * loose[a][b]          -- prefix already strictly smaller than N's
//    * the single tight state -- prefix equal to N's prefix so far
//  Each step: from loose try x = 0..9 (skip 7); from tight try x < d[i]
//  (skip 7) and x == d[i] to stay tight (if d[i] == 7 the tight path dies).
//
//  Complexity: O(T * L * 49 * 10) with L <= 19  ->  ~5*10^5 operations,
//  O(49) memory.  No division, no inverse: M is prime but never inverted.
// ===========================================================================
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const ll MOD = 1000000007LL;

struct Agg {
    ll cnt;   // how many numbers, mod MOD
    ll sum;   // sum of the values, mod MOD
    ll sq;    // sum of the squares of the values, mod MOD
};

// acc += one item (single value v): used when the tight prefix branches.
static inline void addOne(Agg &acc, ll v) {
    v %= MOD;
    acc.cnt = (acc.cnt + 1) % MOD;
    acc.sum = (acc.sum + v) % MOD;
    acc.sq  = (acc.sq  + v * v % MOD) % MOD;
}

// acc += whole group g (all aggregates are additive).
static inline void addGroup(Agg &acc, const Agg &g) {
    acc.cnt = (acc.cnt + g.cnt) % MOD;
    acc.sum = (acc.sum + g.sum) % MOD;
    acc.sq  = (acc.sq  + g.sq ) % MOD;
}

// Append digit x to every number of group g:  v -> 10v + x.
static inline Agg pushDigit(const Agg &g, int x) {
    Agg r;
    r.cnt = g.cnt % MOD;
    r.sum = (g.sum * 10 % MOD + (ll)x % MOD * r.cnt % MOD) % MOD;
    r.sq  = (g.sq * 100 % MOD
             + (ll)(20 * x) % MOD * g.sum % MOD
             + (ll)x * x % MOD * r.cnt % MOD) % MOD;
    return r;
}

// S(N) = sum of x^2 (mod MOD) over 0 <= x <= N that are not 7-related.
// Requires N >= 0.
static ll calc(ll N) {
    if (N < 0) return 0;                 // x < 0 is impossible for L >= 1
    int d[20];
    int len = 0;
    {
        ll t = N;
        if (t == 0) {
            d[len++] = 0;
        } else {
            while (t > 0) {
                d[len++] = (int)(t % 10);
                t /= 10;
            }
        }
    }
    reverse(d, d + len);

    static Agg loose[7][7];
    static Agg nloose[7][7];
    static bool used[7][7];
    static bool nused[7][7];
    memset(used, 0, sizeof(used));
    memset(loose, 0, sizeof(loose));

    // tight prefix state (prefix == N's prefix so far)
    ll ta = 0;          // digit sum of the tight prefix, mod 7
    ll tv = 0;          // value of the tight prefix, mod 7
    ll tval = 0;        // value of the tight prefix, mod MOD
    bool tightAlive = true;

    for (int i = 0; i < len; i++) {
        memset(nused, 0, sizeof(nused));
        memset(nloose, 0, sizeof(nloose));

        // ---- branches of the tight prefix: x < d[i] become loose ----------
        if (tightAlive) {
            for (int x = 0; x < d[i]; x++) {
                if (x == 7) continue;              // rule (1)
                int na = (int)((ta + x) % 7);
                int nb = (int)((tv * 10 + x) % 7);
                ll nv = (tval * 10 + x) % MOD;
                if (!nused[na][nb]) {
                    nused[na][nb] = true;
                    nloose[na][nb].cnt = 0;
                    nloose[na][nb].sum = 0;
                    nloose[na][nb].sq  = 0;
                }
                addOne(nloose[na][nb], nv);
            }
            // ---- the tight prefix itself continues with x == d[i] ---------
            if (d[i] == 7) {
                tightAlive = false;                // rule (1) kills this path
            } else {
                ta = (ta + d[i]) % 7;
                tv = (tv * 10 + d[i]) % 7;
                tval = (tval * 10 + d[i]) % MOD;
            }
        }

        // ---- loose prefixes: every digit 0..9 except 7 --------------------
        for (int a = 0; a < 7; a++) {
            for (int b = 0; b < 7; b++) {
                if (!used[a][b]) continue;
                const Agg &g = loose[a][b];
                for (int x = 0; x <= 9; x++) {
                    if (x == 7) continue;
                    int na = (a + x) % 7;
                    int nb = (b * 10 + x) % 7;
                    if (!nused[na][nb]) {
                        nused[na][nb] = true;
                        nloose[na][nb].cnt = 0;
                        nloose[na][nb].sum = 0;
                        nloose[na][nb].sq  = 0;
                    }
                    addGroup(nloose[na][nb], pushDigit(g, x));
                }
            }
        }

        memcpy(used, nused, sizeof(used));
        memcpy(loose, nloose, sizeof(loose));
    }

    ll ans = 0;
    for (int a = 1; a < 7; a++) {              // rule (2): digit sum % 7 == 0 is bad
        for (int b = 1; b < 7; b++) {          // rule (3): value % 7 == 0 is bad
            if (used[a][b]) ans = (ans + loose[a][b].sq) % MOD;
        }
    }
    if (tightAlive && ta % 7 != 0 && tv % 7 != 0) {
        ans = (ans + tval * tval % MOD) % MOD;
    }
    return ans;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll L, R;
        scanf("%lld %lld", &L, &R);
        ll hi = calc(R);
        ll lo = calc(L - 1);
        ll res = (hi - lo) % MOD;
        if (res < 0) res += MOD;
        printf("%lld\n", res);
    }
    return 0;
}
