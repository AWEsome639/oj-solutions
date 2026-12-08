// UOJ #551 【UNR #4】校园闲逛
// 模型: A(z)[i][j] = sum_{edge i->j} z^{c};   answer(x,y,v) = [z^v] (I - A(z))^{-1}_{x,y}
// 做法: 多项式矩阵 Newton 迭代求逆, NTT 加速, O(n^3 V log V)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

/* ---------- fast input ---------- */
namespace FastIO {
static const int IBUF = 1 << 22;
static char ibuf[IBUF];
static int ilen = 0, ipos = 0;
inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
}  // namespace FastIO

static inline int qpow(long long a, long long b) {
    long long r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return (int)r;
}

/* ---------- NTT ---------- */
static int revT[1 << 17];
static int rtBuf[1 << 17];      // forward root tables, concatenated per level
static int itBuf[1 << 17];      // inverse root tables
static int *rtLv[19];
static int *itLv[19];
static int preparedN = 0;

static void buildRev(int n) {
    int lg = 0;
    while ((1 << lg) < n) lg++;
    revT[0] = 0;
    for (int i = 1; i < n; i++)
        revT[i] = (revT[i >> 1] >> 1) | ((i & 1) << (lg - 1));
}

static void prepareRoots(int n) {
    if (preparedN == n) return;
    preparedN = n;
    int off = 0;
    for (int len = 2, k = 1; len <= n; len <<= 1, k++) {
        int half = len >> 1;
        int w = qpow(PRIMITIVE_ROOT, (MOD - 1) / len);
        long long cur = 1;
        for (int j = 0; j < half; j++) { rtBuf[off + j] = (int)cur; cur = cur * w % MOD; }
        int iw = qpow(w, MOD - 2);
        cur = 1;
        for (int j = 0; j < half; j++) { itBuf[off + j] = (int)cur; cur = cur * iw % MOD; }
        rtLv[k] = rtBuf + off;
        itLv[k] = itBuf + off;
        off += half;
    }
}

static void ntt(int *a, int n, bool invert) {
    for (int i = 0; i < n; i++)
        if (i < revT[i]) { int t = a[i]; a[i] = a[revT[i]]; a[revT[i]] = t; }
    for (int len = 2, k = 1; len <= n; len <<= 1, k++) {
        int half = len >> 1;
        const int *wt = invert ? itLv[k] : rtLv[k];
        for (int i = 0; i < n; i += len) {
            int *p = a + i, *q = a + i + half;
            for (int j = 0; j < half; j++) {
                int u = p[j];
                int v = (int)((long long)wt[j] * q[j] % MOD);
                int s = u + v; if (s >= MOD) s -= MOD;
                int d = u - v; if (d < 0) d += MOD;
                p[j] = s; q[j] = d;
            }
        }
    }
    if (invert) {
        int ninv = qpow(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)((long long)a[i] * ninv % MOD);
    }
}

/* ---------- problem state ---------- */
static int N, M, Q, VMAX;
static int pm;            // polynomial length, power of two >= VMAX+1
static int stride;        // = pm
static vector<int> Mp;    // M = I - A, n*n polys
static vector<int> Xp;    // current inverse, n*n polys
static vector<int> B0, B1, XH, TMP;  // NTT work buffers, n*n polys each

static void matmulFreq(const int *A, const int *B, int *C, int S) {
    int localA[8][8], localB[8][8], localC[8][8];
    for (int k = 0; k < S; k++) {
        const int base = k;
        for (int i = 0; i < N; i++) {
            int row = i * N;
            for (int j = 0; j < N; j++) {
                localA[i][j] = A[(row + j) * stride + base];
                localB[i][j] = B[(row + j) * stride + base];
            }
        }
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                long long s = 0;
                for (int r = 0; r < N; r++) s += (long long)localA[i][r] * localB[r][j];
                localC[i][j] = (int)(s % MOD);
            }
        }
        for (int i = 0; i < N; i++) {
            int row = i * N;
            for (int j = 0; j < N; j++) C[(row + j) * stride + base] = localC[i][j];
        }
    }
}

