#include <bits/stdc++.h>
using namespace std;

static const int MAXM = 100000;

static int N, M, P;
static int A[MAXM], B[MAXM], C[MAXM], D[MAXM];

static int SZ;        /* power of two >= N */
static int *segHead;  /* size 2*SZ, -1 = empty */
static int *eJ;       /* entry payload: journey<<1 | dir */
static int *eN;       /* entry next */
static int ecnt;

static inline void addEntry(int node, int code) {
    eJ[ecnt] = code;
    eN[ecnt] = segHead[node];
    segHead[node] = ecnt++;
}

/* insert [l,r] (0-indexed, inclusive) into canonical segment-tree nodes */
static inline void addInterval(int l, int r, int code) {
    int L = l + SZ, R = r + 1 + SZ;
    while (L < R) {
        if (L & 1) addEntry(L++, code);
        if (R & 1) addEntry(--R, code);
        L >>= 1;
        R >>= 1;
    }
}

/* find smallest unassigned position >= x (x in [0,N], N is sentinel) */
static inline int getNext(int x, int *par) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != x) {
        int t = par[x];
        par[x] = r;
        x = t;
    }
    return r;
}

/* ---------- fast input ---------- */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int readCh() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = readCh();
    while (c < '0' || c > '9') {
        if (c == -1) return -1;
        c = readCh();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readCh();
    }
    return x;
}

/* ---------- fast output ---------- */
static char obuf[1 << 22];
static int opos = 0;
static inline void outInt(int x) {
    if (opos > (1 << 22) - 16) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
    char tmp[12];
    int n = 0;
    if (x == 0) {
        tmp[n++] = '0';
    } else {
        if (x < 0) {
            obuf[opos++] = '-';
            x = -x;
        }
        while (x) {
            tmp[n++] = (char)('0' + x % 10);
            x /= 10;
        }
    }
    while (n) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

int main() {
    N = readInt();
    M = readInt();
    P = readInt();
    if (N <= 0) return 0;
    for (int i = 0; i < M; i++) {
        A[i] = readInt();
        B[i] = readInt();
        C[i] = readInt();
        D[i] = readInt();
    }

    SZ = 1;
    while (SZ < N) SZ <<= 1;

    segHead = new int[2 * SZ];
    for (int i = 0; i < 2 * SZ; i++) segHead[i] = -1;

    /* count canonical nodes exactly, then allocate just enough */
    long long totalEntries = 1;
    for (int i = 0; i < M; i++) {
        int l = A[i] - 1 + SZ, r = B[i] - 1 + 1 + SZ;
        while (l < r) {
            if (l & 1) { ++totalEntries; ++l; }
            if (r & 1) { --r; ++totalEntries; }
            l >>= 1;
            r >>= 1;
        }
        l = C[i] - 1 + SZ;
        r = D[i] - 1 + 1 + SZ;
        while (l < r) {
            if (l & 1) { ++totalEntries; ++l; }
            if (r & 1) { --r; ++totalEntries; }
            l >>= 1;
            r >>= 1;
        }
    }
    int capE = (int)totalEntries;
    eJ = new int[capE];
    eN = new int[capE];
    ecnt = 0;

    /* entries inserted for [A,B] fire towards [C,D] and vice versa */
    for (int i = 0; i < M; i++) {
        int a = A[i] - 1, b = B[i] - 1, c = C[i] - 1, d = D[i] - 1;
        addInterval(a, b, (i << 1) | 0);
        addInterval(c, d, (i << 1) | 1);
    }

    int *dist = new int[N];
    for (int i = 0; i < N; i++) dist[i] = -1;
    int *par = new int[N + 1];
    for (int i = 0; i <= N; i++) par[i] = i;
    int *que = new int[N];
    char *fired = new char[2 * (long long)M + 1];
    memset(fired, 0, (size_t)(2 * (long long)M + 1));

    int qh = 0, qt = 0;
    int start = P - 1;
    if (start < 0) start = 0;
    if (start >= N) start = N - 1;
    dist[start] = 0;
    par[start] = start + 1;
    que[qt++] = start;

    while (qh < qt) {
        int u = que[qh++];
        int nd = dist[u] + 1;
        for (int v = SZ + u; v >= 1; v >>= 1) {
            int e = segHead[v];
            if (e < 0) continue;
            segHead[v] = -1; /* each pending list is consumed exactly once */
            while (e >= 0) {
                int code = eJ[e];
                e = eN[e];
                if (fired[code]) continue;
                fired[code] = 1;
                int j = code >> 1;
                int L, R;
                if (code & 1) {
                    L = A[j] - 1;
                    R = B[j] - 1;
                } else {
                    L = C[j] - 1;
                    R = D[j] - 1;
                }
                int x = getNext(L, par);
                while (x <= R) {
                    dist[x] = nd;
                    que[qt++] = x;
                    par[x] = x + 1;
                    x = getNext(x + 1, par);
                }
            }
        }
    }

    for (int i = 0; i < N; i++) outInt(dist[i]);
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
