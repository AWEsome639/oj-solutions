#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <string>

// UOJ #182 【UR #12】a^-1 + b problem   —— 3rd pass (uoj-182c)
//
// ROOT CAUSE of the single WA test (submission 896462: AC=10, WA=1):
//   mpe_eval_rec() treated a leaf as "out[l] = f[0]" WITHOUT reducing f modulo
//   the leaf factor (t - u_l).  That is only valid when f has already been
//   reduced at the parent level -- i.e. when qn >= 2.  With qn == 1 the root
//   IS the leaf, so f is still the full P (deg n) and f[0] is the CONSTANT
//   term P[0] = (-1)^n * prod a_i, not P(u).  Same for P'.
//   qn == 1 happens whenever all non-affine prefixes share one distinct
//   u = -delta/gamma -- e.g. a test with a single inversion ("1 x" then "2"),
//   which is exactly one small hand-made test.  u == 0 masks the bug
//   (P(0) == P[0]), u != 0 does not.  =>  Wrong answer, no TLE, no RE.
//   FIX: always reduce at the leaf.  O(1) extra cost when qn >= 2 (f is
//   already of degree < 1 there), O(n) once when qn == 1.

// Model: after each operation, value of element i is M_k(a_i) where
//   M_k(x) = (alpha*x + beta) / (gamma*x + delta)  is the composition of all ops so far
//   (shift by s: (a,b,c,d)->(a+s*c, b+s*d, c, d); inversion: (a,b,c,d)->(c,d,a,b)).
// Answer = sum_i M_k(a_i).
//   gamma == 0 : S = (alpha*SumA + n*beta) / delta
//   gamma != 0 : r = delta/gamma, u = -r,
//                S = (1/gamma) * [ n*alpha + (beta - alpha*r) * sum_i 1/(a_i+r) ]
//                sum_i 1/(a_i+r) = -P'(u)/P(u),  P(t) = prod_i (t - a_i)
// So we need P and P' evaluated at the (at most m) points u_k: multipoint evaluation.
// Complexity: O(n log^2 n + (n+m) log^2 (n+m)).

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;
static const int LIM_N = 100000;
static const int LIM_M = 60000;

static inline int submod(int a, int b) { int s = a - b; if (s < 0) s += MOD; return s; }
static inline int mulmod(int a, int b) { return (int)((long long)a * b % MOD); }

static int power(long long b, long long e) {
    long long r = 1, x = b % MOD;
    while (e > 0) { if (e & 1) r = r * x % MOD; x = x * x % MOD; e >>= 1; }
    return (int)r;
}

// ---------------- NTT ----------------
static std::vector<int> ntt_rev;
static std::vector<int> ntt_roots;

static void ntt_prepare(int n) {
    static int rev_size = -1;
    if (rev_size != n) {
        ntt_rev.assign(n, 0);
        int lg = 0; while ((1 << lg) < n) lg++;
        for (int i = 1; i < n; i++) ntt_rev[i] = (ntt_rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
        rev_size = n;
    }
    if ((int)ntt_roots.size() < n) {
        size_t old = ntt_roots.size();
        if (old < 2) { ntt_roots.assign(2, 0); ntt_roots[1] = 1; old = 2; }
        int k = 0; while ((1 << k) < (int)old) k++;
        ntt_roots.resize(n, 0);
        while ((1 << k) < n) {
            int e = power(PRIMITIVE_ROOT, (MOD - 1) >> (k + 1));
            for (int i = 1 << (k - 1); i < (1 << k); i++) {
                ntt_roots[2 * i] = ntt_roots[i];
                ntt_roots[2 * i + 1] = mulmod(ntt_roots[i], e);
            }
            k++;
        }
    }
}

static void ntt(std::vector<int>& a, bool invert) {
    int n = (int)a.size();
    ntt_prepare(n);
    for (int i = 0; i < n; i++) { int j = ntt_rev[i]; if (i < j) std::swap(a[i], a[j]); }
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                int u = a[i + j];
                int v = mulmod(a[i + j + len], ntt_roots[len + j]);
                int s = u + v; if (s >= MOD) s -= MOD;
                int d = u - v; if (d < 0) d += MOD;
                a[i + j] = s; a[i + j + len] = d;
            }
        }
    }
    if (invert) {
        std::reverse(a.begin() + 1, a.end());
        int ninv = power(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = mulmod(a[i], ninv);
    }
}

