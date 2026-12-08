// LOJ 552 (LibreOJ Round #8) MIN&MAX I
// ---------------------------------------------------------------------------
// Task: random n-permutation p, graph G(p) on positions, edge u<v iff one of
// the four "u (or v) is the running extreme between them" conditions holds.
// Print E[#triangles] mod 998244353, n < 998244353.
//
// Formula used:  E(n) = 2*(n+1) - 4*H_n   (mod MOD),  H_n = 1 + 1/2 + ... + 1/n
//
// Derivation of the summation step (position based):
//   Fix i<j<k with k-i = m >= 2.  Over the uniform random permutation the
//   event "i,j,k is a triangle" only depends on the relative order pattern of
//   the m+1 values on [i,k]; summing the four edge conditions gives
//       s(m) := E[#triangles of span m] / (n-m) = 4/(m(m+1)),
//   hence E(n) = sum_{m=2}^{n-1} (n-m)*4/(m(m+1)).  With 1/(m(m+1))=1/m-1/(m+1)
//   the sum telescopes:
//       sum_{m=2}^{n-1} (n-m)/(m(m+1)) = (n+1)/2 - H_n,
//   so E(n) = 2(n+1) - 4*H_n.  Both the per-span law s(m)=4/(m(m+1)) and the
//   closed form were re-checked here by exhaustive enumeration of all n!
//   permutations in exact rational arithmetic for n <= 8 (every span matched),
//   and against the official samples n=3 -> 665496236, n=91 -> 116578319.
//
// Why the previous submission (score 90/100, TLE, submitted twice) failed:
//   every subtask but the last one ("n arbitrary") passed, i.e. the formula was
//   right and only the cost of H_n was wrong: it summed 1/i one by one, up to
//   m = (MOD-1)/2 ~ 5e8 terms.  This version computes H_n mod p in
//   O(sqrt(n) log n) (NTT multipoint evaluation), so no subtask can TLE.
//
// Fast harmonic number:
//   * sum_{i=1}^{p-1} 1/i = 0 (p prime > 3), and 1/(p-j) = -1/j, therefore
//         H_n = H_{p-1-n},
//     so we only need m = min(n, p-1-n) <= (p-1)/2.
//   * split [1,m] into q blocks of length B (B ~ sqrt(m)); the inner sum
//         sum_{t=1..B} 1/(j*B+t) = P'(jB) / P(jB),  P(x) = prod_{t=1..B}(x+t)
//     so it is enough to evaluate the two polynomials P and P' at the q points
//     j*B, which is done with a subproduct tree + remainder tree over NTT.
//   * all block arguments are <= m < p, so every denominator is invertible.
//   * the r = m mod B trailing terms are summed directly (r < B).
//
// Self test hooks (never used by the judge):
//   loj552 --slow       force the O(m) harmonic sum (cross-check at big m)
//   loj552 --harm m     print H_m mod p (production path: mirror + fast)
//   loj552 --harmnorm m print H_m mod p with the plain O(m) sum (reference)
//   loj552 --harmfast m print H_m mod p forcing the fast routine at any m
// ---------------------------------------------------------------------------
#ifndef HORNER_CUT
#define HORNER_CUT 48
#endif
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MOD = 998244353;   /* prime, primitive root 3 */
static int g_forceFast = 0;         /* self test only: ignore the direct-sum cutoff */
static const int ROOT = 3;

static int pw(int b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = (int)((ll)b * b % MOD); e >>= 1; }
    return (int)r;
}

/* ------------------------------- NTT ------------------------------------ */
static vector<vector<int> > g_rev;   /* cached bit reversal tables */
static void ntt(vector<int>& a, bool inv) {
    int n = (int)a.size();
    if (n == 1) return;
    int lg = 0; while ((1 << lg) < n) lg++;
    if ((int)g_rev.size() <= lg) g_rev.resize(lg + 1);
    if ((int)g_rev[lg].size() != n) {
        vector<int> rev((size_t)n);
        for (int i = 0; i < n; i++) {
            int r = 0;
            for (int b = 0; b < lg; b++) if (i >> b & 1) r |= 1 << (lg - 1 - b);
            rev[(size_t)i] = r;
        }
        g_rev[lg] = rev;
    }
    const vector<int>& rev = g_rev[lg];
    for (int i = 0; i < n; i++) if (i < rev[(size_t)i]) swap(a[i], a[rev[(size_t)i]]);
    for (int len = 2; len <= n; len <<= 1) {
        int w = pw(ROOT, (MOD - 1) / len);
        if (inv) w = pw(w, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            ll cur = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(cur * a[i + j + half] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x; a[i + j + half] = y;
                cur = cur * w % MOD;
            }
        }
    }
    if (inv) {
        int ni = pw(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * ni % MOD);
    }
}

