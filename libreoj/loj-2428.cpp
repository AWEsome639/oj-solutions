#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

static inline ull mulmod(ull a, ull b, ull m) {
    return (ull)((__int128)a * b % m);
}

static ull powmod(ull a, ull e, ull m) {
    ull r = 1 % m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

static bool isPrime(ull n) {
    if (n < 2) return false;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    ull d = n - 1;
    int r = 0;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (ull a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool witness = true;
        for (int i = 0; i < r - 1; i++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { witness = false; break; }
        }
        if (witness) return false;
    }
    return true;
}

static ull splitmix_state = 0x9e3779b97f4a7c15ULL;
static ull rnd64() {
    ull z = (splitmix_state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

static inline ull gcdu(ull a, ull b) {
    while (b) { ull t = a % b; a = b; b = t; }
    return a;
}

// Montgomery arithmetic for odd moduli < 2^63.
struct Mont {
    ull n, inv, r1, r2; // inv = -n^{-1} mod 2^64, r1 = R mod n, r2 = R^2 mod n
    explicit Mont(ull mod) : n(mod) {
        ull x = n;
        for (int i = 0; i < 6; i++) x *= 2 - n * x;
        inv = -x;
        r1 = (ull)(((__uint128_t)1 << 64) % n);
        r2 = (ull)((__uint128_t)r1 * r1 % n);
    }
    inline ull mul(ull a, ull b) const {
        __uint128_t t = (__uint128_t)a * b;
        ull m = (ull)t * inv;
        __uint128_t u = (t + (__uint128_t)m * n) >> 64;
        ull r = (ull)u;
        return r >= n ? r - n : r;
    }
    inline ull toMont(ull a) const { return mul(a % n, r2); }
};

static ull pollard(ull n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    Mont M(n);
    for (;;) {
        ull y = rnd64() % (n - 1) + 1;
        ull c = rnd64() % (n - 1) + 1;
        ull yM = M.toMont(y);
        ull cM = M.toMont(c);
        ull m = 128;
        ull g = 1, r = 1, q = M.r1, xM = 0, ysM = 0;
        while (g == 1) {
            xM = yM;
            for (ull i = 0; i < r; i++) {
                yM = M.mul(yM, yM) + cM;
                if (yM >= n) yM -= n;
            }
            ull k = 0;
            while (k < r && g == 1) {
                ysM = yM;
                ull lim = m < (r - k) ? m : (r - k);
                q = M.r1;
                for (ull i = 0; i < lim; i++) {
                    yM = M.mul(yM, yM) + cM;
                    if (yM >= n) yM -= n;
                    ull diff = xM > yM ? xM - yM : yM - xM;
                    q = M.mul(q, diff);
                }
                g = gcdu(q, n);
                k += lim;
            }
            r <<= 1;
        }
        if (g == n) {
            do {
                ysM = M.mul(ysM, ysM) + cM;
                if (ysM >= n) ysM -= n;
                ull diff = xM > ysM ? xM - ysM : ysM - xM;
                g = gcdu(diff, n);
            } while (g == 1);
        }
        if (g != n && g != 1) return g;
    }
}

static void factor(ull n, map<ull, int>& cnt) {
    if (n == 1) return;
    if (isPrime(n)) { cnt[n]++; return; }
    ull d = pollard(n);
    factor(d, cnt);
    factor(n / d, cnt);
}

// Big non-negative integer: base 1e9, little endian.
static void big_print(const vector<unsigned>& a) {
    if (a.empty()) { putchar('0'); return; }
    printf("%u", a.back());
    for (int i = (int)a.size() - 2; i >= 0; i--) printf("%09u", a[i]);
}

int main() {
    int m;
    if (scanf("%d", &m) != 1) return 0;
    map<ull, int> cnt;
    for (int i = 0; i < m; i++) {
        ull a;
        if (scanf("%llu", &a) != 1) break;
        if (a <= 1) continue;
        factor(a, cnt);
    }
    int k = 0;
    for (map<ull, int>::iterator it = cnt.begin(); it != cnt.end(); ++it)
        k = max(k, it->second);
    if (k == 0) {
        // n == 1: no divisor d > 1 exists.
        printf("0\n0\n");
        return 0;
    }
    const unsigned BASE = 1000000000u;
    vector<unsigned> ways(1, 1u);
    for (map<ull, int>::iterator it = cnt.begin(); it != cnt.end(); ++it) {
        unsigned f = (unsigned)(it->second / k + 1);
        if (f == 1) continue;
        unsigned long long carry = 0;
        for (size_t j = 0; j < ways.size(); j++) {
            unsigned long long cur = (unsigned long long)ways[j] * f + carry;
            ways[j] = (unsigned)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry) {
            ways.push_back((unsigned)(carry % BASE));
            carry /= BASE;
        }
    }
    // ways -= 1
    for (size_t j = 0; j < ways.size(); j++) {
        if (ways[j] > 0) { ways[j]--; break; }
        ways[j] = BASE - 1;
    }
    while (ways.size() > 1 && ways.back() == 0) ways.pop_back();
    printf("%d\n", k);
    big_print(ways);
    printf("\n");
    return 0;
}
// Time: O(m * a^(1/4)) expected, Memory: O(number of prime factors)
