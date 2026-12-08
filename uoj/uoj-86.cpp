// UOJ #86  mx的组合数
// p prime, count x in [l,r] with C(x,n) == a (mod p), for every a in [0,p-1],
// output mod 998244353.  p<=30000, n,l,r<=1e30.
//
// Model (written before code):
//   Lucas: C(x,n) = prod_i C(x_i,n_i) (mod p), x_i,n_i base-p digits.
//   Nonzero products live in F_p^*, a cyclic group of order L=p-1; with a
//   primitive root we map value -> exponent, so "multiply" becomes "add mod L"
//   (cyclic convolution), and the value 0 is an absorbing state.
//   Digit DP over the D base-p digits of max(r,n):
//     free suffix digits have distribution S[i] = f_i * S[i+1] (f_i = digit
//     histogram of C(d,n_i) over d in [0,p-1], * = multiplicative convolution),
//     at position i with digit d < X_i the branch contributes
//     prefix * g_i * S[i+1], where g_i = sum_{d<X_i} e_{C(d,n_i)}.
//   answer = C(r) - C(l-1) componentwise.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

typedef long long ll;
typedef __int128 i128;

static const int MOD = 998244353;   // output modulus, NTT friendly
static const int ROOT = 3;

// ---------------------------------------------------------------- modular io
static int pwmod(ll a, ll e) {      // a^e mod MOD
    ll r = 1;
    a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return (int)r;
}
static int pwsmall(ll a, ll e, int m) { // a^e mod m, m small prime
    ll r = 1 % m, aa = a % m;
    while (e > 0) { if (e & 1) r = r * aa % m; aa = aa * aa % m; e >>= 1; }
    return (int)r;
}

// ---------------------------------------------------------------------- NTT
static void ntt(std::vector<int>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = pwmod(ROOT, (MOD - 1) / len);
        if (inv) w = pwmod(w, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll cur = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = (int)(cur * a[i + j + len / 2] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x; a[i + j + len / 2] = y;
                cur = cur * w % MOD;
            }
        }
    }
    if (inv) {
        int ninv = pwmod(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * ninv % MOD);
    }
}

// ---------------------------------------------------------------- group data
static int P, L;                       // P = prime, L = P-1 = |F_p^*|
static std::vector<int> LG, EX;        // discrete log, power table
static std::vector<int> FACT, IFACT;   // factorials mod P
static std::unordered_map<int, std::vector<int> > ROWCACHE;

// multiplicative distribution over F_p: v[e] counts value EX[e], z counts 0
struct Dist {
    std::vector<int> v;   // size L
    int z;
};

static void distInit(Dist& d) { d.v.assign(L, 0); d.z = 0; }
static int distTotal(const Dist& d) {
    ll s = d.z;
    for (int i = 0; i < L; i++) s += d.v[i];
    return (int)(s % MOD);
}

// cyclic convolution of length L modulo MOD
static void cycConv(const std::vector<int>& a, const std::vector<int>& b, std::vector<int>& out) {
    int n = (int)a.size();
    if ((ll)n * n <= 4000000LL) {
        out.assign(n, 0);
        for (int i = 0; i < n; i++) {
            if (!a[i]) continue;
            for (int j = 0; j < n; j++) {
                if (!b[j]) continue;
                int k = i + j; if (k >= n) k -= n;
                out[k] = (int)((out[k] + (ll)a[i] * b[j]) % MOD);
            }
        }
        return;
    }
    int sz = 1;
    while (sz < 2 * n - 1) sz <<= 1;
    std::vector<int> fa(sz, 0), fb(sz, 0);
    for (int i = 0; i < n; i++) { fa[i] = a[i]; fb[i] = b[i]; }
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < sz; i++) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    out.assign(n, 0);
    for (int i = 0; i < 2 * n - 1; i++) {
        int k = i; if (k >= n) k -= n;
        out[k] = (int)((out[k] + fa[i]) % MOD);
    }
}

