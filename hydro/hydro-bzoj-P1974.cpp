#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

/* bzoj P1974 [SDOI2010] Auction (code auction)
 * Count n-digit integers whose digits are all in 1..9 and non-decreasing
 * from left to right, that are divisible by p; print the count mod 999911659.
 *
 * Let d_i be digit i (1 <= d_1 <= ... <= d_n <= 9) and e_i = d_i - 1 in [0,8]
 * (e is still non-decreasing).  For j = 1..8 the set { i : e_i >= j } is a
 * suffix [t_j, n] (t_j = 0 means empty, in nested order t_1 <= ... <= t_8), so
 *     number = R_n + sum_{j=1..8} R_{n-t_j+1},
 * where R_m is the m-digit repunit and R_0 = 0.  The t's correspond one-to-one
 * with a multiset {s_1,...,s_8} of size 8 drawn from {0,1,...,n}
 * (s_j = n - t_j + 1, s = 0 for the empty set), and the multiset determines the
 * digit sequence back, so the map is a bijection.
 * Hence we only need to count multisets of size 8 with
 *     sum R_{s_j} = -R_n (mod p).
 * R_{s+1} = (10*R_s + 1) mod p has a cycle of length <= p, so after finding the
 * cycle we get cnt[v] = #{ s in [0,n] : R_s mod p = v } in O(p) (no dependence
 * on n).  Then group by residue: picking k items out of the cnt[v] available
 * items of class v (repetition allowed, unordered) has C(cnt[v]+k-1, k) ways,
 * and a knapsack over classes with total size exactly 8 finishes the job.
 *
 * Complexity: O(p^2 * 8 * 8) time, O(p) memory.
 */

static const ll MOD = 999911659LL;

static ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll g = extgcd(b, a % b, x, y);
    ll t = x - (a / b) * y;
    x = y; y = t;
    return g;
}
static ll inv_mod(ll a, ll m) {
    ll x, y;
    extgcd(a, m, x, y);
    x %= m;
    if (x < 0) x += m;
    return x;
}

int main() {
    ull n;
    int p;
    if (scanf("%llu %d", &n, &p) != 2) return 0;
    if (p <= 0) return 0;

    /* 1) cycle of R_s mod p */
    vector<int> seq;
    vector<int> first(p, -1);
    seq.push_back(0 % p);
    first[seq[0]] = 0;
    int cur = seq[0];
    int cycleStart = -1, cycleLen = -1;
    for (int i = 1; i <= p + 2; i++) {
        cur = (int)((10LL * cur + 1) % p);
        if (first[cur] != -1) { cycleStart = first[cur]; cycleLen = i - cycleStart; break; }
        first[cur] = i;
        seq.push_back(cur);
    }
    if (cycleLen <= 0) { cycleStart = 0; cycleLen = (int)seq.size(); }

    /* 2) cnt[v] = how many s in [0..n] give R_s mod p = v */
    vector<ull> cnt(p, 0ULL);
    if (n < (ull)cycleStart) {
        for (ull s = 0; s <= n; s++) cnt[seq[(size_t)s]]++;
    } else {
        for (int s = 0; s < cycleStart; s++) cnt[seq[s]]++;
        ull m = n - (ull)cycleStart + 1ULL;
        ull full = m / (ull)cycleLen;
        ull rem = m % (ull)cycleLen;
        for (int t = 0; t < cycleLen; t++) {
            ull c = full + ((t < (int)rem) ? 1ULL : 0ULL);
            cnt[seq[cycleStart + t]] += c;
        }
    }
    /* R_n mod p */
    int rn;
    if (n < (ull)seq.size()) rn = seq[(size_t)n];
    else rn = seq[cycleStart + (int)((n - (ull)cycleStart) % (ull)cycleLen)];

    /* 3) inverse factorials of 1..8 */
    ll inv_fact[9];
    {
        ll fact = 1;
        for (int k = 1; k <= 8; k++) {
            fact = fact * (ll)k % MOD;
            inv_fact[k] = inv_mod(fact, MOD);
        }
    }

    /* 4) knapsack over residue classes, dp[count][residue sum mod p] */
    vector<vector<ll> > dp(9, vector<ll>(p, 0)), ndp(9, vector<ll>(p, 0));
    dp[0][0] = 1;
    for (int v = 0; v < p; v++) {
        if (cnt[v] == 0) continue;
        ll ways[9];
        ways[0] = 1;
        ll numer = 1;
        for (int k = 1; k <= 8; k++) {
            numer = numer * ((ll)((cnt[v] + (ull)(k - 1)) % (ull)MOD)) % MOD;
            ways[k] = numer * inv_fact[k] % MOD;
        }
        for (int c = 0; c <= 8; c++) for (int r = 0; r < p; r++) ndp[c][r] = dp[c][r];
        for (int c = 0; c <= 8; c++) {
            for (int r = 0; r < p; r++) {
                ll base = dp[c][r];
                if (base == 0) continue;
                for (int k = 1; c + k <= 8; k++) {
                    int nr = (int)((r + (long long)k * v) % p);
                    ll add = base * ways[k] % MOD;
                    ndp[c + k][nr] = (ndp[c + k][nr] + add) % MOD;
                }
            }
        }
        dp.swap(ndp);
    }
    int target = (int)(((-rn) % p + p) % p);
    printf("%lld\n", dp[8][target] % MOD);
    return 0;
}
