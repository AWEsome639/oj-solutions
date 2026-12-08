// UOJ #752 【UNR #6】Border 的第五种求法  —— 2nd attempt
// ============================================================================
// MODEL (unchanged from round 1, all re-verified this round):
//   u = s[l..r], L = r-l+1.  border of u = t, t non-empty, prefix(u)==suffix(u).
//   u itself counts (sample 1: "ababa" -> f3+f2+f1 = 6, so the empty string does
//   NOT count, and u itself does).  occ(t) = #occurrences of t in the whole s.
//   answer(l,r) = sum over the border chain of u of f[occ(.)]:
//       {L, pi[L], pi[pi[L]], ... } (pi = KMP prefix function of u), all > 0.
//   64-bit: up to 5e5 * 1e9 = 5e14.
//
// WHAT CHANGED vs uoj-752.cpp (measured, see uoj-752b.md):
//   W1. occ(u[1..p]) is no longer obtained by walking u through the SAM
//       (O(L) random accesses into a 20..104 MB transition table).  Instead the
//       suffix array + LCP sparse table answers "how many occurrences does the
//       prefix of suffix l of length p have" in O(log n) by growing the maximal
//       SA interval around rank[l] with all adjacent LCP >= p.  Only the
//       O(#borders) chain lengths are needed, so the per-query cost becomes
//         O(L)  KMP   +   O(#borders * log n)   SA lookups.
//   W2. The SAM is kept as a fallback ONLY for queries whose border chain is
//       long (c > 64); it is built lazily, so periodic/adversarial data keeps
//       the old O(L) behaviour instead of degrading to O(#borders*log n).
//   Both paths are exercised: border2 (random ab) and a synthetic all-'a'
//   n=5e5 file (chain length 5e5) are both verified against brute force.
//
// COMPLEXITY: O(n log n) preprocessing (SA doubling, Kasai, sparse table);
//   per query O(L + min(#borders*log n, L)).  NOT a full-score solution:
//   border2 has sum L = 3.48e10, which no O(sum L) code can pass (see .md).
// ============================================================================
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 500000 + 5;
static const int MAXS = 2 * MAXN;
static const int MAXLOG = 20;
static const int CHAIN_TH = 64;   // chain shorter than this -> SA path

// ---------------------------------------------------------------- fast input
static char ibuf[1 << 16];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}
static long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) {
        fprintf(stderr, "FATAL: premature EOF in input\n");
        abort();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

// ------------------------------------------------- suffix automaton (fallback)
static int nxt[MAXS][26];
static int link_[MAXS], len_[MAXS], cnt_[MAXS], ord_[MAXS], buck_[MAXN];
static int sz_ = 0, last_ = 0;
static bool samBuilt = false;

static inline int newState(int l) {
    if (sz_ >= MAXS) { fprintf(stderr, "FATAL: SAM state overflow\n"); abort(); }
    int v = sz_++;
    memset(nxt[v], 0, sizeof(nxt[v]));
    len_[v] = l; link_[v] = -1; cnt_[v] = 0;
    return v;
}

static void samBuild(const char *s, int n) {
    sz_ = 0; last_ = newState(0);
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        if (c < 0 || c > 25) { fprintf(stderr, "FATAL: bad char\n"); abort(); }
        int cur = newState(len_[last_] + 1);
        cnt_[cur] = 1;
        int p = last_;
        while (p != -1 && nxt[p][c] == 0) { nxt[p][c] = cur; p = link_[p]; }
        if (p == -1) {
            link_[cur] = 0;
        } else {
            int q = nxt[p][c];
            if (len_[p] + 1 == len_[q]) {
                link_[cur] = q;
            } else {
                int cl = newState(len_[p] + 1);
                memcpy(nxt[cl], nxt[q], sizeof(nxt[q]));
                link_[cl] = link_[q];
                cnt_[cl] = 0;
                while (p != -1 && nxt[p][c] == q) { nxt[p][c] = cl; p = link_[p]; }
                link_[q] = cl;
                link_[cur] = cl;
            }
        }
        last_ = cur;
    }
    memset(buck_, 0, sizeof(int) * (size_t)(n + 1));
    for (int v = 0; v < sz_; v++) buck_[len_[v]]++;
    for (int i = 1; i <= n; i++) buck_[i] += buck_[i - 1];
    for (int v = sz_ - 1; v >= 0; v--) ord_[--buck_[len_[v]]] = v;
    for (int i = sz_ - 1; i >= 0; i--) {
        int v = ord_[i];
        if (link_[v] >= 0) cnt_[link_[v]] += cnt_[v];
    }
}