/* one doubling step: X (length L) -> X' (length 2L) */
static void step(int L) {
    int S = L << 1;
    int nn = N * N;
    /* 1) load A0 = M[0..L), A1 = M[L..2L), XH = X[0..L) padded to S */
    for (int e = 0; e < nn; e++) {
        const int *s = &Mp[e * stride];
        int *d0 = &B0[e * stride];
        int *d1 = &B1[e * stride];
        int *dx = &XH[e * stride];
        memcpy(d0, s, (size_t)L * sizeof(int));
        memset(d0 + L, 0, (size_t)L * sizeof(int));
        memcpy(d1, s + L, (size_t)L * sizeof(int));
        memset(d1 + L, 0, (size_t)L * sizeof(int));
        memcpy(dx, &Xp[e * stride], (size_t)L * sizeof(int));
        memset(dx + L, 0, (size_t)L * sizeof(int));
    }
    /* 2) forward NTT */
    for (int e = 0; e < nn; e++) {
        ntt(&B0[e * stride], S, false);
        ntt(&B1[e * stride], S, false);
        ntt(&XH[e * stride], S, false);
    }
    /* 3) P0 = B0 * XH -> TMP ; P1 = B1 * XH -> B0 (B0 still needed for P0, so do P0 first) */
    matmulFreq(&B0[0], &XH[0], &TMP[0], S);
    /* after P0 is stored in TMP, B0 is free */
    matmulFreq(&B1[0], &XH[0], &B0[0], S);
    /* 4) inverse NTT */
    for (int e = 0; e < nn; e++) {
        ntt(&TMP[e * stride], S, true);
        ntt(&B0[e * stride], S, true);
    }
    /* 5) P_high[i] = P0[L+i] + P1[i] (i<L), negate, store into TMP[0..L) */
    for (int e = 0; e < nn; e++) {
        int *t = &TMP[e * stride];
        int *p1 = &B0[e * stride];
        for (int i = 0; i < L; i++) {
            int v = t[L + i] + p1[i];
            if (v >= MOD) v -= MOD;
            t[i] = v ? MOD - v : 0;
        }
        memset(t + L, 0, (size_t)L * sizeof(int));
    }
    /* 6) NTT(P_high) and Q = XH * P_high (frequency), result to B0 */
    for (int e = 0; e < nn; e++) ntt(&TMP[e * stride], S, false);
    matmulFreq(&XH[0], &TMP[0], &B0[0], S);
    for (int e = 0; e < nn; e++) ntt(&B0[e * stride], S, true);
    /* 7) X[L..2L) = Q[0..L)  (Q already equals -X*P_high) */
    for (int e = 0; e < nn; e++) {
        int *dst = &Xp[e * stride];
        int *q = &B0[e * stride];
        for (int t = 0; t < L; t++) dst[L + t] = q[t];
    }
}

int main() {
    N = FastIO::readInt();
    M = FastIO::readInt();
    Q = FastIO::readInt();
    VMAX = FastIO::readInt();
    if (N <= 0) return 0;
    int need = VMAX + 1;
    pm = 1;
    while (pm < need) pm <<= 1;
    stride = pm;
    int nn = N * N;
    Mp.assign((size_t)nn * stride, 0);
    /* M = I - A */
    for (int i = 0; i < M; i++) {
        int a = FastIO::readInt() - 1;
        int b = FastIO::readInt() - 1;
        int c = FastIO::readInt();
        if (a < 0 || b < 0 || c < 0 || c > VMAX) continue;
        int idx = (a * N + b) * stride + c;
        int v = Mp[idx] - 1;
        if (v < 0) v += MOD;
        Mp[idx] = v;
    }
    for (int i = 0; i < N; i++) {
        int idx = (i * N + i) * stride + 0;
        int v = Mp[idx] + 1;
        if (v >= MOD) v -= MOD;
        Mp[idx] = v;
    }
    /* X = I  (length 1) */
    Xp.assign((size_t)nn * stride, 0);
    for (int i = 0; i < N; i++) Xp[(i * N + i) * stride] = 1;

    if (pm > 1) {
        B0.assign((size_t)nn * stride, 0);
        B1.assign((size_t)nn * stride, 0);
        XH.assign((size_t)nn * stride, 0);
        TMP.assign((size_t)nn * stride, 0);
        int L = 1;
        while (L < pm) {
            buildRev(L << 1);
            prepareRoots(L << 1);
            step(L);
            L <<= 1;
        }
    }
    /* answer queries */
    char *obuf = (char *)malloc(1 << 22);
    int opos = 0;
    for (int q = 0; q < Q; q++) {
        int x = FastIO::readInt();
        int y = FastIO::readInt();
        int v = FastIO::readInt();
        int ans;
        if (x < 1 || y < 1 || v < 0 || v > VMAX) {
            ans = 0;
        } else {
            ans = Xp[((x - 1) * N + (y - 1)) * stride + v];
        }
        if (opos > (1 << 22) - 24) { fwrite(obuf, 1, opos, stdout); opos = 0; }
        if (ans == 0) {
            obuf[opos++] = '0';
            obuf[opos++] = '\n';
        } else {
            char tmp[12]; int len = 0;
            while (ans) { tmp[len++] = (char)('0' + ans % 10); ans /= 10; }
            while (len) obuf[opos++] = tmp[--len];
            obuf[opos++] = '\n';
        }
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    free(obuf);
    return 0;
}
