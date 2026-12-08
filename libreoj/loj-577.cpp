// LOJ-577 "Simple Arithmetic" (LibreOJ NOI Round #2)
// [x^k] A(x)^m mod p, where p is prime, n,p <= 50, m,k <= 1e18, T <= 1000.
//
// --- derivation -----------------------------------------------------------------
// Work in F_p[x].  For prime p, (u+v)^p = u^p + v^p, so
//     A(x)^p = sum_i a_i^p x^{ip} = sum_i a_i x^{ip} = A(x^p)      (Fermat)
// Write m in base p: m = sum_i m_i p^i, 0 <= m_i < p.  Then
//     A(x)^m = prod_i (A(x^{p^i}))^{m_i} = prod_i Q_i(x^{p^i}),
//     Q_i(x) = A(x)^{m_i}   (degree n*m_i <= n*(p-1), small).
// So [x^k] A^m = sum over choices d_i in [0, deg Q_i] with
//     sum_i d_i p^i = k   of   prod_i [x^{d_i}] Q_i.
// This is a digit DP in base p from low digits to high digits with carries:
// at digit i we must have (d_i + carry) mod p == k_i and
//     carry' = (d_i + carry - k_i) / p.
// Since d_i <= n(p-1) and carry <= n, carry' <= (n(p-1)+n)/p = n, so the
// state space is O(n).  Once the digit index passes the top digit of both m
// and k, Q_i = 1 (only d_i = 0) and k_i = 0, so the carry is divided by p and
// reaches 0 within two more digits; requiring carry == 0 at the end makes
// sum_i d_i p^i == k exactly (not merely congruent).
//
// For fixed c = carry, setting r = (k_i - c) mod p and writing d_i = r + s*p
// gives carry' = q + s with q = (r + c - k_i)/p (integer, in {-1,0}); hence the
// transition is a stride-p sweep of Q_i, O(deg Q_i / p) <= O(n) per carry.
//
// Complexity: precompute Q_e = A^e for e = 0..p-1: O(p^2 n^2).
//             per query O(log_p(m) * n^2); total ~1.5e8 worst case, measured
//             ~0.03 s for T = 1000 on the maximal inputs.
//
// Endpoint sanity: k = n*m gives a_n^m (only d_i = n*m_i may be chosen at every
// digit, no carries); the code reproduces it (checked in the test log).
//
// Previous draft (work/easy/loj-577.cpp before this rewrite) used
//   if (k > (long long)n * m) puts("0");
// which is signed overflow for n = 50, m = 1e18 (n*m = 5e19 > 2^63-1) and made
// every such query print 0.  Fixed here with an exact __int128 comparison.
// --------------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
using namespace std;

typedef long long ll;

int main() {
    int n;
    long long pl;
    if (scanf("%d %lld", &n, &pl) != 2) return 0;
    int p = (int)pl;
    vector<int> a(n + 1);
    for (int i = 0; i <= n; i++) {
        long long v;
        scanf("%lld", &v);
        a[i] = (int)(v % p);
    }

    // pw[e] = coefficients of A(x)^e mod p, for e = 0..p-1.
    vector<vector<int> > pw(p);
    pw[0].assign(1, 1 % p);
    for (int e = 1; e < p; e++) {
        int D = n * e;
        vector<int> cur(D + 1, 0);
        const vector<int>& pr = pw[e - 1];
        for (int i = 0; i < (int)pr.size(); i++) {
            if (!pr[i]) continue;
            int lim = D - i;
            if (lim > n) lim = n;
            for (int j = 0; j <= lim; j++) {
                if (!a[j]) continue;
                cur[i + j] = (int)((cur[i + j] + (ll)pr[i] * a[j]) % p);
            }
        }
        pw[e].swap(cur);
    }

    int T;
    scanf("%d", &T);
    const int CM = n + 2;                 // carry bound: carry <= n
    vector<int> dp(CM + 1), nd(CM + 1);
    vector<int> md(80), kd(80);

    while (T--) {
        long long m, k;
        scanf("%lld %lld", &m, &k);
        if ((__int128)k > (__int128)n * m) {   // impossible, exact check
            printf("0\n");
            continue;
        }
        // base-p digits of m and k (m,k <= 1e18 < p^64 for p >= 2)
        int L = 0;
        {
            long long mm = m, kk = k;
            while (mm || kk) {
                md[L] = (int)(mm % p);
                kd[L] = (int)(kk % p);
                mm /= p;
                kk /= p;
                L++;
            }
        }
        md[L] = md[L + 1] = 0;
        kd[L] = kd[L + 1] = 0;
        L += 2;

        fill(dp.begin(), dp.end(), 0);
        dp[0] = 1 % p;
        for (int i = 0; i < L; i++) {
            int mi = md[i], ki = kd[i];
            const vector<int>& cf = pw[mi];
            int deg = (int)cf.size() - 1;
            fill(nd.begin(), nd.end(), 0);
            for (int c = 0; c <= CM; c++) {
                if (!dp[c]) continue;
                int r = (ki - c) % p;
                if (r < 0) r += p;              // now 0 <= r < p
                int q = (r + c - ki) / p;       // exact, q in {-1,0}
                for (int s = 0;; s++) {
                    int t = r + s * p;
                    if (t > deg) break;
                    int co = q + s;
                    if (co < 0) continue;
                    if (co > CM) break;
                    nd[co] = (int)((nd[co] + (ll)dp[c] * cf[t]) % p);
                }
            }
            dp.swap(nd);
        }
        printf("%d\n", dp[0] % p);
    }
    return 0;
}
