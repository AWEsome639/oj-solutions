#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;
typedef unsigned __int128 u128;
typedef __int128 i128;
typedef long long ll;

static inline u64 mulhi64(u64 a, u64 b) {
    return (u64)(((u128)a * b) >> 64);
}

static inline int ctz64(u64 x) {
    int c = 0;
    while (((x >> c) & 1ULL) == 0) c++;
    return c;
}

static u64 gcd64(u64 a, u64 b) {
    if (a == 0) return b;
    if (b == 0) return a;
    int sa = ctz64(a), sb = ctz64(b);
    a >>= sa; b >>= sb;
    while (a != b) {
        if (a > b) { a -= b; a >>= ctz64(a); }
        else { b -= a; b >>= ctz64(b); }
    }
    return a << (sa < sb ? sa : sb);
}

struct Mont {
    u64 m, inv, r2, one;
    Mont() : m(1), inv(0), r2(0), one(0) {}
    void init(u64 mod) {
        m = mod;
        u64 x = 1;
        for (int i = 0; i < 6; i++) x *= 2 - m * x;
        inv = (u64)(0 - x);
        u64 R = (u64)((((u128)1) << 64) % m);
        r2 = (u64)(((u128)R * R) % m);
        one = redc((u128)r2);
    }
    inline u64 redc(u128 t) const {
        u64 q = (u64)t * inv;
        u64 u = (u64)((t + (u128)q * m) >> 64);
        return u >= m ? u - m : u;
    }
    inline u64 mul(u64 a, u64 b) const {
        return redc((u128)a * b);
    }
    inline u64 to_mont(u64 x) const {
        return redc((u128)(x % m) * r2);
    }
    inline u64 from_mont(u64 x) const {
        return redc((u128)x);
    }
    inline u64 add(u64 a, u64 b) const {
        u64 s = a + b;
        return s >= m ? s - m : s;
    }
    inline u64 pow_mont(u64 base, u64 e) const {
        u64 b = to_mont(base % m);
        u64 r = one;
        while (e) {
            if (e & 1) r = mul(r, b);
            b = mul(b, b);
            e >>= 1;
        }
        return r;
    }
    inline u64 pow_u64(u64 base, u64 e) const {
        return from_mont(pow_mont(base, e));
    }
};

static bool is_prime(u64 n) {
    if (n < 2) return false;
    static const u64 smallp[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (int i = 0; i < 12; i++) {
        if (n % smallp[i] == 0) return n == smallp[i];
    }
    if (n < 41ULL * 41ULL) return true;
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    Mont mm;
    mm.init(n);
    u64 negone = mm.m - mm.one;
    for (int i = 0; i < 12; i++) {
        u64 a = smallp[i] % n;
        u64 x = mm.pow_mont(a, d);
        if (x == mm.one || x == negone) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mm.mul(x, x);
            if (x == negone) { composite = false; break; }
            if (x == mm.one) break;
        }
        if (composite) return false;
    }
    return true;
}

static mt19937_64 rng64(0x123456789abcdefULL);

static u64 pollard_rho(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    Mont mm;
    mm.init(n);
    while (true) {
        u64 c = rng64() % (n - 1) + 1;
        u64 x0 = rng64() % (n - 2) + 2;
        u64 cM = mm.to_mont(c);
        u64 x = mm.to_mont(x0);
        u64 y = x;
        u64 d = 1;
        while (d == 1) {
            u64 xx = mm.mul(x, x); x = mm.add(xx, cM);
            u64 yy = mm.mul(y, y); yy = mm.add(yy, cM);
            u64 yyy = mm.mul(yy, yy); y = mm.add(yyy, cM);
            u64 diff = x > y ? x - y : y - x;
            d = gcd64(diff, n);
        }
        if (d != n) return d;
    }
}

static void factor_rec(u64 n, vector<u64>& out) {
    if (n == 1) return;
    if (is_prime(n)) { out.push_back(n); return; }
    u64 d = pollard_rho(n);
    factor_rec(d, out);
    factor_rec(n / d, out);
}

static vector<u64> distinct_prime_factors(u64 n) {
    vector<u64> f;
    factor_rec(n, f);
    sort(f.begin(), f.end());
    f.erase(unique(f.begin(), f.end()), f.end());
    return f;
}

static u64 primitive_root(u64 p, const vector<u64>& pf) {
    u64 m = p - 1;
    Mont mm;
    mm.init(p);
    for (u64 g = 2; ; g++) {
        bool ok = true;
        for (size_t i = 0; i < pf.size(); i++) {
            if (mm.pow_mont(g, m / pf[i]) == mm.one) { ok = false; break; }
        }
        if (ok) return g;
    }
}

