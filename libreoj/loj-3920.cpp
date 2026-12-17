#include <bits/stdc++.h>
using namespace std;

/* Arbitrary precision non-negative integer, base 1e9. */
struct Big {
    vector<unsigned int> d; /* little-endian base 1e9 digits */
    Big() {}
    explicit Big(unsigned long long x) {
        while (x) { d.push_back((unsigned int)(x % 1000000000ULL)); x /= 1000000000ULL; }
    }
    bool zero() const { return d.empty(); }
    void trim() { while (!d.empty() && d.back() == 0) d.pop_back(); }
};

static Big addBig(const Big& a, const Big& b) {
    Big r;
    size_t n = a.d.size() > b.d.size() ? a.d.size() : b.d.size();
    r.d.resize(n);
    unsigned long long carry = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned long long s = carry;
        if (i < a.d.size()) s += a.d[i];
        if (i < b.d.size()) s += b.d[i];
        r.d[i] = (unsigned int)(s % 1000000000ULL);
        carry = s / 1000000000ULL;
    }
    if (carry) r.d.push_back((unsigned int)carry);
    r.trim();
    return r;
}

static Big mulSmall(const Big& a, unsigned int m) {
    Big r;
    if (a.zero() || m == 0) return r;
    r.d.resize(a.d.size());
    unsigned long long carry = 0;
    for (size_t i = 0; i < a.d.size(); ++i) {
        unsigned long long cur = (unsigned long long)a.d[i] * m + carry;
        r.d[i] = (unsigned int)(cur % 1000000000ULL);
        carry = cur / 1000000000ULL;
    }
    while (carry) {
        r.d.push_back((unsigned int)(carry % 1000000000ULL));
        carry /= 1000000000ULL;
    }
    r.trim();
    return r;
}

static Big divSmall(const Big& a, unsigned int m, unsigned int& rem) {
    Big q;
    rem = 0;
    if (a.zero()) return q;
    q.d.resize(a.d.size());
    unsigned long long r = 0;
    for (size_t i = a.d.size(); i-- > 0;) {
        unsigned long long cur = r * 1000000000ULL + a.d[i];
        q.d[i] = (unsigned int)(cur / m);
        r = cur % m;
    }
    rem = (unsigned int)r;
    q.trim();
    return q;
}

static void printBig(const Big& a) {
    if (a.zero()) { printf("0"); return; }
    printf("%u", a.d.back());
    for (size_t i = a.d.size() - 1; i-- > 0;) printf("%09u", a.d[i]);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> r(n + 1);
    vector<vector<int> > in(n + 1);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &r[i]);
        for (int j = 0; j < r[i]; ++j) {
            int x;
            scanf("%d", &x);
            in[x].push_back(i);
        }
    }

    if (r[1] == 0) {
        printf("1\n");
        return 0;
    }

    /* P = product of r_i over all platforms with outgoing belts. */
    int E[101];
    memset(E, 0, sizeof(E));
    Big P(1);
    for (int i = 1; i <= n; ++i) {
        if (r[i] == 0) continue;
        P = mulSmall(P, (unsigned int)r[i]);
        int x = r[i];
        for (int p = 2; p * p <= x; ++p) {
            while (x % p == 0) { x /= p; ++E[p]; }
        }
        if (x > 1) ++E[x];
    }

    /* f_i = P * (number of complete rotor cycles at i per suitcase,
       normalized so that platform 1 makes 1 cycle).  f_i is an integer. */
    vector<Big> f(n + 1);
    f[1] = P;
    for (int j = 2; j <= n; ++j) {
        if (r[j] == 0) continue;
        Big s;
        for (size_t k = 0; k < in[j].size(); ++k) s = addBig(s, f[in[j][k]]);
        unsigned int rem = 0;
        f[j] = divSmall(s, (unsigned int)r[j], rem);
        /* mathematically exact; rem should always be 0 */
    }

    /* G = gcd(f_1, ..., f_n); since G | P, its prime exponents are among P's. */
    int gexp[101];
    for (int p = 2; p <= 100; ++p) gexp[p] = E[p];
    for (int p = 2; p <= 100; ++p) {
        if (E[p] == 0) continue;
        int best = E[p];
        for (int j = 1; j <= n; ++j) {
            if (f[j].zero()) continue;
            Big x = f[j];
            int c = 0;
            while (true) {
                unsigned int rem = 0;
                Big q = divSmall(x, (unsigned int)p, rem);
                if (rem != 0) break;
                x = q;
                ++c;
            }
            if (c < best) best = c;
        }
        gexp[p] = best;
    }

    /* answer = r_1 * P / G */
    Big ans(1);
    ans = mulSmall(ans, (unsigned int)r[1]);
    for (int p = 2; p <= 100; ++p) {
        int e = E[p] - gexp[p];
        for (int t = 0; t < e; ++t) ans = mulSmall(ans, (unsigned int)p);
    }

    printBig(ans);
    printf("\n");
    return 0;
}