// ---------------- polynomial ops ----------------
static std::vector<int> poly_mul(const std::vector<int>& a, const std::vector<int>& b) {
    int n = (int)a.size(), m = (int)b.size();
    if (n == 0 || m == 0) return std::vector<int>();
    if (std::min(n, m) <= 32) {
        std::vector<int> c(n + m - 1, 0);
        for (int i = 0; i < n; i++) {
            if (!a[i]) continue;
            long long ai = a[i];
            for (int j = 0; j < m; j++) {
                c[i + j] = (int)((c[i + j] + ai * b[j]) % MOD);
            }
        }
        return c;
    }
    int sz = n + m - 1, N = 1;
    while (N < sz) N <<= 1;
    std::vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(N); fb.resize(N);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < N; i++) fa[i] = mulmod(fa[i], fb[i]);
    ntt(fa, true);
    fa.resize(sz);
    return fa;
}

// inverse of a modulo x^n ; requires a[0] != 0
static std::vector<int> poly_inv(const std::vector<int>& a, int n) {
    std::vector<int> b(1, power(a[0], MOD - 2));
    int cur = 1;
    while (cur < n) {
        int nxt = std::min(cur * 2, n);
        std::vector<int> f(std::min((int)a.size(), nxt));
        for (int i = 0; i < (int)f.size(); i++) f[i] = a[i];
        std::vector<int> t = poly_mul(f, b);
        t.resize(nxt, 0);
        for (int i = 0; i < nxt; i++) t[i] = (t[i] ? MOD - t[i] : 0);
        t[0] = (t[0] + 2) % MOD;
        b = poly_mul(b, t);
        b.resize(nxt);
        cur = nxt;
    }
    return b;
}

// a mod b, b monic
static std::vector<int> poly_mod(const std::vector<int>& a, const std::vector<int>& b) {
    int n = (int)a.size(), m = (int)b.size();
    if (n < m) return a;
    if (m == 1) return std::vector<int>();
    int db = m - 1;
    if (db <= 64) {
        std::vector<int> r = a;
        for (int i = n - 1; i >= db; i--) {
            int c = r[i];
            if (!c) continue;
            int base = i - db;
            for (int j = 0; j <= db; j++) {
                r[base + j] = (int)((r[base + j] - (long long)c * b[j]) % MOD);
                if (r[base + j] < 0) r[base + j] += MOD;
            }
        }
        r.resize(db);
        while (!r.empty() && r.back() == 0) r.pop_back();
        return r;
    }
    int d = n - m + 1;
    std::vector<int> ar(d), br(m);
    for (int i = 0; i < d; i++) ar[i] = a[n - 1 - i];
    for (int i = 0; i < m; i++) br[i] = b[m - 1 - i];
    std::vector<int> bri = poly_inv(br, d);
    std::vector<int> qrev = poly_mul(ar, bri);
    qrev.resize(d);
    std::reverse(qrev.begin(), qrev.end());
    std::vector<int> prod = poly_mul(qrev, b);
    std::vector<int> r(db);
    int pl = (int)prod.size();
    for (int i = 0; i < db; i++) {
        int v = a[i] - (i < pl ? prod[i] : 0);
        if (v < 0) v += MOD;
        r[i] = v;
    }
    while (!r.empty() && r.back() == 0) r.pop_back();
    return r;
}