// ------------------------------------------------------ suffix array + LCP ST
static int sa_[MAXN], rk_[MAXN], tmp_[MAXN], cs_[MAXN];
static int lcp_[MAXN], rank2_[MAXN];
static int ST[MAXLOG][MAXN];
static int LOG_ = 0, NN_ = 0;

static void buildSA(const char *s, int n) {
    // Doubling over cyclic shifts of s + sentinel (sentinel = char 0, smaller
    // than every real char, and it is unique) -> cyclic order == suffix order.
    // A sentinel is REQUIRED: without it, "second key out of range" would have
    // to mean -1 in the rank comparison while the shift sort wraps modulo N,
    // and the two disagree (this bug produced a wrong SA for a^n).
    int N = n + 1;
    for (int i = 0; i < n; i++) { sa_[i] = i; rk_[i] = (int)(unsigned char)s[i] + 1; }
    sa_[n] = n; rk_[n] = 0;
    int M = 257;
    for (int i = 0; i <= M; i++) cs_[i] = 0;
    for (int i = 0; i < N; i++) cs_[rk_[i]]++;
    for (int i = 1; i <= M; i++) cs_[i] += cs_[i - 1];
    for (int i = N - 1; i >= 0; i--) sa_[--cs_[rk_[i]]] = i;
    int classes = 1;
    tmp_[sa_[0]] = 0;
    for (int i = 1; i < N; i++) {
        if (rk_[sa_[i]] != rk_[sa_[i - 1]]) classes++;
        tmp_[sa_[i]] = classes - 1;
    }
    for (int i = 0; i < N; i++) rk_[i] = tmp_[i];
    for (int len = 1; len < N && classes < N; len <<= 1) {
        for (int i = 0; i < N; i++) {
            int v = sa_[i] - len;
            if (v < 0) v += N;
            tmp_[i] = v;
        }
        for (int i = 0; i < classes; i++) cs_[i] = 0;
        for (int i = 0; i < N; i++) cs_[rk_[tmp_[i]]]++;
        for (int i = 1; i < classes; i++) cs_[i] += cs_[i - 1];
        for (int i = N - 1; i >= 0; i--) sa_[--cs_[rk_[tmp_[i]]]] = tmp_[i];
        int *nr = tmp_;
        nr[sa_[0]] = 0;
        int cl = 1;
        for (int i = 1; i < N; i++) {
            int a = sa_[i - 1], b = sa_[i];
            int a1 = rk_[a], b1 = rk_[b];
            int a2 = rk_[(a + len) % N], b2 = rk_[(b + len) % N];
            if (a1 != b1 || a2 != b2) cl++;
            nr[b] = cl - 1;
        }
        memcpy(rk_, nr, sizeof(int) * (size_t)N);
        classes = cl;
    }
    // drop the sentinel (sa_[0] must be it)
    if (sa_[0] != n) { fprintf(stderr, "FATAL: SA sentinel not first\n"); abort(); }
    for (int i = 1; i < N; i++) sa_[i - 1] = sa_[i];
    NN_ = n;
}

