#include <cstdio>
#include <vector>
#include <map>
#include <random>
#include <algorithm>

typedef unsigned long long ull;
typedef __int128 lll;

static ull mulmod(ull a, ull b, ull m) { return (ull)((lll)a * b % m); }
static ull powmod(ull a, ull b, ull m) {
    ull r = 1 % m; a %= m;
    while (b) { if (b & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); b >>= 1; }
    return r;
}
static bool isPrime(ull n) {
    if (n < 2) return false;
    static const ull sp[] = {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL};
    for (int i = 0; i < 12; i++) if (n % sp[i] == 0) return n == sp[i];
    ull d = n - 1; int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        ull a = sp[i];
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

static std::mt19937_64 rng(88172645463325252ULL);

static ull pollard(ull n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        ull c = rng() % (n - 1) + 1;
        ull x = rng() % n, y = x, d = 1;
        auto f = [&](ull v) { return (ull)(((lll)v * v + c) % n); };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            ull diff = x > y ? x - y : y - x;
            ull aa = diff, bb = n;
            while (bb) { ull tt = aa % bb; aa = bb; bb = tt; }
            d = aa;
        }
        if (d != n) return d;
    }
}

static void factor(ull n, std::vector<ull> &out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    ull d = pollard(n);
    factor(d, out);
    factor(n / d, out);
}

static void printInt128(lll v) {
    if (v == 0) { putchar('0'); return; }
    if (v < 0) { putchar('-'); v = -v; }
    char buf[64]; int m = 0;
    while (v > 0) { buf[m++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (m > 0) putchar(buf[--m]);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ull N;
        scanf("%llu", &N);
        std::vector<ull> fs;
        factor(N, fs);
        std::sort(fs.begin(), fs.end());
        lll g = 1;
        for (size_t i = 0; i < fs.size(); ) {
            size_t j = i;
            while (j < fs.size() && fs[j] == fs[i]) j++;
            ull p = fs[i];
            int e = (int)(j - i);
            lll pe = 1;
            for (int k = 0; k < e - 1; k++) pe *= (lll)p;
            g *= (lll)(e + 1) * (lll)(p - 1) * pe;
            i = j;
        }
        printInt128(g - (lll)N);
        putchar('\n');
    }
    return 0;
}
