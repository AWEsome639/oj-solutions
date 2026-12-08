// LOJ 2083 / NOI2016 "You Xiu De Chai Fen" (excellent split)
// Count all (substring, AABB split) pairs, A and B non-empty.
//
// Fix over the WA-95 draft: LCP/LCS are computed exactly with a suffix array
// + sparse-table RMQ instead of a mod-2^64 rolling hash.  The old hash is
// broken deterministically (not by bad luck) by Thue-Morse data: for every
// odd base B, prod_{j=0}^{13} (1 - B^(2^j)) == 0 (mod 2^64) because LTE gives
// v2 >= 14*15/2 = 105 > 64, so two different length-2^14 substrings always
// hash equal.  LOJ test 21 is exactly such a test.
//
// Algorithm (O(n log n) per string, n <= 30000):
// For every half length L and every block boundary x = 0, L, 2L, ... with
// x + L < n, let
//   a = LCP(s[x..], s[x+L..]) capped at L,
//   b = LCS ending at x-1 and x+L-1 capped at L.
// A square AA (|A| = L) starting at p crosses exactly one multiple x of L
// with p <= x <= p+L-1 (any L consecutive integers contain one multiple).
// At that x, s[p..p+L-1] == s[p+L..p+2L-1] iff p >= x-b and p <= x+a-L.
// So each square is counted exactly once, and we add its start/end to
// difference arrays.  After prefix sums, f[i] = number of squares ending at
// i, g[i] = number of squares starting at i, and every AABB split is
// uniquely a square ending at i followed by a square starting at i+1:
//   answer = sum_{i=0}^{n-2} f[i] * g[i+1].
// Answer bound: f[i], g[i] <= n/2, so answer < n^3/24 <= 1.2e12, fits in
// signed 64-bit; f[i]*g[i+1] is promoted to long long before multiplying.

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXN = 30005;

struct SuffixArray {
    int n;
    vector<int> sa, rk, ht;     // ht[r] = LCP(sa[r], sa[r-1]), ht[0] = 0
    vector<int> lg;
    vector<int> st[16];         // sparse table over ht

    void build(const char *s, int len) {
        n = len;
        sa.assign(n, 0);
        rk.assign(n, 0);
        vector<int> tr(n), id(n), cnt(max(n, 256) + 1, 0);
        int classes = 0;
        for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
        for (int i = 1; i <= 255; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[(unsigned char)s[i]]] = i;
        rk[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            if (s[sa[i]] != s[sa[i - 1]]) classes++;
            rk[sa[i]] = classes;
        }
        for (int w = 1; w < n && classes + 1 < n; w <<= 1) {
            int p = 0;
            for (int i = n - w; i < n; i++) id[p++] = i;
            for (int i = 0; i < n; i++)
                if (sa[i] >= w) id[p++] = sa[i] - w;
            fill(cnt.begin(), cnt.begin() + classes + 2, 0);
            for (int i = 0; i < n; i++) cnt[rk[id[i]]]++;
            for (int i = 1; i <= classes; i++) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i--) sa[--cnt[rk[id[i]]]] = id[i];
            tr[sa[0]] = 0;
            int nc = 0;
            for (int i = 1; i < n; i++) {
                int a = sa[i], b = sa[i - 1];
                int a2 = (a + w < n) ? rk[a + w] : -1;
                int b2 = (b + w < n) ? rk[b + w] : -1;
                if (rk[a] != rk[b] || a2 != b2) nc++;
                tr[a] = nc;
            }
            rk.swap(tr);
            classes = nc;
        }
        // Kasai: LCP of adjacent suffixes in SA order.
        ht.assign(n, 0);
        vector<int> pos(n);
        for (int i = 0; i < n; i++) pos[sa[i]] = i;
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (pos[i] == 0) { k = 0; continue; }
            int j = sa[pos[i] - 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
            ht[pos[i]] = k;
            if (k) k--;
        }
        // Sparse table over ht for O(1) range minimum.
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;
        int K = lg[n] + 1;
        for (int j = 0; j < K; j++) st[j].assign(n, 0);
        for (int i = 0; i < n; i++) st[0][i] = ht[i];
        for (int j = 1; j < K; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
    }

    int lcp(int i, int j) const {
        if (i == j) return n - i;
        int a = rk[i], b = rk[j];
        if (a > b) swap(a, b);
        a++;
        int k = lg[b - a + 1];
        return min(st[k][a], st[k][b - (1 << k) + 1]);
    }
};

static char buf[MAXN], rbuf[MAXN];
static int df[MAXN], dg[MAXN];
static long long f[MAXN], g[MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static SuffixArray sf, sr;
    while (T--) {
        if (scanf("%s", buf) != 1) return 0;
        int n = (int)strlen(buf);
        for (int i = 0; i < n; i++) rbuf[i] = buf[n - 1 - i];
        sf.build(buf, n);
        sr.build(rbuf, n);
        for (int i = 0; i <= n; i++) df[i] = dg[i] = 0;
        for (int L = 1; 2 * L <= n; L++) {
            for (int x = 0; x + L < n; x += L) {
                int a = min(sf.lcp(x, x + L), L);
                int b = 0;
                if (x > 0) b = min(sr.lcp(n - x, n - x - L), L);
                int lo = max(x - L + 1, x - b);
                int hi = min(x, x + a - L);
                if (lo > hi) continue;
                // square starts p in [lo, hi], ends at p + 2L - 1
                df[lo + 2 * L - 1]++;
                df[hi + 2 * L]--;
                dg[lo]++;
                dg[hi + 1]--;
            }
        }
        int cur = 0;
        for (int i = 0; i < n; i++) { cur += df[i]; f[i] = cur; }
        cur = 0;
        for (int i = 0; i < n; i++) { cur += dg[i]; g[i] = cur; }
        long long ans = 0;
        for (int i = 0; i + 1 < n; i++) ans += f[i] * g[i + 1];
        printf("%lld\n", ans);
    }
    return 0;
}
