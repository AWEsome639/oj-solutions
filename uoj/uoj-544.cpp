// UOJ #544 【统一省选2020】作业题
// 求 sum over spanning trees T of (sum of w_e in T) * gcd(w_e in T), mod 998244353.
// n <= 30, m <= n(n-1)/2, w <= 152501.  Standard IO (no grader header in attachment).
//
// gcd(x_1..x_k) = sum_{d | gcd} phi(d)  =>  answer = sum_d phi(d) * e1(d),
// where e1(d) = sum over spanning trees T of the subgraph of edges with d|w of (sum of w_e in T).
// Kirchhoff: det(reduced Laplacian with edge weight (1 + x*w_e)) = sum_T prod_{e in T}(1+x*w_e)
//            = tau(d) + x*e1(d) + O(x^2),
// so e1(d) = coefficient of x^1 = det(A) * tr(A^{-1} B), A = reduced Laplacian(all weights 1),
// B = reduced Laplacian(weights w).  If det(A) == 0 (mod p) fall back to interpolation at n points.

#include <cstdio>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <utility>
#include <vector>
#include <algorithm>

typedef long long i64;
static const i64 P = 998244353;

static i64 pw(i64 a, i64 e) {
    i64 r = 1;
    a %= P;
    while (e > 0) {
        if (e & 1) r = r * a % P;
        a = a * a % P;
        e >>= 1;
    }
    return r;
}
static i64 inv(i64 a) { return pw(a, P - 2); }

/* ---------------- DSU ---------------- */
struct Dsu {
    std::vector<int> f;
    void init(int n) { f.resize(n); for (int i = 0; i < n; ++i) f[i] = i; }
    int find(int x) { while (f[x] != x) { f[x] = f[f[x]]; x = f[x]; } return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        f[a] = b;
        return true;
    }
};

/* ---------------- modular determinant ---------------- */
static i64 detMod(std::vector<std::vector<i64> > m, int n) {
    i64 det = 1;
    for (int c = 0; c < n; ++c) {
        int piv = -1;
        for (int r = c; r < n; ++r) if (m[r][c] != 0) { piv = r; break; }
        if (piv < 0) return 0;
        if (piv != c) { std::swap(m[piv], m[c]); det = (P - det) % P; }
        det = det * m[c][c] % P;
        i64 iv = inv(m[c][c]);
        for (int r = c + 1; r < n; ++r) {
            if (m[r][c] == 0) continue;
            i64 f = m[r][c] * iv % P;
            for (int k = c; k < n; ++k) {
                m[r][k] = (m[r][k] - f * m[c][k]) % P;
                if (m[r][k] < 0) m[r][k] += P;
            }
        }
    }
    return det;
}

/* det(A) and tr(A^{-1} B); requires det(A) != 0 (checked by caller). */
static i64 detTrace(std::vector<std::vector<i64> > a, std::vector<std::vector<i64> > b, int n) {
    i64 det = 1;
    for (int c = 0; c < n; ++c) {
        int piv = -1;
        for (int r = c; r < n; ++r) if (a[r][c] != 0) { piv = r; break; }
        if (piv < 0) return 0; /* not reached: caller guarantees non-singular */
        if (piv != c) {
            std::swap(a[piv], a[c]);
            std::swap(b[piv], b[c]);
            det = (P - det) % P;
        }
        det = det * a[c][c] % P;
        i64 iv = inv(a[c][c]);
        for (int k = 0; k < n; ++k) { a[c][k] = a[c][k] * iv % P; b[c][k] = b[c][k] * iv % P; }
        for (int r = 0; r < n; ++r) {
            if (r == c || a[r][c] == 0) continue;
            i64 f = a[r][c];
            for (int k = 0; k < n; ++k) {
                a[r][k] = (a[r][k] - f * a[c][k]) % P;
                if (a[r][k] < 0) a[r][k] += P;
                b[r][k] = (b[r][k] - f * b[c][k]) % P;
                if (b[r][k] < 0) b[r][k] += P;
            }
        }
    }
    i64 tr = 0;
    for (int i = 0; i < n; ++i) tr = (tr + b[i][i]) % P;
    return det * tr % P;
}

