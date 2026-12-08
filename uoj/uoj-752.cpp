// UOJ #752 【UNR #6】Border 的第五种求法
// Model:
//   s[1..n]. occ(t) = #occurrences of t in s. value(t) = f[occ(t)].
//   query (l,r): u = s[l..r], answer = sum over borders t of u (t = u itself counted,
//   empty string NOT counted: sample 1 "ababa" -> f3+f2+f1 = 6) of f[occ(t)].
//   borders of u = { L } U { pi^j(L) : j>=1 } where L = r-l+1, pi = KMP prefix fn of u.
//   occ(u[1..k]) for every prefix of u is read off the SAM by walking u from the root:
//   the reached state's endpos size is occ(u[1..k]).
// Complexity: O(n * 26) memory for the SAM + O(sum (r-l+1)) time.
// Verified: sample 1, brute force randoms, and single-query probes against the official
// border2.ans / border3.ans.  NOT a full-score solution (border2 sum L = 3.5e10).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 500000 + 5;
static const int MAXS = 2 * MAXN;

// ---------- fast input ----------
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

// ---------- suffix automaton ----------
static int nxt[MAXS][26];
static int link_[MAXS], len_[MAXS], cnt_[MAXS], ord_[MAXS], buck_[MAXN];
static int sz_ = 0, last_ = 0;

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
                int clone = newState(len_[p] + 1);
                memcpy(nxt[clone], nxt[q], sizeof(nxt[q]));
                link_[clone] = link_[q];
                cnt_[clone] = 0;
                while (p != -1 && nxt[p][c] == q) { nxt[p][c] = clone; p = link_[p]; }
                link_[q] = clone;
                link_[cur] = clone;
            }
        }
        last_ = cur;
    }
    // endpos sizes: counting sort by len
    memset(buck_, 0, sizeof(int) * (size_t)(n + 1));
    for (int v = 0; v < sz_; v++) buck_[len_[v]]++;
    for (int i = 1; i <= n; i++) buck_[i] += buck_[i - 1];
    for (int v = sz_ - 1; v >= 0; v--) ord_[--buck_[len_[v]]] = v;
    for (int i = sz_ - 1; i >= 0; i--) {
        int v = ord_[i];
        if (link_[v] >= 0) cnt_[link_[v]] += cnt_[v];
    }
}

// ---------- per-query work ----------
static int n_ = 0;
static char s_[MAXN];
static long long f_[MAXN];   // f_[1..n]
static int occ_[MAXN];       // occ_[k] = occ(u[1..k])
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
    samBuild(s_, n_);

    for (int qi = 0; qi < q; qi++) {
        int l = (int)readInt(), r = (int)readInt();
        if (l < 1 || l > n_ || r < l || r > n_) { fprintf(stderr, "FATAL: bad query\n"); abort(); }
        int L = r - l + 1;
        const char *u = s_ + (l - 1);
        // 1) occ of every prefix of u, by walking the SAM from the root
        int v = 0;
        for (int k = 1; k <= L; k++) {
            int c = u[k - 1] - 'a';
            int w = nxt[v][c];
            if (w == 0) { fprintf(stderr, "FATAL: substring not in SAM\n"); abort(); }
            v = w;
            occ_[k] = cnt_[v];
        }
        // 2) KMP prefix function of u
        pi_[1] = 0;
        for (int k = 2; k <= L; k++) {
            int j = pi_[k - 1];
            while (j > 0 && u[j] != u[k - 1]) j = pi_[j];
            if (u[j] == u[k - 1]) j++;
            pi_[k] = j;
        }
        // 3) sum f[occ] over u itself and the failure chain
        long long ans = f_[occ_[L]];
        for (int p = pi_[L]; p > 0; p = pi_[p]) ans += f_[occ_[p]];
        printf("%lld\n", ans);
    }
    return 0;
}
