#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

/*
 * bzoj-P2396  Magic Matrix
 *
 * Several test cases until EOF (at most 5). Each case: N (<=1000), then three
 * N*N integer matrices A, B, C (every entry is 0..999). Decide whether A*B = C;
 * print "Yes" or "No" per case on its own line.
 *
 * Algorithm: random projection. Let p = 1000000007 (prime).
 *   The entries of A*B satisfy (A*B)_ij <= N*999*999 <= 1000*998001 = 9.98e8 < p,
 *   and the entries of C are < 1000, hence for D = A*B - C every |D_ij| < p.
 *   Therefore D is the zero matrix iff D is zero modulo p.
 *   Pick a random vector v in [0,p)^N; compare A*(B*v) with C*v (mod p).
 *   If D != 0, D*v = 0 (mod p) with probability <= 1/p (take a row of D and its
 *   last nonzero coefficient; the other coordinates of v are free).
 *   Two independent trials => false-positive probability <= 1e-18.
 *
 * All dot products fit in int64: 1000 terms of (<1000)*(<1e9+7) <= 1e15 < 9.2e18.
 */

static const ll MOD = 1000000007LL;

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool rdInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return true;
}

int main() {
    mt19937_64 rng((unsigned long long)chrono::steady_clock::now().time_since_epoch().count());
    vector<int> A, B, C;
    vector<ll> v, bv, av, cv;
    int n;
    while (rdInt(n)) {
        if (n <= 0) break;                       // tolerate a possible 0 terminator
        size_t sz = (size_t)n * n;
        A.resize(sz); B.resize(sz); C.resize(sz);
        v.resize(n); bv.resize(n); av.resize(n); cv.resize(n);
        for (size_t i = 0; i < sz; i++) rdInt(A[i]);
        for (size_t i = 0; i < sz; i++) rdInt(B[i]);
        for (size_t i = 0; i < sz; i++) rdInt(C[i]);

        bool equal = true;
        for (int trial = 0; trial < 2 && equal; trial++) {
            for (int j = 0; j < n; j++) v[j] = (ll)(rng() % (unsigned long long)MOD);

            for (int i = 0; i < n; i++) {
                ll s = 0;
                const int *row = &B[(size_t)i * n];
                for (int j = 0; j < n; j++) s += (ll)row[j] * v[j];
                bv[i] = s % MOD;
            }
            for (int i = 0; i < n; i++) {
                ll s = 0;
                const int *row = &A[(size_t)i * n];
                for (int j = 0; j < n; j++) s += (ll)row[j] * bv[j];
                av[i] = s % MOD;
            }
            for (int i = 0; i < n; i++) {
                ll s = 0;
                const int *row = &C[(size_t)i * n];
                for (int j = 0; j < n; j++) s += (ll)row[j] * v[j];
                cv[i] = s % MOD;
            }
            for (int i = 0; i < n; i++) if (av[i] != cv[i]) { equal = false; break; }
        }
        fputs(equal ? "Yes\n" : "No\n", stdout);
    }
    return 0;
}