static vector<int> mul(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return vector<int>();
    int n = (int)a.size(), m = (int)b.size();
    if (min(n, m) <= 32) {
        vector<int> c((size_t)n + m - 1, 0);
        for (int i = 0; i < n; i++) {
            if (!a[i]) continue;
            ll ai = a[i];
            for (int j = 0; j < m; j++)
                c[i + j] = (int)((c[i + j] + ai * b[j]) % MOD);
        }
        return c;
    }
    int sz = 1; while (sz < n + m - 1) sz <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(sz); fb.resize(sz);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < sz; i++) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize((size_t)n + m - 1);
    return fa;
}

/* inverse of a mod x^n, a[0] != 0 */
static vector<int> polyInv(const vector<int>& a, int n) {
    vector<int> r(1, pw(a[0], MOD - 2));
    int len = 1;
    while (len < n) {
        len <<= 1;
        vector<int> f(a.begin(), a.begin() + min((int)a.size(), len));
        vector<int> fr = mul(f, r);
        fr.resize(len);
        for (int i = 0; i < len; i++) fr[i] = fr[i] ? MOD - fr[i] : 0;
        fr[0] += 2; if (fr[0] >= MOD) fr[0] -= MOD;
        r = mul(r, fr);
        r.resize(len);
    }
    r.resize(n);
    return r;
}

/* remainder with the reversed-modulus inverse already known */
static vector<int> polyModFast(const vector<int>& a, const vector<int>& b,
                               const vector<int>& ib) {
    int n = (int)a.size(), m = (int)b.size();
    if (n < m) return a;
    int k = n - m + 1;
    vector<int> ra(a.rbegin(), a.rbegin() + k);
    vector<int> ibk(ib.begin(), ib.begin() + k);
    vector<int> q = mul(ra, ibk);
    q.resize(k);
    reverse(q.begin(), q.end());
    vector<int> bq = mul(b, q);
    vector<int> r(m - 1, 0);
    for (int i = 0; i < m - 1; i++) {
        int sub = (i < (int)bq.size()) ? bq[i] : 0;
        int x = a[i] - sub; if (x < 0) x += MOD;
        r[i] = x;
    }
    while (!r.empty() && r.back() == 0) r.pop_back();
    return r;
}

/* ------------------ subproduct tree / multipoint evaluation -------------- */
struct MPE {
    int q;
    vector<vector<int> > t;
    vector<vector<int> > ti;   /* inverse of reversed monic modulus */
    void build(int node, int l, int r, const vector<int>& pts) {
        if (r - l == 1) {
            t[node].clear();
            int c = pts[l] ? MOD - pts[l] : 0;
            t[node].push_back(c);
            t[node].push_back(1);
            return;
        }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, pts);
        build(node << 1 | 1, mid, r, pts);
        t[node] = mul(t[node << 1], t[node << 1 | 1]);
        if (r - l > HORNER_CUT) {
            vector<int> rb(t[node].rbegin(), t[node].rend());
            ti[node] = polyInv(rb, (int)rb.size());
        }
    }
    void init(const vector<int>& pts) {
        q = (int)pts.size();
        if (q == 0) return;
        t.assign((size_t)4 * q, vector<int>());
        ti.assign((size_t)4 * q, vector<int>());
        build(1, 0, q, pts);
    }
    void ev(int node, int l, int r, const vector<int>& f, const vector<int>& pts,
            vector<int>& out) {
        if (r - l <= HORNER_CUT) {                    /* direct Horner, cheaper than NTT here */
            int top = (int)f.size() - 1;
            for (int i = l; i < r; i++) {
                ll x = pts[i], acc = 0;
                for (int d = top; d >= 0; d--) acc = (acc * x + f[(size_t)d]) % MOD;
                out[i] = (int)acc;
            }
            return;
        }
        vector<int> rem = polyModFast(f, t[node], ti[node]);
        int mid = (l + r) >> 1;
        ev(node << 1, l, mid, rem, pts, out);
        ev(node << 1 | 1, mid, r, rem, pts, out);
    }
    vector<int> evaluate(const vector<int>& f, const vector<int>& pts) {
        vector<int> out(q, 0);
        if (q == 0) return out;
        ev(1, 0, q, f, pts, out);
        return out;
    }
};

/* prod_{t=l..r} (x + t) */
static vector<int> buildProd(int l, int r) {
    vector<int> res(2);
    if (l == r) { res[0] = l % MOD; res[1] = 1; return res; }
    int mid = l + (r - l) / 2;
    vector<int> a = buildProd(l, mid);
    vector<int> b = buildProd(mid + 1, r);
    return mul(a, b);
}

