#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long u64;
typedef __uint128_t u128;

static u64 my_gcd(u64 a, u64 b) {
    while (b) {
        u64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static u64 mul_mod(u64 a, u64 b, u64 mod) {
    return (u64)((u128)a * b % mod);
}

static u64 pow_mod(u64 a, u64 d, u64 mod) {
    u64 r = 1 % mod;
    a %= mod;
    while (d) {
        if (d & 1) r = mul_mod(r, a, mod);
        a = mul_mod(a, a, mod);
        d >>= 1;
    }
    return r;
}

static bool is_prime(u64 n) {
    if (n < 2) return false;
    static const u64 smallpr[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; ++i) {
        if (n % smallpr[i] == 0) return n == smallpr[i];
    }
    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) { d >>= 1; ++s; }
    static const u64 bases[7] = {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL};
    for (int i = 0; i < 7; ++i) {
        u64 a = bases[i] % n;
        if (a == 0) continue;
        u64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

static mt19937_64 rng(1234567890123456789ULL);

static u64 pollard_rho(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        u64 y = rng() % (n - 1) + 1;
        u64 c = rng() % (n - 1) + 1;
        u64 m = 128;
        u64 g = 1, r = 1, x = 0, ys = 0;
        auto f = [n, c](u64 v) -> u64 {
            return (mul_mod(v, v, n) + c) % n;
        };
        while (g == 1) {
            x = y;
            for (u64 i = 0; i < r; ++i) y = f(y);
            u64 k = 0;
            while (k < r && g == 1) {
                ys = y;
                u64 q = 1;
                u64 lim = r - k < m ? r - k : m;
                for (u64 i = 0; i < lim; ++i) {
                    y = f(y);
                    u64 diff = x > y ? x - y : y - x;
                    q = mul_mod(q, diff, n);
                }
                g = my_gcd(q, n);
                k += lim;
            }
            r <<= 1;
        }
        if (g == n) {
            do {
                ys = f(ys);
                u64 diff = x > ys ? x - ys : ys - x;
                g = my_gcd(diff, n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}

static void factor_rec(u64 n, vector<u64> &fac) {
    if (n == 1) return;
    if (is_prime(n)) {
        fac.push_back(n);
        return;
    }
    u64 d = pollard_rho(n);
    factor_rec(d, fac);
    factor_rec(n / d, fac);
}

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static size_t ipos = 0, ilen = 0;

static inline char read_char() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    return ibuf[ipos++];
}

static bool read_u64(u64 &out) {
    char c;
    do {
        c = read_char();
        if (!c) return false;
    } while (c <= ' ');
    bool neg = false;
    if (c == '-') { neg = true; c = read_char(); }
    u64 val = 0;
    while (c >= '0' && c <= '9') {
        val = val * 10 + (u64)(c - '0');
        c = read_char();
    }
    out = neg ? (u64)(-(ll)val) : val;
    return true;
}

static void append_ll(string &out, ll x) {
    if (x < 0) {
        out.push_back('-');
        x = -x;
    }
    char tmp[24];
    int n = 0;
    do {
        tmp[n++] = (char)('0' + (int)(x % 10));
        x /= 10;
    } while (x);
    while (n) out.push_back(tmp[--n]);
    out.push_back('\n');
}

int main() {
    int N;
    u64 tN = 0;
    if (!read_u64(tN)) return 0;
    N = (int)tN;
    vector<u64> P(N + 1, 0);
    u64 S = 0;
    for (int i = 1; i <= N; ++i) {
        u64 x;
        read_u64(x);
        S += x;
        P[i] = S;
    }

    vector<u64> fac;
    factor_rec(S, fac);
    sort(fac.begin(), fac.end());
    vector<u64> primes;
    vector<int> exps;
    for (size_t i = 0; i < fac.size();) {
        size_t j = i;
        while (j < fac.size() && fac[j] == fac[i]) ++j;
        primes.push_back(fac[i]);
        exps.push_back((int)(j - i));
        i = j;
    }
    int k = (int)primes.size();
    vector<int> stride(k);
    int D = 1;
    for (int j = 0; j < k; ++j) {
        stride[j] = D;
        D *= exps[j] + 1;
    }
    vector<int> F(D, 0);
    for (int i = 1; i <= N; ++i) {
        u64 g = my_gcd(P[i], S);
        int idx = 0;
        for (int j = 0; j < k; ++j) {
            int e = 0;
            while (g % primes[j] == 0) {
                g /= primes[j];
                ++e;
            }
            idx += e * stride[j];
        }
        ++F[idx];
    }
    for (int j = 0; j < k; ++j) {
        int s = stride[j];
        int blk = s * (exps[j] + 1);
        for (int base = 0; base < D; base += blk) {
            for (int off = 0; off < s; ++off) {
                for (int e = exps[j] - 1; e >= 0; --e) {
                    F[base + e * s + off] += F[base + (e + 1) * s + off];
                }
            }
        }
    }

    u64 tQ = 0;
    if (!read_u64(tQ)) return 0;
    int Q = (int)tQ;
    string out;
    out.reserve((size_t)Q * 22);
    while (Q--) {
        u64 q;
        if (!read_u64(q)) break;
        if (q == 0 || S % q != 0) {
            append_ll(out, -1);
            continue;
        }
        u64 tmp = q;
        int idx = 0;
        for (int j = 0; j < k; ++j) {
            int e = 0;
            while (tmp % primes[j] == 0) {
                tmp /= primes[j];
                ++e;
            }
            idx += e * stride[j];
        }
        ll M = (ll)(S / q);
        ll ans = (ll)N + M - 2LL * (ll)F[idx];
        append_ll(out, ans);
    }
    if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
