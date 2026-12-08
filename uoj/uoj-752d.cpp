// UOJ #752 【UNR #6】Border 的第五种求法 — round 4 (uoj-752d)
//
// Baseline (uoj-752c) spent 77.5% of its time in the per-query SAM walk
// (26-way dense transition table, 104 MB, one serial random access per char).
// Round-4 measurement on attachment border3 (sum L = 2.4904e8):
//   sam_walk 3.46-3.56 s (77.5%) | kmp 0.88-0.89 s (19.8%) | chain sum 0.09 s
// so the walk, not KMP, was the bottleneck.
//
// This version removes the per-query walk entirely:
//   * build the SAM of the REVERSED string s^R; its suffix-link tree is the
//     suffix tree of s, so the suffix-link chain of the state of the prefix of
//     s^R of length n-j enumerates the substrings starting at j, longest first;
//   * the state holding s[j..j+p-1]^R is the highest ancestor (in suffix links)
//     with len >= p -> found by binary lifting in O(log n);
//   * occ of that state = endpos size in s^R = number of occurrences of
//     s[j..j+p-1] in s (same value, occurrences are just mirrored).
// Per query: O(L) KMP (unavoidable for a border chain) + O(#borders * log n),
// and the KMP now runs in place on s_ (the L-char copy is gone).
//
// PROF build (-DPROF) prints per-phase wall time on stderr; the default build
// carries no instrumentation.
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 500000;
static const int MAXS = 2 * MAXN + 5;
static const int LG = 20;  // suffix-link chains are <= n <= 500000 < 2^19

static int nxt_[MAXS][26];
static int link_[MAXS], len_[MAXS], occ_[MAXS];
static int bucket[MAXN + 5], order_[MAXS];
static int pref_[MAXN + 5];   // pref_[t] = state of s^R[0..t-1]
static int leafp_[MAXN + 5];  // leafp_[j] = pref_[n-j] = state whose link chain = prefixes of suffix j
static int up_[LG][MAXS];     // binary lifting over suffix links
static int pi_[MAXN + 5];
static long long f_[MAXN + 5];
static char s_[MAXN + 5];

static void die(const char *msg) {
    fprintf(stderr, "ABORT: %s\n", msg);
    abort();
}

// fast input
static char ibuf[1 << 25];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) die("unexpected EOF");
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

#ifdef PROF
#include <ctime>
static double now_s() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + 1e-9 * (double)ts.tv_nsec;
}
static double t_kmp = 0, t_locate = 0, t_read = 0, t_sam = 0, t_lift = 0;
#endif

// number of occurrences of s[j..j+p-1] in s (0-based, requires j+p <= n)
static inline int occAt(int j, int p) {
    int v = leafp_[j];
    if (len_[v] < p) die("locate: request longer than suffix");
    for (int k = LG - 1; k >= 0; k--) {
        int w = up_[k][v];
        if (len_[w] >= p) v = w;
    }
    if (!(len_[v] >= p && len_[link_[v]] < p)) die("locate: state not tight");
    return occ_[v];
}

int main() {
#ifdef PROF
    double t0 = now_s(), tt;
#endif
    int n = (int)readInt(), q = (int)readInt();
    if (n < 1 || n > MAXN) die("n out of range");
    if (q < 1 || q > MAXN) die("q out of range");
    {
        int c = gc();
        while (c != -1 && (c < 'a' || c > 'z')) c = gc();
        for (int i = 0; i < n; i++) {
            if (c < 'a' || c > 'z') die("bad char in s");
            s_[i] = (char)c;
            c = gc();
        }
    }
    for (int i = 1; i <= n; i++) {
        f_[i] = readInt();
        if (f_[i] < 1 || f_[i] > 1000000000LL) die("f out of range");
    }
#ifdef PROF
    t_sam = now_s();
#endif
    // ---- SAM of the reversed string, recording each prefix state ----
    int sz = 1, last = 0;
    link_[0] = -1;
    len_[0] = 0;
    occ_[0] = 0;
    for (int i = 0; i < n; i++) {
        int c = s_[n - 1 - i] - 'a';
        int cur = sz++;
        len_[cur] = len_[last] + 1;
        occ_[cur] = 1;
        int p = last;
        while (p != -1 && !nxt_[p][c]) { nxt_[p][c] = cur; p = link_[p]; }
        if (p == -1) link_[cur] = 0;
        else {
            int qq = nxt_[p][c];
            if (len_[p] + 1 == len_[qq]) link_[cur] = qq;
            else {
                int clone = sz++;
                len_[clone] = len_[p] + 1;
                memcpy(nxt_[clone], nxt_[qq], sizeof(nxt_[qq]));
                link_[clone] = link_[qq];
                occ_[clone] = 0;
                while (p != -1 && nxt_[p][c] == qq) { nxt_[p][c] = clone; p = link_[p]; }
                link_[qq] = clone;
                link_[cur] = clone;
            }
        }
        last = cur;
        pref_[i + 1] = last;
    }
    for (int v = 1; v < sz; v++) bucket[len_[v]]++;
    bucket[0]++;  // root: len 0, so every order_ slot gets written
    for (int i = 1; i <= n; i++) bucket[i] += bucket[i - 1];
    for (int v = sz - 1; v >= 0; v--) order_[--bucket[len_[v]]] = v;
    for (int i = sz - 1; i > 0; i--) {
        int v = order_[i];
        if (link_[v] >= 0) occ_[link_[v]] += occ_[v];
    }
    for (int j = 0; j < n; j++) leafp_[j] = pref_[n - j];
#ifdef PROF
    t_sam = now_s() - t_sam;
    t_lift = now_s();
#endif
    up_[0][0] = 0;
    for (int v = 1; v < sz; v++) up_[0][v] = link_[v];  // link_ >= 0 for v >= 1
    for (int k = 1; k < LG; k++)
        for (int v = 0; v < sz; v++) up_[k][v] = up_[k - 1][up_[k - 1][v]];
#ifdef PROF
    t_lift = now_s() - t_lift;
    t0 = now_s();
#endif
    // ---- queries ----
    for (int qi = 0; qi < q; qi++) {
#ifdef PROF
        tt = now_s();
#endif
        int l = (int)readInt(), r = (int)readInt();
        if (l < 1 || l > n || r < l || r > n) die("bad query");
#ifdef PROF
        t_read += now_s() - tt; tt = now_s();
#endif
        int L = r - l + 1, l0 = l - 1;
        // KMP prefix function of u = s[l..r], computed in place on s_
        pi_[0] = 0;
        for (int i = 1; i < L; i++) {
            int j = pi_[i - 1];
            while (j > 0 && s_[l0 + i] != s_[l0 + j]) j = pi_[j - 1];
            if (s_[l0 + i] == s_[l0 + j]) j++;
            pi_[i] = j;
        }
#ifdef PROF
        t_kmp += now_s() - tt; tt = now_s();
#endif
        long long ans = 0;
        for (int p = L; p > 0; p = pi_[p - 1]) ans += f_[occAt(l0, p)];
        printf("%lld\n", ans);
#ifdef PROF
        t_locate += now_s() - tt;
#endif
    }
#ifdef PROF
    double tot = now_s() - t0;
    fprintf(stderr,
            "[PROF] sam_build=%.3f  lift_build=%.3f  queries_total=%.3f\n"
            "[PROF]   read_in=%.3f  kmp=%.3f  locate+chain=%.3f\n"
            "[PROF]   (residual=%.3f)\n",
            t_sam, t_lift, tot, t_read, t_kmp, t_locate,
            tot - (t_read + t_kmp + t_locate));
#endif
    return 0;
}
