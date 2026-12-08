// UOJ #752 【UNR #6】Border 的第五种求法 — naive baseline (SAM + KMP)
// 复杂度 O(n*alphabet + sum L)。仅子任务 1 (n,q<=5000) 可过；其余子任务 TLE。
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 500000;
static int nxt[2 * MAXN + 5][26];
static int link_[2 * MAXN + 5], len_[2 * MAXN + 5], occ_[2 * MAXN + 5];
static int bucket[MAXN + 5], order_[2 * MAXN + 5];
static int st_[MAXN + 5], pi_[MAXN + 5];
static long long f_[MAXN + 5];
static char s_[MAXN + 5], u_[MAXN + 5];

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

int main() {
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
    // ---- SAM ----
    int sz = 1, last = 0;
    link_[0] = -1;
    len_[0] = 0;
    occ_[0] = 0;
    for (int i = 0; i < n; i++) {
        int c = s_[i] - 'a';
        int cur = sz++;
        len_[cur] = len_[last] + 1;
        occ_[cur] = 1;
        int p = last;
        while (p != -1 && !nxt[p][c]) { nxt[p][c] = cur; p = link_[p]; }
        if (p == -1) link_[cur] = 0;
        else {
            int qq = nxt[p][c];
            if (len_[p] + 1 == len_[qq]) link_[cur] = qq;
            else {
                int clone = sz++;
                len_[clone] = len_[p] + 1;
                memcpy(nxt[clone], nxt[qq], sizeof(nxt[qq]));
                link_[clone] = link_[qq];
                occ_[clone] = 0;
                while (p != -1 && nxt[p][c] == qq) { nxt[p][c] = clone; p = link_[p]; }
                link_[qq] = clone;
                link_[cur] = clone;
            }
        }
        last = cur;
    }
    for (int v = 1; v < sz; v++) bucket[len_[v]]++;
    bucket[0]++;  // root has len 0; include it so every order_ slot is written
    for (int i = 1; i <= n; i++) bucket[i] += bucket[i - 1];
    for (int v = sz - 1; v >= 0; v--) order_[--bucket[len_[v]]] = v;
    for (int i = sz - 1; i > 0; i--) {
        int v = order_[i];
        if (link_[v] >= 0) occ_[link_[v]] += occ_[v];
    }
    // ---- queries ----
    for (int qi = 0; qi < q; qi++) {
        int l = (int)readInt(), r = (int)readInt();
        if (l < 1 || l > n || r < l || r > n) die("bad query");
        int L = r - l + 1;
        for (int i = 0; i < L; i++) u_[i] = s_[l - 1 + i];
        // KMP prefix function
        pi_[0] = 0;
        for (int i = 1; i < L; i++) {
            int j = pi_[i - 1];
            while (j > 0 && u_[i] != u_[j]) j = pi_[j - 1];
            if (u_[i] == u_[j]) j++;
            pi_[i] = j;
        }
        // SAM walk for each prefix length
        int v = 0;
        for (int p = 1; p <= L; p++) {
            v = nxt[v][u_[p - 1] - 'a'];
            if (v == 0) die("SAM walk lost");
            st_[p] = v;
        }
        long long ans = 0;
        for (int p = L; p > 0; p = pi_[p - 1]) ans += f_[occ_[st_[p]]];
        printf("%lld\n", ans);
    }
    return 0;
}