static void extgcd_signed(ll a, ll b, ll& g, ll& x, ll& y) {
    ll old_r = a, r = b;
    ll old_s = 1, s = 0;
    ll old_t = 0, t = 1;
    while (r != 0) {
        ll q = old_r / r;
        ll nr = old_r - q * r; old_r = r; r = nr;
        ll ns = old_s - q * s; old_s = s; s = ns;
        ll nt = old_t - q * t; old_t = t; t = nt;
    }
    g = old_r;
    x = old_s;
    y = old_t;
}

static inline u64 mod_i128(i128 x, u64 m) {
    x %= (i128)m;
    if (x < 0) x += (i128)m;
    return (u64)x;
}

static inline u64 mod_ll(ll x, u64 m) {
    ll mm = (ll)m;
    ll r = x % mm;
    if (r < 0) r += mm;
    return (u64)r;
}

static inline u64 inv_mod_u64(u64 a, u64 m) {
    ll g, x, y;
    extgcd_signed((ll)a, (ll)m, g, x, y);
    return mod_ll(x, m);
}

#ifndef MAXF
#define MAXF 700
#endif
static vector<u64> primes_list;

struct Barrett {
    u64 m;
    u128 mu;
    void init(u64 mod) {
        m = mod;
        mu = (~(u128)0) / m;
    }
    inline u64 red(u128 t) const {
        u64 t0 = (u64)t, t1 = (u64)(t >> 64);
        u64 m0 = (u64)mu, m1 = (u64)(mu >> 64);
        u128 p0 = (u128)t0 * m0;
        u128 S = (u128)t1 * m0 + (u128)t0 * m1;
        u64 Slo = (u64)S, Shi = (u64)(S >> 64);
        u64 p0hi = (u64)(p0 >> 64);
        u64 carry = (Slo > ~0ULL - p0hi) ? 1 : 0;
        u64 q = (u64)((u128)t1 * m1 + Shi + carry);
        u128 r = t - (u128)q * m;
        if (r >= m) r -= m;
        if (r >= m) r -= m;
        return (u64)r;
    }
    inline u64 mul(u64 a, u64 b) const {
        return red((u128)a * b);
    }
};

struct IndexCalc {
    u64 p, m;
    Mont mod;
    Barrett bm;
    int nf;
    u64 g, g_mont;
    vector<u64> fb;
    vector<u64> inv64;
    vector<u64> powtab;
    u64 step_tab[256];
    int V;
    vector<vector<u64> > mat;
    vector<int> pos;

    void init(u64 p_) {
        p = p_;
        m = p - 1;
        mod.init(p);
        bm.init(m);
        vector<u64> pf = distinct_prime_factors(m);
        g = primitive_root(p, pf);
        g_mont = mod.to_mont(g);
        double lp = log((long double)p);
        double np = exp(sqrt(lp * log(lp) / 2.0));
        nf = 0;
        while (nf < (int)primes_list.size() && nf < MAXF && (long double)primes_list[nf] <= np) nf++;
        if (nf < 1) nf = 1;
        fb.assign(primes_list.begin(), primes_list.begin() + nf);
        inv64.resize(nf);
        for (int i = 0; i < nf; i++) {
            u64 q = fb[i];
            inv64[i] = (u64)(~0ULL / q) + 1;
        }
        powtab.assign(8 * 256, mod.one);
        u64 unit = g_mont;
        for (int c = 0; c < 8; c++) {
            u64 val = mod.one;
            for (int d = 0; d < 256; d++) {
                powtab[c * 256 + d] = val;
                val = mod.mul(val, unit);
            }
            for (int t = 0; t < 8; t++) unit = mod.mul(unit, unit);
        }
        step_tab[0] = mod.one;
        for (int d = 1; d < 256; d++) step_tab[d] = mod.mul(step_tab[d - 1], g_mont);
        V = nf + 1;
        mat.clear();
        pos.clear();
    }

    inline u64 pow_from_table(u64 k) const {
        u64 z = mod.one;
        for (int c = 0; c < 8; c++) {
            unsigned d = (unsigned)(k & 255);
            if (d) z = mod.mul(z, powtab[c * 256 + d]);
            k >>= 8;
        }
        return z;
    }

    inline void normalize_row(vector<u64>& row, int pv) {
        if (pv >= nf) return;
        u64 a = row[pv];
        if (a != 1 && gcd64(a, m) == 1) {
            u64 inva = inv_mod_u64(a, m);
            for (int j = pv; j <= V; j++) row[j] = bm.mul(inva, row[j]);
        }
    }