static Dist distMul(const Dist& a, const Dist& b) {
    Dist c; distInit(c);
    ll ta = distTotal(a), tb = distTotal(b);
    ll z = ((ll)a.z * tb + (ll)b.z * ta - (ll)a.z * b.z) % MOD;
    if (z < 0) z += MOD;
    c.z = (int)z;
    cycConv(a.v, b.v, c.v);
    return c;
}

// multiply distribution by the fixed residue val (0 <= val < P)
static Dist distMulFixed(int val, const Dist& d) {
    Dist c; distInit(c);
    if (val == 0) { c.z = distTotal(d); return c; }
    c.z = d.z;
    int sh = LG[val];
    for (int e = 0; e < L; e++) {
        if (!d.v[e]) continue;
        int t = e + sh; if (t >= L) t -= L;
        c.v[t] = (int)((c.v[t] + d.v[e]) % MOD);
    }
    return c;
}

static void distAdd(Dist& a, const Dist& b) {
    a.z = (int)((a.z + (ll)b.z) % MOD);
    for (int e = 0; e < L; e++) a.v[e] = (int)((a.v[e] + (ll)b.v[e]) % MOD);
}

// --------------------------------------------------------------- arithmetic
static void buildGroup() {
    L = P - 1;
    LG.assign(P, 0);
    EX.assign(L, 1);
    int g = 1;
    if (P > 2) {
        // primitive root: factor P-1
        int phi = P - 1, q = phi;
        std::vector<int> fac;
        for (int d = 2; (ll)d * d <= q; d++)
            if (q % d == 0) { fac.push_back(d); while (q % d == 0) q /= d; }
        if (q > 1) fac.push_back(q);
        bool found = false;
        for (int cand = 2; cand < P && !found; cand++) {
            bool ok = true;
            for (size_t i = 0; i < fac.size(); i++)
                if (pwsmall(cand, phi / fac[i], P) == 1) { ok = false; break; }
            if (ok) { g = cand; found = true; }
        }
        if (!found) abort();   // P is not prime -> outside constraints
    }
    int cur = 1;
    for (int e = 0; e < L; e++) { LG[cur] = e; EX[e] = cur; cur = (int)((ll)cur * g % P); }
    if (cur != 1) abort();     // order is not P-1 -> P not prime

    FACT.assign(P, 1); IFACT.assign(P, 1);
    for (int i = 1; i < P; i++) FACT[i] = (int)((ll)FACT[i - 1] * i % P);
    IFACT[P - 1] = pwsmall(FACT[P - 1], P - 2, P);
    for (int i = P - 1; i >= 1; i--) IFACT[i - 1] = (int)((ll)IFACT[i] * i % P);
}

// row[m][d] = C(d,m) mod P for d in [0,P-1]  (m < P)
static const std::vector<int>& getRow(int m) {
    std::unordered_map<int, std::vector<int> >::iterator it = ROWCACHE.find(m);
    if (it != ROWCACHE.end()) return it->second;
    std::vector<int> row(P);
    for (int d = 0; d < P; d++) {
        if (d < m) row[d] = 0;
        else row[d] = (int)((ll)FACT[d] * IFACT[m] % P * IFACT[d - m] % P);
    }
    return ROWCACHE[m] = row;
}

// ------------------------------------------------------------------- input
static i128 parse128(const std::string& s) {
    i128 v = 0;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c < '0' || c > '9') { fprintf(stderr, "bad token\n"); abort(); }
        v = v * 10 + (c - '0');
    }
    return v;
}
static int numDigits(i128 x, int p) {
    int d = 1;
    while (x >= p) { x /= p; d++; }
    return d;
}
static std::vector<int> toBase(i128 x, int p, int D) {
    std::vector<int> d(D, 0);
    for (int i = 0; i < D; i++) { d[i] = (int)(x % p); x /= p; }
    std::reverse(d.begin(), d.end());
    return d;
}

