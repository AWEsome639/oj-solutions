#include <bits/stdc++.h>
using namespace std;
static const int MOD = 998244353, ROOT = 3;
int modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return (int)r;
}
void ntt(vector<int> &a, bool inv) {
    int n = (int)a.size();
    static vector<int> rev;
    static vector<int> roots{0, 1};
    if ((int)rev.size() != n) {
        int k = __builtin_ctz(n);
        rev.assign(n, 0);
        for (int i = 0; i < n; ++i) rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
    }
    if ((int)roots.size() < n) {
        int k = __builtin_ctz((int)roots.size());
        roots.resize(n);
        while ((1 << k) < n) {
            int e = modpow(ROOT, (MOD - 1) >> (k + 1));
            for (int i = 1 << (k - 1); i < (1 << k); ++i) {
                roots[2 * i] = roots[i];
                roots[2 * i + 1] = (long long)roots[i] * e % MOD;
            }
            ++k;
        }
    }
    for (int i = 0; i < n; ++i) if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; ++j) {
                int u = a[i + j];
                int v = (long long)a[i + j + len] * roots[len + j] % MOD;
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x; a[i + j + len] = y;
            }
        }
    }
    if (inv) {
        reverse(a.begin() + 1, a.end());
        int invn = modpow(n, MOD - 2);
        for (int &x : a) x = (long long)x * invn % MOD;
    }
}
int NTTSZ;
vector<int> convMod3(const vector<int> &a, const vector<int> &b) {
    if (a.empty() || b.empty()) return {};
    vector<int> fa(NTTSZ, 0), fb(NTTSZ, 0);
    for (size_t i = 0; i < a.size(); ++i) fa[i] = a[i];
    for (size_t i = 0; i < b.size(); ++i) fb[i] = b[i];
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < NTTSZ; ++i) fa[i] = (long long)fa[i] * fb[i] % MOD;
    ntt(fa, true);
    int need = (int)a.size() + (int)b.size() - 1;
    vector<int> res(need);
    for (int i = 0; i < need; ++i) res[i] = fa[i] % 3;
    return res;
}
struct Rep { vector<int> r0, r1, c0; };
Rep multiply(const Rep &A, const Rep &B, int n) {
    int Cmax = n - 3;
    const vector<int> &r0A = A.r0, &r1A = A.r1, &c0A = A.c0;
    const vector<int> &r0B = B.r0, &r1B = B.r1, &c0B = B.c0;
    vector<int> arrCA(n, 0), arrCB(n, 0);
    for (int d = 0; d <= n - 3; ++d) arrCA[d] = c0A[1 + d];
    for (int k = 2; k <= n - 1; ++k) arrCB[k] = c0B[k];
    vector<int> arrR(2 * Cmax + 1, 0);
    for (int t = 1; t <= Cmax; ++t) arrR[Cmax - t] = r1A[1 + t];
    vector<int> CBpos(Cmax + 1), revCBpos(Cmax + 1);
    for (int d = 0; d <= Cmax; ++d) CBpos[d] = c0B[1 + d];
    for (int s = 0; s <= Cmax; ++s) revCBpos[s] = CBpos[Cmax - s];
    vector<int> R1Bshift(Cmax + 1, 0);
    for (int t = 1; t <= Cmax; ++t) R1Bshift[t] = r1B[1 + t];
    vector<int> FA0(n, 0), FA1(n, 0);
    for (int k = 2; k <= n - 1; ++k) { FA0[k] = r0A[k]; FA1[k] = r1A[k]; }
    vector<int> C1 = convMod3(arrCA, arrCB);
    vector<int> C2 = convMod3(arrCB, arrR);
    vector<int> C3 = convMod3(FA0, revCBpos);
    vector<int> C4 = convMod3(FA0, R1Bshift);
    vector<int> C5 = convMod3(FA1, revCBpos);
    vector<int> C6 = convMod3(FA1, R1Bshift);
    Rep C; C.r0.assign(n, 0); C.r1.assign(n, 0); C.c0.assign(n, 0);
    long long d0 = 0, d1 = 0;
    for (int k = 0; k < n; ++k) {
        d0 += (long long)r0A[k] * c0B[k];
        d1 += (long long)r1A[k] * c0B[k];
    }
    C.c0[0] = (int)(d0 % 3);
    if (n > 1) C.c0[1] = (int)(d1 % 3);
    C.r0[0] = C.c0[0];
    if (n > 1) { C.r0[1] = C.c0[0]; C.r1[0] = C.c0[1]; C.r1[1] = C.c0[1]; }
    int boundaryB = (c0B[0] + c0B[1]) % 3;
    for (int i = 2; i <= n - 1; ++i) {
        long long v = (long long)c0A[i] * boundaryB;
        if (i < (int)C1.size()) v += C1[i];
        if (Cmax + i < (int)C2.size()) v += C2[Cmax + i];
        C.c0[i] = (int)(v % 3);
    }
    for (int j = 2; j <= n - 1; ++j) {
        int bb = (r0B[j] + r1B[j]) % 3;
        long long v0 = (long long)c0A[0] * bb;
        long long v1 = (long long)c0A[1] * bb;
        if (Cmax + j < (int)C3.size()) v0 += C3[Cmax + j];
        if (j < (int)C4.size()) v0 += C4[j];
        if (Cmax + j < (int)C5.size()) v1 += C5[Cmax + j];
        if (j < (int)C6.size()) v1 += C6[j];
        C.r0[j] = (int)(v0 % 3);
        C.r1[j] = (int)(v1 % 3);
    }
    return C;
}
vector<int> applyMat(const Rep &P, const vector<int> &x, int n) {
    int Cmax = n - 3;
    vector<int> y(n, 0);
    long long s0 = 0, s1 = 0;
    for (int j = 0; j < n; ++j) {
        s0 += (long long)P.r0[j] * x[j];
        s1 += (long long)P.r1[j] * x[j];
    }
    y[0] = (int)(s0 % 3);
    if (n > 1) y[1] = (int)(s1 % 3);
    vector<int> arrCA(n, 0), arrX(n, 0);
    for (int d = 0; d <= n - 3; ++d) arrCA[d] = P.c0[1 + d];
    for (int k = 2; k <= n - 1; ++k) arrX[k] = x[k];
    vector<int> arrR(2 * Cmax + 1, 0);
    for (int t = 1; t <= Cmax; ++t) arrR[Cmax - t] = P.r1[1 + t];
    vector<int> C1 = convMod3(arrCA, arrX);
    vector<int> C2 = convMod3(arrX, arrR);
    int sumx01 = (x[0] + x[1]) % 3;
    for (int i = 2; i <= n - 1; ++i) {
        long long v = (long long)P.c0[i] * sumx01;
        if (i < (int)C1.size()) v += C1[i];
        if (Cmax + i < (int)C2.size()) v += C2[Cmax + i];
        y[i] = (int)(v % 3);
    }
    return y;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    string s;
    cin >> s;
    static const char rev[3] = {'W','R','G'};
    vector<int> x(n);
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'W') x[i] = 0;
        else if (s[i] == 'R') x[i] = 1;
        else x[i] = 2;
    }
    if (n <= 5) {
        for (int step = 0; step < k; ++step) {
            for (int i = 0; i < n; ++i) {
                int j = (i + 1 == n ? 0 : i + 1);
                int c = (6 - x[i] - x[j]) % 3;
                x[i] = c; x[j] = c;
            }
        }
    } else {
        NTTSZ = 1;
        while (NTTSZ < 3 * n + 5) NTTSZ <<= 1;
        Rep P;
        P.r0.assign(n, 0); P.r1.assign(n, 0); P.c0.assign(n, 0);
        if ((n & 1) == 0) {
            for (int j = 0; j < n; ++j) {
                if (j == 1) P.r0[j] = 2;
                else if ((j & 1) == 0) P.r0[j] = 2;
                else P.r0[j] = 1;
            }
        } else {
            for (int j = 2; j < n; ++j) P.r0[j] = ((j & 1) == 0) ? 1 : 2;
        }
        P.r1[0] = 1; P.r1[1] = 1; P.r1[2] = 2;
        P.c0[0] = P.r0[0];
        P.c0[n - 1] = P.r0[0];
        for (int i = 1; i <= n - 2; ++i) P.c0[i] = (i & 1) ? 1 : 2;
        long long e = k;
        while (e > 0) {
            if (e & 1LL) x = applyMat(P, x, n);
            e >>= 1;
            if (e > 0) P = multiply(P, P, n);
        }
    }
    string out(n, 'W');
    for (int i = 0; i < n; ++i) out[i] = rev[x[i]];
    cout << out << '\n';
    return 0;
}