    void add_eq(vector<u64>& v) {
        int pv = 0;
        while (pv < V && v[pv] == 0) pv++;
        if (pv == V) return;
        for (size_t ii = 0; ii < mat.size(); ii++) {
            if (pv != pos[ii]) {
                if (pv < pos[ii]) {
                    swap(pv, pos[ii]);
                    swap(mat[ii], v);
                }
            } else {
                u64 a = mat[ii][pv];
                u64 b = v[pv];
                if (a == 1) {
                    u64 coef = (m - b) % m;
                    v[pv] = 0;
                    for (int j = pv + 1; j <= V; j++) {
                        v[j] = bm.red((u128)v[j] + (u128)coef * mat[ii][j]);
                    }
                    while (pv < V && v[pv] == 0) pv++;
                    if (pv == V) return;
                } else if (gcd64(a, m) == 1) {
                    u64 inva = inv_mod_u64(a, m);
                    u64 factor = bm.mul(b, inva);
                    u64 coef = (m - factor) % m;
                    v[pv] = 0;
                    for (int j = pv + 1; j <= V; j++) {
                        v[j] = bm.red((u128)v[j] + (u128)coef * mat[ii][j]);
                    }
                    while (pv < V && v[pv] == 0) pv++;
                    if (pv == V) return;
                } else {
                    ll gg; ll ca, cb;
                    extgcd_signed((ll)a, (ll)b, gg, ca, cb);
                    u64 ug = (u64)gg;
                    u64 A1 = mod_ll(ca, m);
                    u64 B1 = mod_ll(cb, m);
                    u64 c1 = (m - (b / ug) % m) % m;
                    u64 d1 = (a / ug) % m;
                    for (int j = pv; j <= V; j++) {
                        u64 oldR = mat[ii][j], oldV = v[j];
                        mat[ii][j] = bm.red((u128)A1 * oldR + (u128)B1 * oldV);
                        v[j] = bm.red((u128)c1 * oldR + (u128)d1 * oldV);
                    }
                    normalize_row(mat[ii], pv);
                    while (pv < V && v[pv] == 0) pv++;
                    if (pv == V) return;
                }
            }
        }
        normalize_row(v, pv);
        pos.push_back(pv);
        mat.push_back(v);
    }

    void cleanup() {
        if (mat.empty()) return;
        int last = (int)mat.size() - 1;
        if (pos[last] != nf) return;
        u64 Lc = mat[last][nf];
        u64 rhsL = mat[last][V];
        bool bad = false;
        for (int i = 0; i < last; i++) {
            u64 x = mat[i][nf];
            if (x == 0) continue;
            u64 gd = gcd64(x, Lc);
            u64 cmod = (m - (Lc / gd) % m) % m;
            u64 dmod = (x / gd) % m;
            for (int j = 0; j < nf; j++) {
                mat[i][j] = bm.mul(cmod, mat[i][j]);
            }
            mat[i][nf] = 0;
            mat[i][V] = bm.red((u128)cmod * mat[i][V] + (u128)dmod * rhsL);
            int pv = pos[i];
            if (pv < nf) {
                u64 a = mat[i][pv];
                if (a != 1 && gcd64(a, m) == 1) {
                    u64 inva = inv_mod_u64(a, m);
                    for (int j = pv; j < nf; j++) mat[i][j] = bm.mul(inva, mat[i][j]);
                    mat[i][V] = bm.mul(inva, mat[i][V]);
                }
                if (mat[i][pv] == 0) bad = true;
            }
        }
        mat.pop_back();
        pos.pop_back();
        if (bad) {
            vector<vector<u64> > old = mat;
            mat.clear(); pos.clear();
            for (size_t i = 0; i < old.size(); i++) add_eq(old[i]);
        }
    }

