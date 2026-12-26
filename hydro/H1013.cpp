#include <bits/stdc++.h>
using namespace std;
static const int MOD = 998244353;
static const int G = 3;

static inline int modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

static vector<int> twF, twI;

static void prepareTwiddles(int N) {
    twF.assign(N, 0);
    twI.assign(N, 0);
    int off = 0;
    for (int len = N; len >= 2; len >>= 1) {
        int half = len >> 1;
        int base = modpow(G, (MOD - 1) / len);
        twF[off] = 1;
        for (int j = 1; j < half; j++) twF[off + j] = (long long)twF[off + j - 1] * base % MOD;
        off += half;
    }
    off = 0;
    for (int len = 2; len <= N; len <<= 1) {
        int half = len >> 1;
        int base = modpow(G, (MOD - 1) - (MOD - 1) / len);
        twI[off] = 1;
        for (int j = 1; j < half; j++) twI[off + j] = (long long)twI[off + j - 1] * base % MOD;
        off += half;
    }
}

static void nttForward(int* a, int N) {
    int off = 0;
    for (int len = N; len >= 2; len >>= 1) {
        int half = len >> 1;
        const int* tw = &twF[off];
        for (int i = 0; i < N; i += len) {
            int* p = a + i;
            int* q = p + half;
            for (int j = 0; j < half; j++) {
                int u = p[j], v = q[j];
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                p[j] = x;
                q[j] = (int)((long long)y * tw[j] % MOD);
            }
        }
        off += half;
    }
}

static void nttInverse(int* a, int N) {
    int off = 0;
    for (int len = 2; len <= N; len <<= 1) {
        int half = len >> 1;
        const int* tw = &twI[off];
        for (int i = 0; i < N; i += len) {
            int* p = a + i;
            int* q = p + half;
            for (int j = 0; j < half; j++) {
                int u = p[j];
                int v = (int)((long long)q[j] * tw[j] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                p[j] = x;
                q[j] = y;
            }
        }
        off += half;
    }
    int invN = modpow(N, MOD - 2);
    for (int i = 0; i < N; i++) a[i] = (int)((long long)a[i] * invN % MOD);
}

int main() {
    int n, c, m;
    if (scanf("%d %d %d", &n, &c, &m) != 3) return 0;
    vector<int> A(n);
    for (int i = 0; i < n; i++) scanf("%d", &A[i]);
    string out;
    char buf[16];
    if (c == 0) {
        long long sum = 0;
        for (int i = 0; i < n; i++) sum += A[i];
        sum %= MOD;
        for (int k = 0; k < m; k++) {
            int val = (k == 0) ? (int)sum : A[0];
            int len = snprintf(buf, sizeof(buf), "%d%c", val, k + 1 == m ? '\n' : ' ');
            out.append(buf, len);
        }
        fwrite(out.data(), 1, out.size(), stdout);
        return 0;
    }
    if (c == 1) {
        long long sum = 0;
        for (int i = 0; i < n; i++) sum += A[i];
        sum %= MOD;
        for (int k = 0; k < m; k++) {
            int len = snprintf(buf, sizeof(buf), "%d%c", (int)sum, k + 1 == m ? '\n' : ' ');
            out.append(buf, len);
        }
        fwrite(out.data(), 1, out.size(), stdout);
        return 0;
    }
    int invc = modpow(c, MOD - 2);
    int lenH = n + m - 1;
    int N = 1;
    while (N < lenH) N <<= 1;
    prepareTwiddles(N);
    vector<int> fa(N, 0), fb(N, 0);
    // R[degA - i] = A[i] * c^{-C(i,2)}
    int degA = n - 1;
    int p = 1, invPow = 1;
    for (int i = 0; i < n; i++) {
        fa[degA - i] = (int)((long long)A[i] * p % MOD);
        p = (int)((long long)p * invPow % MOD);
        invPow = (int)((long long)invPow * invc % MOD);
    }
    // H[j] = c^{C(j,2)}, j=0..n+m-2
    int h = 1, powC = 1;
    for (int j = 0; j < lenH; j++) {
        fb[j] = h;
        h = (int)((long long)h * powC % MOD);
        powC = (int)((long long)powC * c % MOD);
    }
    nttForward(fa.data(), N);
    nttForward(fb.data(), N);
    for (int i = 0; i < N; i++) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    nttInverse(fa.data(), N);
    // multiply by c^{-C(k,2)}
    int q = 1, qPow = 1;
    for (int k = 0; k < m; k++) {
        int val = (int)((long long)fa[degA + k] * q % MOD);
        int len = snprintf(buf, sizeof(buf), "%d%c", val, k + 1 == m ? '\n' : ' ');
        out.append(buf, len);
        q = (int)((long long)q * qPow % MOD);
        qPow = (int)((long long)qPow * invc % MOD);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
