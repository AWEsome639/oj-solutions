#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;
typedef long long i64;

static const u64 MOD = 1000000007ULL;

/* ---------------- small-modular arithmetic (MOD < 2^30, products fit in u64) --------------- */
static inline u64 mmul(u64 a, u64 b) { return a * b % MOD; }
static u64 mpow(u64 a, u64 e) {
    u64 r = 1 % MOD; a %= MOD;
    while (e) { if (e & 1ULL) r = mmul(r, a); a = mmul(a, a); e >>= 1; }
    return r;
}

/* ---------------- big-domain mulmod (modulus up to 1e18 < 2^60), no 128-bit compiler builtin --------------- */
static inline u64 mulmod(u64 a, u64 b, u64 m) {
    u64 r = 0;
    a %= m;
    while (b) {
        if (b & 1ULL) { r += a; if (r >= m) r -= m; }
        b >>= 1;
        if (b) { a <<= 1; if (a >= m) a -= m; }
    }
    return r;
}
static u64 bpow(u64 a, u64 e, u64 m) {
    u64 r = 1ULL % m; a %= m;
    while (e) { if (e & 1ULL) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; }
    return r;
}
static u64 gcdn(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }

/* deterministic Miller-Rabin, bases below are enough for n < 3.3e24 */
static bool isPrime(u64 n) {
    if (n < 2) return false;
    static const u64 sm[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (int i = 0; i < 12; ++i) {
        if (n % sm[i] == 0) return n == sm[i];
    }
    u64 d = n - 1; int s = 0;
    while ((d & 1ULL) == 0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i) {
        u64 a = sm[i];
        u64 x = bpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int k = 1; k < s; ++k) {
            x = mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static inline u64 fpoly(u64 x, u64 c, u64 n) {
    u64 t = mulmod(x, x, n) + c;
    if (t >= n) t -= n;
    return t;
}
/* Floyd cycle finding; fine because after trial division the cofactor has <= 2 prime factors */
static u64 pollard(u64 n) {
    if ((n & 1ULL) == 0) return 2;
    if (n % 3 == 0) return 3;
    for (u64 c = 1; c < 1000000ULL; ++c) {
        u64 x = 2, y = 2, d = 1;
        while (d == 1) {
            x = fpoly(x, c, n);
            y = fpoly(fpoly(y, c, n), c, n);
            u64 dif = (x > y) ? (x - y) : (y - x);
            d = gcdn(dif, n);
        }
        if (d != n) return d;
    }
    return n;
}

/* ------------------------------- factorization ------------------------------- */
static vector<pair<u64,int> > fac;

static void addFactor(u64 p, int e) {
    for (size_t i = 0; i < fac.size(); ++i) {
        if (fac[i].first == p) { fac[i].second += e; return; }
    }
    fac.push_back(make_pair(p, e));
}
static void factorize(u64 n) {
    fac.clear();
    static const int LIM = 1000000;
    static bool comp[LIM + 1];
    static int pr[80000];
    static int np = -1;
    if (np < 0) {
        np = 0;
        comp[0] = comp[1] = true;
        for (int i = 2; i <= LIM; ++i) {
            if (!comp[i]) {
                pr[np++] = i;
                if ((long long)i * i <= LIM) {
                    for (long long j = (long long)i * i; j <= LIM; j += i) comp[(size_t)j] = true;
                }
            }
        }
    }
    if (n == 1) return;
    for (int i = 0; i < np; ++i) {
        u64 p = (u64)pr[i];
        if (p * p > n) break;
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; ++e; }
            addFactor(p, e);
        }
    }
    /* remaining cofactor < 1e18: prime, p^2 or p*q */
    if (n == 1) return;
    if (isPrime(n)) { addFactor(n, 1); return; }
    u64 d = pollard(n);
    int e = 0;
    while (n % d == 0) { n /= d; ++e; }
    addFactor(d, e);
    if (n > 1) addFactor(n, 1);
}

/* ------------------------------- power sums ------------------------------- */
/* B[j] mod MOD with the "sum" convention B1 = +1/2, j = 0..YMAX */
static const int YMAX = 3002;
static u64 Bern[YMAX + 1];
static u64 fact_[YMAX + 3], ifact_[YMAX + 3], inv_[YMAX + 5];

static void buildTables(int Y) {
    for (int i = 1; i <= YMAX + 4; ++i) inv_[i] = mpow((u64)i, MOD - 2);
    fact_[0] = 1;
    for (int i = 1; i <= YMAX + 2; ++i) fact_[i] = mmul(fact_[i - 1], (u64)i);
    ifact_[YMAX + 2] = mpow(fact_[YMAX + 2], MOD - 2);
    for (int i = YMAX + 2; i >= 1; --i) ifact_[i - 1] = mmul(ifact_[i], (u64)i);
    Bern[0] = 1;
    for (int k = 1; k <= Y; ++k) {
        u64 s = 0, c = 1;              /* c = C(k+1, j) */
        for (int j = 0; j < k; ++j) {
            s += mmul(c, Bern[j]);
            if (s >= MOD) s -= MOD;
            c = mmul(mmul(c, (u64)(k + 1 - j)), inv_[j + 1]);
        }
        Bern[k] = mmul((MOD - s) % MOD, inv_[k + 1]);
    }
    if (Y >= 1) Bern[1] = (MOD - Bern[1]) % MOD;   /* +1/2 convention */
}
static inline u64 Cmb(int a, int b) {
    if (b < 0 || b > a) return 0;
    return mmul(mmul(fact_[a], ifact_[b]), ifact_[a - b]);
}

/*
 *  S = sum_{i=1..n} (i,n)^x * [i,n]^y  (mod 1e9+7)
 *
 *  i = d*a, n = d*b, gcd(a,b)=1, 1 <= a <= b
 *  (i,n)=d, [i,n]=n*a  =>  S = n^y * sum_{b|n} (n/b)^x * P_y(b),
 *  P_y(b) = sum_{a<=b, gcd(a,b)=1} a^y = sum_{e|b} mu(e) e^y F_y(b/e),
 *  F_y(m) = sum_{k=1..m} k^y = (1/(y+1)) * sum_{j=0..y} C(y+1,j) B_j m^{y+1-j}.
 *
 *  After regrouping by prime:
 *  S = n^{x+y} * sum_{j=0..y} c_j * prod_{p^E || n} T_j(p),
 *  T_j(p) = 1 + sum_{E'=1..E} p^{E'(y-x)} * ( p^{E'(1-j)} - p^{(E'-1)(1-j)} ).
 */
/* ---------------- safe path (no modular inverse of primes) ----------------
 *  S = n^y * sum_{b|n} (n/b)^x * P_y(b),  P_y(b) = sum_{e|b} mu(e) e^y F_y(b/e)
 *  rewritten as  S = n^y * sum_{e|n, mu(e)!=0} mu(e) e^y * sum_{j | n/e} (n/(e j))^x F_y(j)
 *  F_y(m) is evaluated by Lagrange interpolation from F_y(0..y+2), so no inverse of a
 *  prime factor is ever needed.  Used only when MOD divides n, where the fast path
 *  would have to divide by zero.
 */
static u64 Fval[YMAX + 6], pre_[YMAX + 6], suf_[YMAX + 6];
static int gY;
static u64 gN, accSafe;
static int gX;

static void buildFval(int y) {
    int D = y + 2;
    Fval[0] = 0;
    for (int i = 1; i <= D; ++i) Fval[i] = (Fval[i - 1] + mpow((u64)i, (u64)y)) % MOD;
}
static u64 evF(u64 m, int y) {
    int D = y + 2;
    if (m <= (u64)D) return Fval[(int)m];
    u64 mm = m % MOD;
    pre_[0] = 1;
    for (int i = 0; i <= D; ++i) {
        u64 t = (mm + MOD - (u64)i % MOD) % MOD;
        pre_[i + 1] = mmul(pre_[i], t);
    }
    suf_[D + 1] = 1;
    for (int i = D; i >= 0; --i) {
        u64 t = (mm + MOD - (u64)i % MOD) % MOD;
        suf_[i] = mmul(suf_[i + 1], t);
    }
    u64 res = 0;
    for (int i = 0; i <= D; ++i) {
        u64 num = mmul(pre_[i], suf_[i + 1]);
        u64 den = mmul(ifact_[i], ifact_[D - i]);
        if ((D - i) & 1) den = (MOD - den) % MOD;
        res += mmul(mmul(Fval[i], num), den);
        if (res >= MOD) res -= MOD;
    }
    return res;
}
static u64 ppow(u64 p, int e) { u64 r = 1; while (e--) r *= p; return r; }

static void dfsSafe(size_t idx, u64 eval, u64 jval, int musign) {
    if (idx == fac.size()) {
        u64 ey = mpow(eval % MOD, (u64)gY);
        u64 quot = (gN / (eval * jval)) % MOD;
        u64 qx = mpow(quot, (u64)gX);
        u64 term = mmul(mmul(ey, qx), evF(jval, gY));
        if (musign > 0) { accSafe += term; if (accSafe >= MOD) accSafe -= MOD; }
        else { accSafe = (accSafe + MOD - term) % MOD; }
        return;
    }
    u64 p = fac[idx].first;
    int E = fac[idx].second;
    for (int beta = 0; beta <= E; ++beta) {
        dfsSafe(idx + 1, eval, jval * ppow(p, beta), musign);
    }
    if (E >= 1) {
        for (int beta = 0; beta + 1 <= E; ++beta) {
            dfsSafe(idx + 1, eval * p, jval * ppow(p, beta), -musign);
        }
    }
}
static u64 solveSafe(u64 n, int x, int y) {
    buildFval(y);
    gN = n; gX = x; gY = y; accSafe = 0;
    dfsSafe(0, 1, 1, 1);
    return mmul(accSafe, mpow(n % MOD, (u64)y));
}

static u64 solveOne(u64 n, int x, int y) {
    factorize(n);
#ifdef FORCE_SAFE
    return solveSafe(n, x, y);
#endif
    for (size_t i = 0; i < fac.size(); ++i) {
        if (fac[i].first % MOD == 0) return solveSafe(n, x, y);
    }
    u64 nm = n % MOD;
    u64 inv_y1 = inv_[y + 1];
    int npr = (int)fac.size();
    static u64 pm[32], invp[32], tt[32];
    static int ex[32];
    for (int i = 0; i < npr; ++i) {
        pm[i] = fac[i].first % MOD;
        ex[i] = fac[i].second;
        invp[i] = mpow(pm[i], MOD - 2);
        if (y - x >= 0) tt[i] = mpow(pm[i], (u64)(y - x));
        else            tt[i] = mpow(invp[i], (u64)(x - y));
    }
    u64 total = 0;
    for (int j = 0; j <= y; ++j) {
        /* c_j = C(y+1, j) * B_j / (y+1) */
        u64 cj = mmul(mmul(Cmb(y + 1, j), Bern[j]), inv_y1);
        u64 prod = 1;
        for (int i = 0; i < npr; ++i) {
            u64 u;                      /* u = p^(1-j) */
            if (1 - j >= 0) u = mpow(pm[i], (u64)(1 - j));
            else            u = mpow(invp[i], (u64)(j - 1));
            u64 sm = 1, uu = 1, tv = 1;
            for (int e = 1; e <= ex[i]; ++e) {
                u64 uu2 = mmul(uu, u), tv2 = mmul(tv, tt[i]);
                u64 g = (uu2 + MOD - uu) % MOD;
                sm += mmul(tv2, g);
                if (sm >= MOD) sm -= MOD;
                uu = uu2; tv = tv2;
            }
            prod = mmul(prod, sm);
        }
        total += mmul(cj, prod);
        if (total >= MOD) total -= MOD;
    }
    return mmul(total, mpow(nm, (u64)x + (u64)y));
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;          /* empty input: exit quietly */
    if (T <= 0) return 0;
    int maxy = 0;
    vector<u64> N; vector<int> X, Y;
    N.reserve((size_t)T); X.reserve((size_t)T); Y.reserve((size_t)T);
    for (int i = 0; i < T; ++i) {
        u64 n; int x, y;
        if (scanf("%llu %d %d", &n, &x, &y) != 3) { T = i; break; }
        N.push_back(n); X.push_back(x); Y.push_back(y);
        if (y > maxy) maxy = y;
    }
    if (maxy > YMAX) maxy = YMAX;
    buildTables(maxy);
    for (int i = 0; i < T; ++i) {
        printf("%llu\n", solveOne(N[i], X[i], Y[i]));
    }
    return 0;
}