    u64 solve_log(u64 b) {
        cleanup();
        u64 bM = mod.to_mont(b);
        vector<u64> v(V + 1);
        u64 k = rng64() % m;
        u64 valm = mod.mul(pow_from_table(k), bM);
        while (true) {
            u64 val = mod.from_mont(valm);
            u64 vtmp = val;
            int idx[64], ex[64], nt = 0;
            if ((vtmp & 1ULL) == 0) {
                int ls = ctz64(vtmp);
                vtmp >>= ls;
                idx[nt] = 0; ex[nt] = ls; nt++;
            }
            if (vtmp > 1) {
                int i = 1;
                for (; i + 4 <= nf; i += 4) {
                    u64 q0 = fb[i], q1 = fb[i+1], q2 = fb[i+2], q3 = fb[i+3];
                    u64 h0 = mulhi64(vtmp, inv64[i]);
                    u64 h1 = mulhi64(vtmp, inv64[i+1]);
                    u64 h2 = mulhi64(vtmp, inv64[i+2]);
                    u64 h3 = mulhi64(vtmp, inv64[i+3]);
                    if (vtmp == h0 * q0) {
                        int c = 0;
                        do { vtmp /= q0; c++; h0 = mulhi64(vtmp, inv64[i]); } while (vtmp == h0 * q0);
                        idx[nt] = i; ex[nt] = c; nt++;
                        if (vtmp == 1) break;
                        h1 = mulhi64(vtmp, inv64[i+1]);
                        h2 = mulhi64(vtmp, inv64[i+2]);
                        h3 = mulhi64(vtmp, inv64[i+3]);
                    }
                    if (vtmp == h1 * q1) {
                        int c = 0;
                        do { vtmp /= q1; c++; h1 = mulhi64(vtmp, inv64[i+1]); } while (vtmp == h1 * q1);
                        idx[nt] = i+1; ex[nt] = c; nt++;
                        if (vtmp == 1) break;
                        h2 = mulhi64(vtmp, inv64[i+2]);
                        h3 = mulhi64(vtmp, inv64[i+3]);
                    }
                    if (vtmp == h2 * q2) {
                        int c = 0;
                        do { vtmp /= q2; c++; h2 = mulhi64(vtmp, inv64[i+2]); } while (vtmp == h2 * q2);
                        idx[nt] = i+2; ex[nt] = c; nt++;
                        if (vtmp == 1) break;
                        h3 = mulhi64(vtmp, inv64[i+3]);
                    }
                    if (vtmp == h3 * q3) {
                        int c = 0;
                        do { vtmp /= q3; c++; h3 = mulhi64(vtmp, inv64[i+3]); } while (vtmp == h3 * q3);
                        idx[nt] = i+3; ex[nt] = c; nt++;
                        if (vtmp == 1) break;
                    }
                }
                if (vtmp > 1) {
                    for (; i < nf; i++) {
                        u64 q = fb[i];
                        u64 hi = mulhi64(vtmp, inv64[i]);
                        if (vtmp == hi * q) {
                            int c = 0;
                            do { vtmp /= q; c++; hi = mulhi64(vtmp, inv64[i]); } while (vtmp == hi * q);
                            idx[nt] = i; ex[nt] = c; nt++;
                            if (vtmp == 1) break;
                        }
                    }
                }
            }
            if (vtmp == 1) {
                fill(v.begin(), v.end(), 0ULL);
                for (int t = 0; t < nt; t++) v[idx[t]] = (u64)ex[t];
                v[nf] = m - 1;
                v[V] = k;
                add_eq(v);
                if (!pos.empty() && pos.back() == nf) {
                    u64 c = mat.back()[nf];
                    if (gcd64(c, m) == 1) {
                        u64 invc = inv_mod_u64(c, m);
                        u64 rhs = mat.back()[V];
                        return bm.mul(rhs, invc);
                    }
                }
            }
            unsigned d = (unsigned)(rng64() & 255ULL);
            if (d == 0) d = 1;
            valm = mod.mul(valm, step_tab[d]);
            k += (u64)d;
            if (k >= m) k -= m;
        }
    }
};

static void build_primes() {
    const int LIM = 30000;
    vector<bool> comp(LIM + 1, false);
    for (int i = 2; i <= LIM; i++) {
        if (!comp[i]) {
            primes_list.push_back((u64)i);
            if ((long long)i * i <= LIM)
                for (int j = i * i; j <= LIM; j += i) comp[j] = true;
        }
    }
}

// solve la * x = lb (mod m), return min nonnegative or -1
static ll solve_congruence(u64 la, u64 lb, u64 m) {
    u64 d = gcd64(la, m);
    if (d == 0) return -1;
    if (lb % d != 0) return -1;
    u64 m1 = m / d;
    if (m1 == 1) return 0;
    u64 la1 = la / d;
    u64 lb1 = lb / d;
    u64 inv = inv_mod_u64(la1 % m1, m1);
    return (ll)(((u128)(lb1 % m1) * inv) % m1);
}

