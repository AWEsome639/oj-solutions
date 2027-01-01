#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000000;
static const long long MOD = 1000000007LL;

static int spf[MAXN + 1];
static int expo[MAXN + 1];
static long long invtb[MAXN + 3];
static long long pre[MAXN + 1];

// ---- fast io ----
static char ibuf[1 << 22], obuf[1 << 22];
static int ipos = 0, ilen = 0, opos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == -1) return 0;
        c = gc();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

static inline void writeInt(long long v) {
    if (opos > (1 << 22) - 32) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
    char tmp[24];
    int n = 0;
    if (v == 0) tmp[n++] = '0';
    while (v > 0) { tmp[n++] = char('0' + v % 10); v /= 10; }
    while (n) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

int main() {
    // smallest prime factor sieve
    vector<int> primes;
    primes.reserve(80000);
    for (int i = 2; i <= MAXN; i++) {
        if (!spf[i]) { spf[i] = i; primes.push_back(i); }
        for (size_t j = 0; j < primes.size(); j++) {
            int p = primes[j];
            if (p > spf[i] || (long long)p * i > MAXN) break;
            spf[p * i] = p;
        }
    }

    // modular inverses 1 .. MAXN+2 (exponents stay well below MAXN)
    invtb[1] = 1;
    for (int i = 2; i <= MAXN + 2; i++) invtb[i] = (MOD - (MOD / i) * invtb[MOD % i] % MOD) % MOD;

    // pre[x] = sum_{i<=x} d(i!)  mod 1e9+7, built incrementally:
    //   d(x!) = d((x-1)!) * prod over p|x of (e_p + k + 1)/(e_p + 1)
    long long cur = 1;
    pre[0] = 0;
    for (int x = 1; x <= MAXN; x++) {
        int v = x;
        while (v > 1) {
            int p = spf[v], k = 0;
            do { v /= p; k++; } while (v % p == 0);
            int olde = expo[p];
            expo[p] = olde + k;
            cur = cur * (long long)(olde + k + 1) % MOD * invtb[olde + 1] % MOD;
        }
        pre[x] = (pre[x - 1] + cur) % MOD;
    }

    int T = readInt();
    while (T--) {
        int L = readInt(), R = readInt();
        if (L > R) swap(L, R);
        long long ans = (pre[R] - pre[L - 1] + MOD) % MOD;
        writeInt(ans);
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
