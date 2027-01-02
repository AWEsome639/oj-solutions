/* DCEPC301 - Foodie Golu
   From a remaining range Golu eats the stall at index m/2 or m/2+1
   (0-indexed inside the range), then keeps the left or the right part.
   The d-th meal is worth value * 2^d  (speed only kept mod 1e9+7).
*/
#include <cstdio>
#include <algorithm>
#include <unordered_map>
using namespace std;

static const long long MOD = 1000000007LL;
static const int MAXN = 3005;
static int val[MAXN];
static int n;
static long long pw[MAXN];

struct Key {
    int l, r, d;
    bool operator==(const Key &o) const { return l == o.l && r == o.r && d == o.d; }
};
struct KH {
    size_t operator()(const Key &k) const {
        unsigned long long h = (unsigned long long)k.l * 1000003ULL + (unsigned long long)k.r * 31ULL + (unsigned long long)k.d * 7919ULL;
        h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 33;
        return (size_t)h;
    }
};
static unordered_map<Key, long long, KH> memo;

static long long solve(int l, int r, int d) {
    if (l > r) return 0;
    Key k; k.l = l; k.r = r; k.d = d;
    unordered_map<Key, long long, KH>::iterator it = memo.find(k);
    if (it != memo.end()) return it->second;
    int m = r - l + 1;
    long long sp = (d < MAXN) ? pw[d] : pw[MAXN - 1];
    if (m == 2) {
        /* must eat one of the two and drop the other: the walk ends here */
        long long best2 = (long long)val[l] % MOD * sp % MOD;
        long long alt = (long long)val[r] % MOD * sp % MOD;
        if (alt > best2) best2 = alt;
        memo[k] = best2;
        return best2;
    }
    long long best = -1;
    int cand[2]; int cn = 0;
    if (m == 1) { cand[cn++] = 0; }
    else {
        cand[cn++] = m / 2;
        if (m / 2 + 1 < m) cand[cn++] = m / 2 + 1;
    }
    for (int x = 0; x < cn; x++) {
        int idx = l + cand[x];
        long long gain = (long long)val[idx] % MOD * sp % MOD;
        long long a = solve(l, idx - 1, d + 1);
        long long b = solve(idx + 1, r, d + 1);
        long long tot = (gain + max(a, b)) % MOD;
        if (tot > best) best = tot;
    }
    memo[k] = best;
    return best;
}

int main() {
    pw[0] = 1;
    for (int i = 1; i < MAXN; i++) pw[i] = pw[i - 1] * 2 % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%d", &n);
        for (int i = 0; i < n; i++) scanf("%d", &val[i]);
        memo.clear();
        if (n <= 0) { printf("0\n"); continue; }
        printf("%lld\n", solve(0, n - 1, 0));
    }
    return 0;
}