int main() {
    int T;
    ll pin;
    if (scanf("%d %lld", &T, &pin) != 2) return 0;
    u64 p = (u64)pin;
    vector<u64> qa(T), qb(T);
    for (int i = 0; i < T; i++) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        qa[i] = (u64)a % p;
        qb[i] = (u64)b % p;
    }
    build_primes();
    // small p: direct log table
    if (p <= 1000000ULL) {
        if (p == 2) {
            for (int i = 0; i < T; i++) {
                u64 a = qa[i], b = qb[i];
                if (b == 1) { printf("0\n"); continue; }
                if (a == 0) {
                    if (b == 0) printf("1\n"); else printf("-1\n");
                } else printf("-1\n");
            }
            return 0;
        }
        vector<u64> pf = distinct_prime_factors(p - 1);
        u64 g = primitive_root(p, pf);
        vector<int> lg((size_t)p, -1);
        u64 cur = 1;
        for (u64 x = 0; x < p - 1; x++) {
            lg[(size_t)cur] = (int)x;
            cur = (u64)(((u128)cur * g) % p);
        }
        for (int i = 0; i < T; i++) {
            u64 a = qa[i], b = qb[i];
            if (a == 0) {
                if (b == 1) printf("0\n");
                else if (b == 0) printf("1\n");
                else printf("-1\n");
                continue;
            }
            if (b == 0) { printf("-1\n"); continue; }
            if (b == 1) { printf("0\n"); continue; }
            if (a == 1) { printf("-1\n"); continue; }
            u64 la = (u64)lg[(size_t)a], lb = (u64)lg[(size_t)b];
            printf("%lld\n", solve_congruence(la, lb, p - 1));
        }
        return 0;
    }
    // medium p: BSGS on primitive root
    if (p <= 100000000ULL) {
        vector<u64> pf = distinct_prime_factors(p - 1);
        u64 g = primitive_root(p, pf);
        Mont mm;
        mm.init(p);
        u64 gM = mm.to_mont(g);
        u64 m = p - 1;
        u64 M = (u64)sqrt((long double)m);
        while (M * M < m) M++;
        while (M > 1 && (M - 1) * (M - 1) >= m) M--;
        int H = 1, logH = 0;
        while (H < 2 * (int)M) { H <<= 1; logH++; }
        vector<u64> keys(H, 0);
        vector<int> vals(H, -1);
        u64 cur = mm.one;
        for (u64 j = 0; j < M; j++) {
            u64 key = cur;
            u64 h = (key * 0x9E3779B97F4A7C15ULL) >> (64 - logH);
            while (keys[(size_t)h] != 0) h = (h + 1) & (u64)(H - 1);
            keys[(size_t)h] = key;
            vals[(size_t)h] = (int)j;
            cur = mm.mul(cur, gM);
        }
        u64 e = M % m;
        u64 invstep = mm.pow_mont(g, e ? m - e : 0);
        // log_g(x)
        auto log_g = [&](u64 x) -> u64 {
            u64 cur = mm.to_mont(x);
            for (u64 i = 0; i <= M; i++) {
                u64 key = cur;
                u64 h = (key * 0x9E3779B97F4A7C15ULL) >> (64 - logH);
                while (keys[(size_t)h] != 0) {
                    if (keys[(size_t)h] == key) {
                        return ((u64)i * M + (u64)vals[(size_t)h]) % m;
                    }
                    h = (h + 1) & (u64)(H - 1);
                }
                cur = mm.mul(cur, invstep);
            }
            return 0;
        };
        for (int i = 0; i < T; i++) {
            u64 a = qa[i], b = qb[i];
            if (a == 0) {
                if (b == 1) printf("0\n");
                else if (b == 0) printf("1\n");
                else printf("-1\n");
                continue;
            }
            if (b == 0) { printf("-1\n"); continue; }
            if (b == 1) { printf("0\n"); continue; }
            if (a == 1) { printf("-1\n"); continue; }
            u64 la = log_g(a), lb = log_g(b);
            printf("%lld\n", solve_congruence(la, lb, m));
        }
        return 0;
    }
    // large p: index calculus
    IndexCalc ic;
    ic.init(p);
    for (int i = 0; i < T; i++) {
        u64 a = qa[i], b = qb[i];
        if (a == 0) {
            if (b == 1) printf("0\n");
            else if (b == 0) printf("1\n");
            else printf("-1\n");
            continue;
        }
        if (b == 0) { printf("-1\n"); continue; }
        if (b == 1) { printf("0\n"); continue; }
        if (a == 1) { printf("-1\n"); continue; }
        u64 la = ic.solve_log(a);
        u64 lb = ic.solve_log(b);
        printf("%lld\n", solve_congruence(la, lb, p - 1));
    }
    return 0;
}
