#include <bits/stdc++.h>
using namespace std;

static const int BUF_SIZE = 1 << 20;

struct FastScanner {
    int idx, size;
    char buf[BUF_SIZE];
    FastScanner() : idx(0), size(0) {}

    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUF_SIZE, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool nextInt(T &out) {
        char c = getChar();
        while (c && c <= ' ') c = getChar();
        if (!c) return false;
        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }
        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getChar();
        }
        out = val * sign;
        return true;
    }
};

inline long long modPow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

int main() {
    FastScanner fs;
    int n;
    long long p, k;
    if (!fs.nextInt(n)) return 0;
    fs.nextInt(p);
    fs.nextInt(k);

    vector<int> a(n + 1);
    vector<int> pref(n + 1);
    pref[0] = 1;
    long long prod = 1;
    for (int i = 1; i <= n; ++i) {
        int x;
        fs.nextInt(x);
        a[i] = x;
        prod = prod * x % p;
        pref[i] = (int)prod;
    }

    long long invTotal = modPow(prod, p - 2, p);
    long long invK = modPow(k, p - 2, p);
    long long kPow = modPow(k, n, p);
    long long ans = 0;

    for (int i = n; i >= 1; --i) {
        long long invAi = invTotal * pref[i - 1] % p;
        ans += kPow * invAi % p;
        if (ans >= p) ans -= p;
        invTotal = invTotal * a[i] % p;
        kPow = kPow * invK % p;
    }

    printf("%lld\n", ans);
    return 0;
}