// product tree over linear factors (t - a[i]) for i in [l, r)
static std::vector<int> build_prod(const int* a, int l, int r) {
    if (r - l == 1) {
        std::vector<int> f(2);
        f[0] = (a[l] == 0 ? 0 : MOD - a[l]);
        f[1] = 1;
        return f;
    }
    int mid = (l + r) >> 1;
    std::vector<int> L = build_prod(a, l, mid);
    std::vector<int> R = build_prod(a, mid, r);
    return poly_mul(L, R);
}

// ---------------- multipoint evaluation ----------------
static std::vector<std::vector<int> > mpe_tree;
static std::vector<int> mpe_pts;

static void mpe_build(int node, int l, int r) {
    if (r - l == 1) {
        std::vector<int> f(2);
        f[0] = (mpe_pts[l] == 0 ? 0 : MOD - mpe_pts[l]);
        f[1] = 1;
        mpe_tree[node].swap(f);
        return;
    }
    int mid = (l + r) >> 1;
    mpe_build(node << 1, l, mid);
    mpe_build(node << 1 | 1, mid, r);
    std::vector<int> f = poly_mul(mpe_tree[node << 1], mpe_tree[node << 1 | 1]);
    mpe_tree[node].swap(f);
}

static void mpe_eval_rec(std::vector<int> f, int node, int l, int r, int* out) {
    if (r - l == 1) {
        // Reduce modulo the leaf factor (t - u_l) FIRST: when qn == 1 the root
        // is this very leaf and f is still the unreduced P.
        std::vector<int> g = poly_mod(f, mpe_tree[node]);
        out[l] = g.empty() ? 0 : g[0];
        return;
    }
    int mid = (l + r) >> 1;
    std::vector<int> fl = poly_mod(f, mpe_tree[node << 1]);
    mpe_eval_rec(std::move(fl), node << 1, l, mid, out);
    std::vector<int> fr = poly_mod(f, mpe_tree[node << 1 | 1]);
    mpe_eval_rec(std::move(fr), node << 1 | 1, mid, r, out);
}

// ---------------- fast IO ----------------
static char* in_buf;
static size_t in_pos, in_len;
static inline int read_int() {
    while (in_pos < in_len && (in_buf[in_pos] < '0' || in_buf[in_pos] > '9')) in_pos++;
    if (in_pos >= in_len) { return -1; }
    int x = 0;
    while (in_pos < in_len && in_buf[in_pos] >= '0' && in_buf[in_pos] <= '9') {
        x = x * 10 + (in_buf[in_pos] - '0');
        in_pos++;
    }
    return x;
}

