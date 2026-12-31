#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static const int MAXK = 10000000;

static unsigned int *pw2;
static unsigned long long isComp[(MAXK >> 6) + 2];

static inline bool isprime(int n) {
    if (n < 2) return false;
    if (!(n & 1)) return n == 2;
    return ((isComp[n >> 7] >> ((n >> 1) & 63)) & 1ULL) == 0;
}
static inline int invmod(int a) {
    long long r = 1, b = a % MOD, e = MOD - 2;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

static char RBUF[1 << 16];
static int rlen = 0, rpos = 0;
static inline int gc() {
    if (rpos == rlen) { rlen = (int)fread(RBUF, 1, sizeof(RBUF), stdin); rpos = 0; if (rlen <= 0) return -1; }
    return RBUF[rpos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

int main() {
    int T = readInt();
    if (T <= 0) return 0;
    vector<int> q((size_t)T);
    int maxK = 1;
    for (int i = 0; i < T; i++) {
        int v = readInt();
        if (v < 1) v = 1;
        q[i] = v;
        if (v > maxK) maxK = v;
    }
    /* sieve over odd numbers up to maxK */
    for (long long i = 3; i * i <= (long long)maxK; i += 2) {
        if ((isComp[i >> 7] >> ((i >> 1) & 63)) & 1ULL) continue;
        for (long long j = i * i; j <= (long long)maxK; j += 2 * i)
            isComp[j >> 7] |= 1ULL << ((j >> 1) & 63);
    }
    pw2 = (unsigned int *)malloc((size_t)(maxK + 1) * sizeof(unsigned int));
    pw2[0] = 1;
    for (int i = 1; i <= maxK; i++) {
        unsigned int v = pw2[i - 1] + pw2[i - 1];
        if (v >= (unsigned int)MOD) v -= (unsigned int)MOD;
        pw2[i] = v;
    }
    const int LIM = 3163;
    static int primes[512];
    int np = 0;
    {
        static char comp[LIM + 1];
        for (int i = 2; i <= LIM; i++) {
            if (!comp[i]) {
                primes[np++] = i;
                for (long long j = (long long)i * i; j <= LIM; j += i) comp[(int)j] = 1;
            }
        }
    }
    vector<int> ans((size_t)T);
    vector<int> idx((size_t)T);
    for (int i = 0; i < T; i++) idx[i] = i;
    sort(idx.begin(), idx.end(), [&](int a, int b) { return q[a] < q[b]; });

    long long divD[1024], divP[1024];
    int facP[16], facCnt[16];

    int pos = 0;
    while (pos < T) {
        int K = q[idx[pos]];
        int endp = pos;
        while (endp < T && q[idx[endp]] == K) endp++;
        long long sum;
        if (isprime(K)) {
            sum = ((long long)pw2[K] + 2LL * (K - 1)) % MOD;
        } else {
            int tmp = K, nf = 0;
            for (int i = 0; i < np; i++) {
                int p = primes[i];
                if ((long long)p * p > tmp) break;
                if (tmp % p == 0) {
                    int c = 0;
                    while (tmp % p == 0) { tmp /= p; c++; }
                    facP[nf] = p; facCnt[nf] = c; nf++;
                }
            }
            if (tmp > 1) { facP[nf] = tmp; facCnt[nf] = 1; nf++; }
            int nd = 1;
            divD[0] = 1; divP[0] = 1;
            for (int i = 0; i < nf; i++) {
                int p = facP[i], c = facCnt[i], base = nd;
                long long pe = 1, ph = 1;
                for (int j = 1; j <= c; j++) {
                    long long curPhi = (j == 1) ? (long long)(p - 1) : ph * p;
                    pe *= p; ph = curPhi;
                    for (int t = 0; t < base; t++) {
                        divD[nd] = divD[t] * pe;
                        divP[nd] = divP[t] * curPhi;
                        nd++;
                    }
                }
            }
            sum = 0;
            for (int i = 0; i < nd; i++) {
                sum += (divP[i] % MOD) * (long long)pw2[K / divD[i]] % MOD;
                if (sum >= MOD) sum -= MOD;
            }
        }
        int a = (int)(sum % MOD * 1LL * invmod(K) % MOD);
        for (int i = pos; i < endp; i++) ans[idx[i]] = a;
        pos = endp;
    }
    /* buffered output */
    static char obuf[1 << 20];
    size_t olen = 0;
    for (int i = 0; i < T; i++) {
        int v = ans[i];
        char tmp[12];
        int len = 0;
        if (v == 0) tmp[len++] = '0';
        while (v) { tmp[len++] = (char)('0' + v % 10); v /= 10; }
        if (olen + len + 1 > sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        while (len) obuf[olen++] = tmp[--len];
        obuf[olen++] = '\n';
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