/* ---------------------------- harmonic sums ----------------------------- */
/* batch inversion of v (all entries nonzero), returns inverses */
static vector<int> batchInv(const vector<int>& v) {
    int n = (int)v.size();
    vector<int> pre(n + 1, 1), inv(n, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = (int)((ll)pre[i] * v[i] % MOD);
    int cur = pw(pre[n], MOD - 2);
    for (int i = n - 1; i >= 0; i--) {
        inv[i] = (int)((ll)cur * pre[i] % MOD);
        cur = (int)((ll)cur * v[i] % MOD);
    }
    return inv;
}

/* H_m mod MOD, O(m), chunked batch inversion (memory O(chunk)).
   Requires 1 <= m < MOD: every term must be a nonzero residue. */
static int harmDirect(ll m) {
    if (m <= 0) return 0;
    const ll CH = 1 << 20;
    ll s = 0;
    for (ll lo = 1; lo <= m; lo += CH) {
        ll hi = min(m, lo + CH - 1);
        int len = (int)(hi - lo + 1);
        vector<int> v((size_t)len), inv((size_t)len, 0), pre((size_t)len + 1, 1);
        for (int i = 0; i < len; i++) v[(size_t)i] = (int)((lo + i) % MOD);
        for (int i = 0; i < len; i++) pre[(size_t)i + 1] = (int)((ll)pre[(size_t)i] * v[(size_t)i] % MOD);
        int cur = pw(pre[(size_t)len], MOD - 2);
        for (int i = len - 1; i >= 0; i--) {
            inv[(size_t)i] = (int)((ll)cur * pre[(size_t)i] % MOD);
            cur = (int)((ll)cur * v[(size_t)i] % MOD);
        }
        for (int i = 0; i < len; i++) { s += inv[(size_t)i]; if (s >= (ll)MOD * 1024) s %= MOD; }
        s %= MOD;
    }
    return (int)(s % MOD);
}

/* H_m mod MOD, O(sqrt(m) log), 0 < m < MOD */
static int harmFast(ll m) {
    if (m <= 0) return 0;
    if (!g_forceFast && m <= 3000000) return harmDirect(m);
    ll B = (ll)sqrtl((long double)m);
    while (B > 0 && B * B > m) B--;
    while ((B + 1) * (B + 1) <= m) B++;
    if (B < 2) B = 2;
    ll q = m / B, r = m - B * q;
    vector<int> P = buildProd(1, (int)B);          /* degree B */
    vector<int> Pd(P.size() > 1 ? P.size() - 1 : 0, 0);
    for (size_t i = 1; i < P.size(); i++)
        Pd[i - 1] = (int)((ll)P[i] * (ll)i % MOD);
    vector<int> pts((size_t)q);
    for (ll j = 0; j < q; j++) pts[(size_t)j] = (int)(j % MOD * (B % MOD) % MOD);
    MPE tree;
    tree.init(pts);
    vector<int> vP = tree.evaluate(P, pts);
    vector<int> vD = tree.evaluate(Pd, pts);
    vector<int> invP = batchInv(vP);
    ll s = 0;
    for (ll j = 0; j < q; j++) {
        s += (ll)vD[(size_t)j] * invP[(size_t)j] % MOD;
        if (s >= (ll)MOD * 1024) s %= MOD;
    }
    s %= MOD;
    if (r > 0) {
        vector<int> tv((size_t)r);
        for (ll i = 0; i < r; i++) tv[(size_t)i] = (int)((B * q + i + 1) % MOD);
        vector<int> tiv = batchInv(tv);
        for (ll i = 0; i < r; i++) s += tiv[(size_t)i];
        s %= MOD;
    }
    return (int)(s % MOD);
}

/* H_n mod MOD for 1 <= n < MOD */
static int harmonic(ll n) {
    if (n <= 0) return 0;
    if (n >= MOD - 1) return 0;                 /* H_{p-1} = 0 */
    ll m = n;
    ll mirror = MOD - 1 - n;                    /* H_n = H_{mirror} */
    if (mirror < m) m = mirror;
    return harmFast(m);
}

int main(int argc, char** argv) {
    if (argc >= 3 && strcmp(argv[1], "--harm") == 0) {
        printf("%d\n", harmonic(atoll(argv[2])));
        return 0;
    }
    if (argc >= 3 && strcmp(argv[1], "--harmfast") == 0) {
        g_forceFast = 1;
        printf("%d\n", harmFast(atoll(argv[2])));
        return 0;
    }
    if (argc >= 3 && strcmp(argv[1], "--harmnorm") == 0) {
        printf("%d\n", harmDirect(atoll(argv[2])));
        return 0;
    }
    bool slow = (argc >= 2 && strcmp(argv[1], "--slow") == 0);
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    ll H;
    if (slow) {
        H = (n > (MOD - 1) / 2) ? harmDirect(MOD - 1 - n) : harmDirect(n);
    }
    else H = harmonic(n);
    ll ans = ((2 * ((n + 1) % MOD) - 4 * H) % MOD + MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