/* coefficient of x^1 of det(A + x*B), by interpolation at x = 0..n (degree <= n). */
static i64 coefX1ByInterp(const std::vector<std::vector<i64> > &a,
                          const std::vector<std::vector<i64> > &b, int n) {
    /* Lagrange basis on nodes 0..n: coeff of x^1 of l_j(x) = (prod_{k!=j}(x-k)) / (prod_{k!=j}(j-k)) */
    std::vector<i64> w(n + 1, 1);
    std::vector<std::vector<i64> > cpoly(n + 1);   /* poly for each node, coefficient of x^1 */
    for (int j = 0; j <= n; ++j) {
        std::vector<i64> poly(1, 1);
        for (int k = 0; k <= n; ++k) {
            if (k == j) continue;
            std::vector<i64> np(poly.size() + 1, 0);
            for (size_t t = 0; t < poly.size(); ++t) {
                np[t + 1] = (np[t + 1] + poly[t]) % P;
                np[t] = (np[t] - (i64)k % P * poly[t]) % P;
                if (np[t] < 0) np[t] += P;
            }
            poly = np;
        }
        i64 den = 1;
        for (int k = 0; k <= n; ++k) if (k != j) {
            den = den * (((j - k) % P + P) % P) % P;
        }
        i64 iden = inv(den);
        cpoly[j] = poly;
        /* scale by 1/den */
        for (size_t t = 0; t < cpoly[j].size(); ++t) cpoly[j][t] = cpoly[j][t] * iden % P;
    }
    i64 res = 0;
    for (int j = 0; j <= n; ++j) {
        std::vector<std::vector<i64> > m(n, std::vector<i64>(n, 0));
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c) {
                i64 v = (a[r][c] + (i64)j * b[r][c]) % P;
                if (v < 0) v += P;
                m[r][c] = v;
            }
        i64 d = detMod(m, n);
        res = (res + d * cpoly[j][1] % P) % P;
    }
    return res;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<int> eu(m), ev(m), ew(m);
    int maxW = 0;
    for (int i = 0; i < m; ++i) {
        if (scanf("%d %d %d", &eu[i], &ev[i], &ew[i]) != 3) return 0;
        --eu[i]; --ev[i];
        if (ew[i] > maxW) maxW = ew[i];
    }
    if (n <= 1) { printf("0\n"); return 0; }

    /* Euler phi sieve up to maxW */
    std::vector<int> phi(maxW + 1);
    for (int i = 0; i <= maxW; ++i) phi[i] = i;
    for (int i = 2; i <= maxW; ++i)
        if (phi[i] == i)
            for (int j = i; j <= maxW; j += i) phi[j] -= phi[j] / i;

    /* bucket edges by weight */
    std::vector<std::vector<int> > byW(maxW + 1);
    for (int i = 0; i < m; ++i) byW[ew[i]].push_back(i);

    const int sz = n - 1;
    std::vector<int> es;
    Dsu dsu;
    i64 ans = 0;
    long long nD = 0, nConn = 0, nFallback = 0;

    for (int d = 1; d <= maxW; ++d) {
        es.clear();
        for (int k = d; k <= maxW; k += d)
            for (size_t t = 0; t < byW[k].size(); ++t) es.push_back(byW[k][t]);
        if ((int)es.size() < sz) continue;
        dsu.init(n);
        int comp = n;
        for (size_t t = 0; t < es.size(); ++t) {
            int e = es[t];
            if (dsu.unite(eu[e], ev[e])) --comp;
        }
        if (comp != 1) continue;
        ++nD;

        std::vector<std::vector<i64> > A(sz, std::vector<i64>(sz, 0)), B(sz, std::vector<i64>(sz, 0));
        for (size_t t = 0; t < es.size(); ++t) {
            int e = es[t];
            i64 w = ew[e] % P;
            int u = eu[e], v = ev[e];
            if (u < sz) { A[u][u] = (A[u][u] + 1) % P; B[u][u] = (B[u][u] + w) % P; }
            if (v < sz) { A[v][v] = (A[v][v] + 1) % P; B[v][v] = (B[v][v] + w) % P; }
            if (u < sz && v < sz) {
                A[u][v] = (A[u][v] - 1 + P) % P; A[v][u] = (A[v][u] - 1 + P) % P;
                B[u][v] = (B[u][v] - w + P) % P; B[v][u] = (B[v][u] - w + P) % P;
            }
        }
        i64 det = detMod(A, sz);
        i64 e1;
        if (det != 0) {
            e1 = detTrace(A, B, sz);
            ++nConn;
        } else {
            e1 = coefX1ByInterp(A, B, sz); /* tau == 0 mod p: interpolation is pivot-free */
            ++nFallback;
        }
        ans = (ans + (i64)phi[d] * e1) % P;
    }
    ans %= P;
    if (ans < 0) ans += P;
    printf("%lld\n", (long long)ans);

#ifdef TRACE
    fprintf(stderr, "[trace] d-with-enough-edges=%lld det_nonzero=%lld fallback=%lld\n",
            nD, nConn, nFallback);
#endif
    return 0;
}
