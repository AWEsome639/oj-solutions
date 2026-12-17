#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 400005;
static const int MAXQ = 400005;

/* Phase 1 uses ll s[0..n] for prefix sums.
   Phase 2 reuses the same memory as query arrays qnext/qR (qR later holds answers). */
static union {
    ll s[MAXN + 5];
    struct {
        int qnext[MAXQ + 5];
        int qR[MAXQ + 5];
    } q;
} U;

static int garr[MAXN + 5];   /* prv[r], then garr[i] = endAt[i] + 1 (parent jump) */
static int B[MAXN + 10];     /* B[u] = first i with garr[i] >= u */
static int pathArr[MAXN + 10]; /* also used as index array during sort */
static int qhead[MAXN + 5];

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline bool readInt(ll &x) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) return false;
    int sgn = 0;
    if (c == '-') { sgn = 1; c = gc(); }
    x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    if (sgn) x = -x;
    return true;
}

static char obuf[1 << 16];
static int opos = 0;

static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
static inline void writeInt(int x) {
    if (opos + 16 > (int)sizeof(obuf)) flushOut();
    if (x == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    char tmp[16];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    ll x;
    if (!readInt(x)) return 0;
    int n = (int)x;
    U.s[0] = 0;
    for (int i = 1; i <= n; i++) {
        readInt(x);
        U.s[i] = U.s[i - 1] + x;
    }
    int *idx = pathArr;
    for (int i = 0; i <= n; i++) idx[i] = i;
    sort(idx, idx + n + 1, [](int a, int b) {
        if (U.s[a] != U.s[b]) return U.s[a] < U.s[b];
        return a < b;
    });
    /* prv[r] stored in garr[r] (-1 if no previous equal prefix sum) */
    for (int i = 0; i <= n; ) {
        int j = i + 1;
        while (j <= n && U.s[idx[j]] == U.s[idx[i]]) j++;
        int prev = -1;
        for (int k = i; k < j; k++) {
            int id = idx[k];
            if (id >= 1) garr[id] = prev;
            prev = id;
        }
        i = j;
    }
    /* Compute endAt in place: as r increases, all yet-unanswered i <= prv[r]+1
       get endAt[i] = r (first such r). Store g = endAt+1. */
    int cur = 1;
    for (int r = 1; r <= n; r++) {
        int a = (garr[r] >= 0) ? garr[r] + 1 : 0;
        while (cur <= a) { garr[cur] = r + 1; cur++; }
    }
    while (cur <= n) { garr[cur] = n + 2; cur++; }
    garr[n + 1] = n + 2;
    /* B[u] = first index i in [1,n+1] with garr[i] >= u */
    int ptr = 1;
    for (int u = 1; u <= n + 2; u++) {
        while (ptr <= n + 1 && garr[ptr] < u) ptr++;
        B[u] = ptr;
    }
    B[n + 3] = n + 2;

    ll qx;
    readInt(qx);
    int q = (int)qx;
    for (int i = 1; i <= n + 2; i++) qhead[i] = -1;
    for (int i = 0; i < q; i++) {
        ll lx, rx;
        readInt(lx); readInt(rx);
        int L = (int)lx, R = (int)rx;
        U.q.qR[i] = R;
        U.q.qnext[i] = qhead[L];
        qhead[L] = i;
    }
    int root = n + 2;
    pathArr[0] = root;
    qhead[root] = B[root];
    int d = 0;
    for (;;) {
        int u = pathArr[d];
        int endChild = B[u + 1] - 1;
        if (qhead[u] <= endChild) {
            int v = qhead[u]++;
            pathArr[++d] = v;
            for (int qi = qhead[v]; qi != -1; qi = U.q.qnext[qi]) {
                int T = U.q.qR[qi] + 1;
                int lo = 0, hi = d;
                while (lo + 1 < hi) {
                    int mid = (lo + hi) >> 1;
                    if (pathArr[mid] <= T) hi = mid; else lo = mid;
                }
                U.q.qR[qi] = d - hi;
            }
            qhead[v] = B[v];
        } else {
            if (d == 0) break;
            --d;
        }
    }
    for (int i = 0; i < q; i++) writeInt(U.q.qR[i]);
    flushOut();
    return 0;
}
