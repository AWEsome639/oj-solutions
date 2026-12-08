#include <cstdio>
#include <cstring>
#include <algorithm>

typedef long long ll;

static const int MOD = 1000000007;
static const int MAXN = 500005;
static const int AL = 26;

static int Dmaxv[MAXN], Amaxv[MAXN];
static int gD[MAXN], gA[MAXN], par_[MAXN];
static int PWD[AL][MAXN];   /* prefix over boundary index of (Ad+Afr) */
static int PWU[AL][MAXN];   /* prefix over boundary index of (Aa+Afr) */

/* ---------- fast input ---------- */
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline int findp(int x) {
    while (par_[x] != x) { par_[x] = par_[par_[x]]; x = par_[x]; }
    return x;
}

/* given range [l,r] on prefix arrays, produce rsd/rsu = sum of WD/WU */
static int rsd[AL], rsu[AL];
static void getRange(int l, int r) {
    if (l > r) {
        memset(rsd, 0, sizeof(rsd));
        memset(rsu, 0, sizeof(rsu));
        return;
    }
    for (int c = 0; c < AL; c++) {
        int a = PWD[c][r] - PWD[c][l - 1];
        if (a < 0) a += MOD;
        int b = PWU[c][r] - PWU[c][l - 1];
        if (b < 0) b += MOD;
        rsd[c] = a;
        rsu[c] = b;
    }
}
/* part[c'] = sum_{c>c'} rsd[c] + sum_{c<c'} rsu[c] */
static int part[AL];
static void makePart() {
    static int suff[AL + 1], pre[AL + 1];
    suff[AL] = 0;
    for (int c = AL - 1; c >= 0; c--) {
        int s = suff[c + 1] + rsd[c];
        if (s >= MOD) s -= MOD;
        suff[c] = s;
    }
    pre[0] = 0;
    for (int c = 1; c <= AL; c++) {
        int s = pre[c - 1] + rsu[c - 1];
        if (s >= MOD) s -= MOD;
        pre[c] = s;
    }
    for (int c = 0; c < AL; c++) {
        int s = suff[c + 1] + pre[c];
        if (s >= MOD) s -= MOD;
        part[c] = s;
    }
}

int main() {
    int N = readInt();
    int M = readInt();
    if (N <= 0) { printf("0\n"); return 0; }
    for (int j = 0; j < M; j++) {
        int a = readInt(), b = readInt();
        if (a <= 0 || b <= 0 || a > N || b > N) continue;
        if (a < b) { if (b > Dmaxv[a]) Dmaxv[a] = b; }
        else if (b < a) { if (a > Amaxv[b]) Amaxv[b] = a; }
    }

    /* gD[b] = max{ i <= b : Dmaxv[i] > b }, similarly gA; paint ranges in decreasing i */
    for (int i = 0; i <= N + 1; i++) par_[i] = i;
    for (int i = N; i >= 1; i--) {
        int r = Dmaxv[i] - 1;
        if (r > N - 1) r = N - 1;
        if (r < i) continue;
        int x = findp(i);
        while (x <= r) {
            gD[x] = i;
            par_[x] = findp(x + 1);
            x = par_[x];
        }
    }
    for (int i = 0; i <= N + 1; i++) par_[i] = i;
    for (int i = N; i >= 1; i--) {
        int r = Amaxv[i] - 1;
        if (r > N - 1) r = N - 1;
        if (r < i) continue;
        int x = findp(i);
        while (x <= r) {
            gA[x] = i;
            par_[x] = findp(x + 1);
            x = par_[x];
        }
    }

    static int Ad[AL], Aa[AL], Af[AL], pa[AL];
    ll answer = 0;

    for (int b = 1; b <= N; b++) {
        int d = gD[b], u = gA[b];
        memset(Ad, 0, sizeof(Ad));
        memset(Aa, 0, sizeof(Aa));
        memset(Af, 0, sizeof(Af));

        if (d == 0 && u == 0) {
            getRange(1, b - 1);
            makePart();
            for (int c = 0; c < AL; c++) {
                int v = part[c] + 1;
                if (v >= MOD) v -= MOD;
                Af[c] = v;
            }
        } else if (u == 0) {
            /* forced descent: a in [0, d-1]  (a=0 base) */
            getRange(1, d - 1);
            makePart();
            for (int c = 0; c < AL; c++) {
                int v = part[c] + 1;
                if (v >= MOD) v -= MOD;
                Ad[c] = v;
            }
            if (d <= b - 1) {
                getRange(d, b - 1);
                makePart();
                for (int c = 0; c < AL; c++) Af[c] = part[c];
            }
        } else if (d == 0) {
            /* forced ascent: a in [0, u-1] */
            getRange(1, u - 1);
            makePart();
            for (int c = 0; c < AL; c++) {
                int v = part[c] + 1;
                if (v >= MOD) v -= MOD;
                Aa[c] = v;
            }
            if (u <= b - 1) {
                getRange(u, b - 1);
                makePart();
                for (int c = 0; c < AL; c++) Af[c] = part[c];
            }
        } else {
            if (d > u) {
                getRange(u, d - 1);
                makePart();
                for (int c = 0; c < AL; c++) Ad[c] = part[c];
            } else if (u > d) {
                getRange(d, u - 1);
                makePart();
                for (int c = 0; c < AL; c++) Aa[c] = part[c];
            }
            int mx = d > u ? d : u;
            if (mx <= b - 1) {
                getRange(mx, b - 1);
                makePart();
                for (int c = 0; c < AL; c++) Af[c] = part[c];
            }
        }

        if (b == N) {
            for (int c = 0; c < AL; c++) {
                pa[c] = Af[c];
                answer += pa[c];
            }
            answer %= MOD;
        }

        for (int c = 0; c < AL; c++) {
            int vd = PWD[c][b - 1];
            int t = vd + Ad[c]; if (t >= MOD) t -= MOD;
            t += Af[c]; if (t >= MOD) t -= MOD;
            PWD[c][b] = t;
            int vu = PWU[c][b - 1];
            t = vu + Aa[c]; if (t >= MOD) t -= MOD;
            t += Af[c]; if (t >= MOD) t -= MOD;
            PWU[c][b] = t;
        }
    }

    printf("%lld\n", answer % MOD);
    return 0;
}