int main() {
    // ---- read all input ----
    size_t cap = 1 << 22, len = 0;
    char* buf = (char*)malloc(cap);
    if (!buf) return 1;
    for (;;) {
        if (len + (1 << 20) > cap) { cap <<= 1; char* nb = (char*)realloc(buf, cap); if (!nb) { free(buf); return 1; } buf = nb; }
        size_t got = fread(buf + len, 1, 1 << 20, stdin);
        len += got;
        if (got < (1 << 20)) break;
    }
    in_buf = buf; in_pos = 0; in_len = len;

    int n = read_int();
    int m = read_int();
    if (n < 1 || n > LIM_N || m < 1 || m > LIM_M) { fprintf(stderr, "limit exceeded: n=%d m=%d\n", n, m); abort(); }

    std::vector<int> a(n);
    long long sumA = 0;
    for (int i = 0; i < n; i++) {
        a[i] = read_int();
        if (a[i] < 0 || a[i] >= MOD) { fprintf(stderr, "value out of range\n"); abort(); }
        sumA += a[i];
    }
    sumA %= MOD;

    std::vector<int> opT(m), opX(m);
    for (int k = 0; k < m; k++) {
        opT[k] = read_int();
        if (opT[k] == 1) {
            opX[k] = read_int();
            if (opX[k] < 0 || opX[k] >= MOD) { fprintf(stderr, "x out of range\n"); abort(); }
        } else if (opT[k] == 2) {
            opX[k] = 0;
        } else {
            fprintf(stderr, "bad op type %d\n", opT[k]); abort();
        }
    }
    free(buf);

    // ---- pass 1: trajectory, collect query points ----
    // for each op k: mode[k] = 0 -> affine answer already known; 1 -> needs P'(u)/P(u)
    std::vector<int> mode(m, 0), qA(m, 0), qB(m, 0), qG(m, 0), qR(m, 0), qU(m, 0);
    std::vector<long long> affineAns(m, 0);
    std::vector<int> pts;
    pts.reserve(m);
    int al = 1, be = 0, ga = 0, de = 1; // M(x) = (al*x+be)/(ga*x+de), initial identity
    for (int k = 0; k < m; k++) {
        if (opT[k] == 1) {
            al = (int)((al + (long long)opX[k] * ga) % MOD);
            be = (int)((be + (long long)opX[k] * de) % MOD);
        } else {
            std::swap(al, ga);
            std::swap(be, de);
        }
        if (ga == 0) {
            mode[k] = 0;
            // S = (al*sumA + n*be) / de
            long long num = ((long long)al * sumA + (long long)n % MOD * be) % MOD;
            affineAns[k] = num * power(de, MOD - 2) % MOD;
        } else {
            mode[k] = 1;
            int r = mulmod(de, power(ga, MOD - 2));
            int u = (r == 0 ? 0 : MOD - r);
            qA[k] = al; qB[k] = be; qG[k] = ga; qR[k] = r; qU[k] = u;
            pts.push_back(u);
        }
    }

    // ---- dedupe query points ----
    std::vector<int> sorted = pts;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    int qn = (int)sorted.size();

    std::vector<int> valP(qn, 0), valD(qn, 0);
    if (qn > 0) {
        // ---- build P(t) = prod (t - a_i) ----
        std::vector<int> P = build_prod(a.data(), 0, n);
        P.resize(n + 1, 0);
        // ---- P'(t) ----
        std::vector<int> D(n, 0);
        for (int i = 1; i <= n; i++) D[i - 1] = (int)((long long)P[i] * i % MOD);

        mpe_pts = sorted;
        mpe_tree.assign(4 * qn + 4, std::vector<int>());
        mpe_build(1, 0, qn);
        mpe_eval_rec(P, 1, 0, qn, valP.data());
        mpe_eval_rec(D, 1, 0, qn, valD.data());
        mpe_tree.clear();
        mpe_tree.shrink_to_fit();
        mpe_pts.clear();
    }

    // ---- pass 2: answers ----
    std::vector<int> res(m, 0);
    for (int k = 0; k < m; k++) {
        if (mode[k] == 0) { res[k] = (int)affineAns[k]; continue; }
        int u = qU[k];
        int idx = (int)(std::lower_bound(sorted.begin(), sorted.end(), u) - sorted.begin());
        int Pu = valP[idx], Du = valD[idx];
        if (Pu == 0) { fprintf(stderr, "pole hit (degenerate data) at op %d\n", k); abort(); }
        int ratio = mulmod(Du, power(Pu, MOD - 2));      // P'(u)/P(u)
        // S = 1/ga * [ n*al - (be - al*r) * ratio ]
        int inner = (int)(((long long)n % MOD * qA[k]) % MOD);
        int coef = submod(qB[k], mulmod(qA[k], qR[k]));  // be - al*r
        int term = mulmod(coef, ratio);
        int S = mulmod(submod(inner, term), power(qG[k], MOD - 2));
        res[k] = S;
    }
    // ---- output ----
    size_t ocap = (size_t)m * 12 + 16;
    char* obuf = (char*)malloc(ocap);
    size_t olen = 0;
    for (int k = 0; k < m; k++) {
        int v = res[k];
        char tmp[16]; int tl = 0;
        if (v == 0) tmp[tl++] = '0';
        while (v > 0) { tmp[tl++] = (char)('0' + v % 10); v /= 10; }
        while (tl > 0) obuf[olen++] = tmp[--tl];
        obuf[olen++] = '\n';
    }
    fwrite(obuf, 1, olen, stdout);
    free(obuf);
    return 0;
}