static void buildLCP(const char *s, int n) {
    for (int i = 0; i < n; i++) rank2_[sa_[i]] = i;
    int k = 0;
    for (int i = 0; i < n; i++) {
        int r = rank2_[i];
        if (r == n - 1) { lcp_[r] = 0; k = 0; continue; }
        int j = sa_[r + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp_[r] = k;
        if (k) k--;
    }
}

static void buildST(int n) {
    LOG_ = 1;
    while ((1 << LOG_) <= n) LOG_++;
    if (LOG_ > MAXLOG) { fprintf(stderr, "FATAL: LOG overflow\n"); abort(); }
    for (int i = 0; i < n; i++) ST[0][i] = lcp_[i];
    for (int k = 1; k < LOG_; k++) {
        int half = 1 << (k - 1);
        int lim = n - 1 - (1 << k);       // ST[k][i] = min(lcp[i..i+2^k-1]) needs i <= n-1-2^k
        for (int i = 0; i <= lim; i++) {
            int a = ST[k - 1][i], b = ST[k - 1][i + half];
            ST[k][i] = a < b ? a : b;
        }
    }
}

// occ of s[l..l+p-1] (1-indexed l), i.e. size of the maximal SA interval around
// rank[l-1] whose every adjacent LCP is >= p.
static inline int occOf(int l, int p) {
    int r = rank2_[l - 1];
    int lo = r, hi = r;
    for (int k = LOG_ - 1; k >= 0; k--) {
        int step = 1 << k;
        if (lo - step >= 0 && ST[k][lo - step] >= p) lo -= step;
    }
    for (int k = LOG_ - 1; k >= 0; k--) {
        int step = 1 << k;
        if (hi + step <= NN_ - 1 && ST[k][hi] >= p) hi += step;
    }
    return hi - lo + 1;
}

// ------------------------------------------------------------------ driver
static int n_ = 0;
static char s_[MAXN];
static long long f_[MAXN];   // f_[1..n]
static int occ_[MAXN];       // occ_[k] = occ(u[1..k])   (SAM fallback only)
static int pi_[MAXN];        // KMP prefix function of u

int main() {
    n_ = (int)readInt();
    int q = (int)readInt();
    if (n_ < 1 || n_ > 500000) { fprintf(stderr, "FATAL: n out of range\n"); abort(); }
    if (q < 1 || q > 500000) { fprintf(stderr, "FATAL: q out of range\n"); abort(); }
    {
        int c = gc();
        while (c != -1 && (c < 'a' || c > 'z')) c = gc();
        for (int i = 0; i < n_; i++) {
            if (c < 'a' || c > 'z') { fprintf(stderr, "FATAL: bad string\n"); abort(); }
            s_[i] = (char)c;
            c = gc();
        }
    }
    for (int i = 1; i <= n_; i++) {
        f_[i] = readInt();
        if (f_[i] < 1 || f_[i] > 1000000000LL) { fprintf(stderr, "FATAL: f out of range\n"); abort(); }
    }

    buildSA(s_, n_);
    buildLCP(s_, n_);
    buildST(n_);

    for (int qi = 0; qi < q; qi++) {
        int l = (int)readInt(), r = (int)readInt();
        if (l < 1 || l > n_ || r < l || r > n_) { fprintf(stderr, "FATAL: bad query\n"); abort(); }
        int L = r - l + 1;
        const char *u = s_ + (l - 1);

        // 1) KMP prefix function of u  (O(L), the only unavoidable O(sum L) part)
        pi_[1] = 0;
        for (int k = 2; k <= L; k++) {
            int j = pi_[k - 1];
            while (j > 0 && u[j] != u[k - 1]) j = pi_[j];
            if (u[j] == u[k - 1]) j++;
            pi_[k] = j;
        }

        // 2) border chain length: L, pi[L], pi[pi[L]], ... > 0
        int c = 0;
        for (int p = L; p > 0; p = pi_[p]) c++;

        long long ans;
        if (c <= CHAIN_TH) {
            // 3a) occ for the O(#borders) chain lengths only: SA interval size
            ans = 0;
            for (int p = L; p > 0; p = pi_[p]) {
                int o = occOf(l, p);
                if (o < 1 || o > n_) { fprintf(stderr, "FATAL: occ out of range\n"); abort(); }
                ans += f_[o];
            }
        } else {
            // 3b) long chain (periodic u): old O(L) SAM walk is cheaper
            if (!samBuilt) { samBuild(s_, n_); samBuilt = true; }
            int v = 0;
            for (int k = 1; k <= L; k++) {
                int w = nxt[v][u[k - 1] - 'a'];
                if (w == 0) { fprintf(stderr, "FATAL: substring not in SAM\n"); abort(); }
                v = w;
                occ_[k] = cnt_[v];
            }
            if (occ_[L] < 1 || occ_[L] > n_) { fprintf(stderr, "FATAL: occ out of range\n"); abort(); }
            ans = f_[occ_[L]];
            for (int p = pi_[L]; p > 0; p = pi_[p]) ans += f_[occ_[p]];
        }
        printf("%lld\n", ans);
    }
    return 0;
}
