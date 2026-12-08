// LOJ 2063 「HAOI2016」字符合并
// Interval DP. Final result is a forest of full k-ary trees over consecutive
// blocks. Since every w>0, an optimal solution merges whenever >=k chars remain,
// so the final number of blocks is fixed: B = ((n-1) mod (k-1)) + 1.
//
// For an interval of length L:
//   t = ((L-1) mod (k-1)) + 1   (number of chars it can be reduced to, < k)
//   if (L-1) mod (k-1) == 0 it can also be reduced to 1 char, computed by
//   reducing to exactly k chars (mask) then applying the rule.
//
// h_t[l][r][mask]: max score reducing [l,r] to t chars whose bits = mask
//                  (bit for first char is the highest bit).
// g[l][r][bit]  : max score reducing [l,r] to a single char with that bit.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll NEG = -(ll)1e18;

static char obuf[1 << 22];
static int opos = 0;
static inline void flush() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void pushc(char c) { if (opos >= (1 << 22) - 2) flush(); obuf[opos++] = c; }
static inline void pushll(ll x) {
    if (x == 0) { pushc('0'); return; }
    char tmp[24]; int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) pushc(tmp[--t]);
}

int n, K, K1;
int s[305];
int cc[256];
ll ww[256];
// flat storage
ll *buf = NULL;
int *off = NULL;

static inline int OFF(int l, int r) { return off[l * n + r]; }

int main() {
    if (scanf("%d %d", &n, &K) != 2) return 0;
    {
        char str[512];
        if (scanf("%s", str) != 1) return 0;
        for (int i = 0; i < n; i++) s[i] = str[i] - '0';
    }
    // read 2^K rules
    for (int i = 0; i < (1 << K); i++) {
        int c; ll w;
        if (scanf("%d %lld", &c, &w) != 2) return 0;
        cc[i] = c; ww[i] = w;
    }
    if (K == 1) {
        // k=1: merging one char into one char repeatedly; but constraint k>=2.
        // Defensive: merging a single char is degenerate; answer 0.
        pushll(0); pushc('\n'); flush(); return 0;
    }
    K1 = K - 1;
    // compute sizes/offsets
    long long total = 0;
    off = (int *)malloc(sizeof(int) * (size_t)n * n);
    for (int len = 1; len <= n; len++) {
        int t = ((len - 1) % K1) + 1;
        int sz = ((len - 1) % K1 == 0) ? (2 + (1 << K)) : (1 << t);
        for (int l = 0; l + len - 1 < n; l++) {
            off[l * n + (l + len - 1)] = (int)total;
            total += sz;
        }
    }
    buf = (ll *)malloc(sizeof(ll) * (size_t)total);
    // g is stored in buf[off..off+1] when (len-1)%K1==0 ; kstate at off+2
    // For intervals with (len-1)%K1!=0, states are h_t at off.
    for (int len = 1; len <= n; len++) {
        int t = ((len - 1) % K1) + 1;
        bool hasG = ((len - 1) % K1 == 0);
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            ll *base = buf + OFF(l, r);
            if (len == 1) {
                base[0] = base[1] = NEG;
                base[s[l]] = 0;
                continue;
            }
            if (hasG) {
                ll *g = base;
                ll *ks = base + 2;
                int Kmask = 1 << K;
                for (int mask = 0; mask < Kmask; mask++) ks[mask] = NEG;
                // h_{K-1}[l][m] + g[m+1][r][bit]
                // length of [l,m] must be 0 mod K1 (i.e. (len1-1)%K1 == K1-1 = K-2)
                for (int m = l; m < r; m++) {
                    int len1 = m - l + 1;
                    if ((len1 - 1) % K1 != K1 - 1) continue;
                    int len2 = r - m;
                    if ((len2 - 1) % K1 != 0) continue;
                    const ll *left = buf + OFF(l, m); // h_{K-1}
                    const ll *right = buf + OFF(m + 1, r); // g
                    for (int mask = 0; mask < Kmask; mask++) {
                        ll L2 = left[mask >> 1];
                        if (L2 <= NEG / 2) continue;
                        ll R2 = right[mask & 1];
                        if (R2 <= NEG / 2) continue;
                        ll val = L2 + R2;
                        if (val > ks[mask]) ks[mask] = val;
                    }
                }
                g[0] = g[1] = NEG;
                for (int mask = 0; mask < Kmask; mask++) {
                    if (ks[mask] <= NEG / 2) continue;
                    int nb = cc[mask];
                    ll val = ks[mask] + ww[mask];
                    if (val > g[nb]) g[nb] = val;
                }
            } else {
                // t >= 2: split into (t-1) chars + 1 char
                int sz = 1 << t;
                for (int i = 0; i < sz; i++) base[i] = NEG;
                for (int m = l; m < r; m++) {
                    int len1 = m - l + 1;
                    if ((len1 - 1) % K1 != t - 2) continue; // t-1 chars
                    const ll *left = buf + OFF(l, m); // h_{t-1}, 2^{t-1}
                    const ll *right = buf + OFF(m + 1, r); // g
                    int half = sz >> 1;
                    for (int mask = 0; mask < sz; mask++) {
                        ll L2 = left[mask >> 1];
                        if (L2 <= NEG / 2) continue;
                        ll R2 = right[mask & 1];
                        if (R2 <= NEG / 2) continue;
                        ll val = L2 + R2;
                        if (val > base[mask]) base[mask] = val;
                    }
                    (void)half;
                }
            }
        }
    }
    // final partition DP: reduce whole string to B blocks
    int B = ((n - 1) % K1) + 1;
    static ll f[2][305];
    for (int q = 0; q <= B; q++) f[0][q] = NEG;
    // f[pos] = max score using q blocks over prefix pos
    // rolling: cur[pos]
    static ll cur[305], nxt[305];
    for (int pos = 0; pos <= n; pos++) cur[pos] = NEG;
    cur[0] = 0;
    for (int q = 0; q < B; q++) {
        for (int pos = 0; pos <= n; pos++) nxt[pos] = NEG;
        for (int l = 0; l < n; l++) {
            if (cur[l] <= NEG / 2) continue;
            for (int len = 1; l + len - 1 < n; len++) {
                if ((len - 1) % K1 != 0) continue;
                int r = l + len - 1;
                const ll *g = buf + OFF(l, r);
                ll best = g[0] > g[1] ? g[0] : g[1];
                if (best <= NEG / 2) continue;
                ll val = cur[l] + best;
                if (val > nxt[r + 1]) nxt[r + 1] = val;
            }
        }
        for (int pos = 0; pos <= n; pos++) cur[pos] = nxt[pos];
    }
    pushll(cur[n]);
    pushc('\n');
    flush();
    return 0;
}