// ---------------------------------------------------------------------- DP
// count x in [0,X] by residue of C(x,n) mod P
static Dist countUpTo(const std::vector<int>& Xd, const std::vector<int>& nd,
                      const std::vector<Dist>& S) {
    int D = (int)Xd.size();
    Dist ans; distInit(ans);
    int pre = 1;                       // product of already fixed digits
    for (int i = 0; i < D; i++) {
        int b = Xd[i], m = nd[i];
        if (b > 0) {
            if (pre == 0) {
                // every branch member is residue 0
                ll cnt = (ll)b * pwmod(P % MOD, D - 1 - i) % MOD;
                ans.z = (int)((ans.z + cnt) % MOD);
            } else {
                const std::vector<int>& row = getRow(m);
                Dist g; distInit(g);
                for (int d = 0; d < b; d++) {
                    int a = row[d];
                    if (a == 0) g.z++;
                    else g.v[LG[a]]++;
                }
                if (g.z >= MOD) g.z -= MOD;
                Dist c = distMul(g, S[i + 1]);
                Dist c2 = distMulFixed(pre, c);
                distAdd(ans, c2);
            }
        }
        int a = getRow(m)[Xd[i]];          // C(X_i, n_i) mod P, m < P always
        pre = (int)((ll)pre * a % P);
    }
    if (pre == 0) ans.z = (int)((ans.z + 1) % MOD);            // x == X
    else ans.v[LG[pre]] = (int)((ans.v[LG[pre]] + 1) % MOD);
    return ans;
}

int main() {
    std::string tok[4];
    int ntok = 0;
    char buf[128];
    while (ntok < 4 && scanf("%127s", buf) == 1) tok[ntok++] = buf;
    if (ntok != 4) { fprintf(stderr, "need 4 integers\n"); abort(); }
    i128 pv = parse128(tok[0]), nv = parse128(tok[1]);
    i128 lv = parse128(tok[2]), rv = parse128(tok[3]);
    i128 LIM = 1;
    for (int i = 0; i < 30; i++) LIM *= 10;   // 1e30
    if (pv < 2 || pv > 30000) { fprintf(stderr, "p out of range\n"); abort(); }
    if (nv > LIM || lv > LIM || rv > LIM) { fprintf(stderr, "n/l/r out of range\n"); abort(); }
    if (lv > rv) { fprintf(stderr, "l > r\n"); abort(); }
    P = (int)pv;
    for (int d = 2; (ll)d * d <= P; d++) if (P % d == 0) { fprintf(stderr, "p not prime\n"); abort(); }
    buildGroup();

    int D = std::max(numDigits(rv, P), numDigits(nv, P));
    std::vector<int> Xd = toBase(rv, P, D);
    std::vector<int> nd = toBase(nv, P, D);

    // suffix distributions S[i] = distribution of digits i..D-1 when free
    std::vector<Dist> S(D + 1);
    distInit(S[D]); S[D].v[0] = 1;              // empty suffix = value 1
    for (int i = D - 1; i >= 0; i--) {
        const std::vector<int>& row = getRow(nd[i]);
        Dist f; distInit(f);
        for (int d = 0; d < P; d++) {
            int a = row[d];
            if (a == 0) f.z++;
            else f.v[LG[a]]++;
        }
        f.z %= MOD;
        for (int e = 0; e < L; e++) f.v[e] %= MOD;
        S[i] = distMul(f, S[i + 1]);
    }

    Dist resR = countUpTo(Xd, nd, S);
    Dist resL; distInit(resL);
    if (lv > 0) {
        std::vector<int> Xd2 = toBase(lv - 1, P, D);
        resL = countUpTo(Xd2, nd, S);
    }

    std::string out;
    out.reserve((size_t)P * 11);
    char line[16];
    for (int a = 0; a < P; a++) {
        int vr = (a == 0) ? resR.z : resR.v[LG[a]];
        int vl = (a == 0) ? resL.z : resL.v[LG[a]];
        int v = vr - vl;
        if (v < 0) v += MOD;
        int len = snprintf(line, sizeof line, "%d\n", v);
        out.append(line, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
