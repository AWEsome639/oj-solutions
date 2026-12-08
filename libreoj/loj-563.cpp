#include <cstdio>
#include <cstring>
using namespace std;
static const int MAXN = 10000000;
static const int MOD = 311021;
static int phi[MAXN + 1];
static unsigned char kcnt[MAXN + 1];
static unsigned char comp[MAXN + 1];
static int primes[700000];
static int pref[MAXN + 1];
static int pow2[MAXN / 2 + 2];
int main() {
    int np = 0;
    phi[1] = 1; kcnt[1] = 0;
    for (int i = 2; i <= MAXN; i++) {
        if (!comp[i]) { primes[np++] = i; phi[i] = i - 1; kcnt[i] = (i != 2); }
        int ki = kcnt[i], pi = phi[i];
        for (int t = 0; t < np; t++) {
            int p = primes[t];
            long long v = (long long)i * p;
            if (v > MAXN) break;
            comp[(int)v] = 1;
            if (i % p == 0) { phi[(int)v] = pi * p; kcnt[(int)v] = (unsigned char)ki; break; }
            else { phi[(int)v] = pi * (p - 1); kcnt[(int)v] = (unsigned char)(ki + (p != 2)); }
        }
    }
    int pmax = MAXN / 2 + 1;
    pow2[0] = 1 % MOD;
    for (int i = 1; i <= pmax; i++) pow2[i] = (int)((long long)pow2[i - 1] * 2 % MOD);
    pref[0] = 0;
    for (int m = 1; m <= MAXN; m++) {
        int e = __builtin_ctz((unsigned)m);
        int d = (e <= 1) ? 0 : (e == 2 ? 1 : 2);
        int s = 1 << (kcnt[m] + d);
        int expo = (phi[m] - s) >> 1;
        if (expo < 0) expo = 0;
        pref[m] = (pref[m - 1] + pow2[expo]) % MOD;
    }
    int q; scanf("%d", &q);
    while (q--) { int l, r; scanf("%d %d", &l, &r); int a = (pref[r] - pref[l-1]) % MOD; if (a < 0) a += MOD; printf("%d\n", a); }
    return 0;
}
