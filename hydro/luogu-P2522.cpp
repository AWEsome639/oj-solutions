#include <bits/stdc++.h>
using namespace std;

/* Problem: count pairs (x,y) with a<=x<=b, c<=y<=d and gcd(x,y)=k.
   Use Mobius inversion with prefix sums of mu and sqrt block decomposition. */

static const int MAXN = 50000;

static int mu[MAXN + 1];
static int primes[MAXN + 1];
static int pcnt = 0;
static bool comp[MAXN + 1];
static long long sMu[MAXN + 1];

/* Linear sieve for the Mobius function, then prefix sums. */
static void buildMu(int n)
{
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!comp[i]) {
            primes[pcnt++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < pcnt; ++j) {
            int p = primes[j];
            if ((long long)i * p > n) break;
            comp[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            } else {
                mu[i * p] = -mu[i];
            }
        }
    }
    sMu[0] = 0;
    for (int i = 1; i <= n; ++i) sMu[i] = sMu[i - 1] + mu[i];
}

/* Number of pairs (i,j) with 1<=i<=n, 1<=j<=m and gcd(i,j)=1. */
static long long coprimeCount(int n, int m)
{
    if (n <= 0 || m <= 0) return 0;
    if (n > m) { int t = n; n = m; m = t; }
    long long res = 0;
    for (int l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        int q = m / l;
        int r2 = m / q;
        if (r2 < r) r = r2;
        res += (sMu[r] - sMu[l - 1]) * (long long)(n / l) * (long long)(m / l);
    }
    return res;
}

/* Inclusion-exclusion over the rectangle. */
static long long solveRect(long long a, long long b, long long c, long long d, long long k)
{
    if (k == 0) return 0;
    long long A = (a - 1) / k, B = b / k;
    long long C = (c - 1) / k, D = d / k;
    if (B <= 0 || D <= 0) return 0;
    long long ans = 0;
    ans += coprimeCount((int)B, (int)D);
    ans -= coprimeCount((int)A, (int)D);
    ans -= coprimeCount((int)B, (int)C);
    ans += coprimeCount((int)A, (int)C);
    return ans;
}

/* Fast input reader based on fread. */
static char buf[1 << 16];
static int bufLen = 0, bufPos = 0;

static int readChar()
{
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}

static long long readInt()
{
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = readChar(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x * sgn;
}

int main()
{
    buildMu(MAXN);

    int n = (int)readInt();
    string out;
    out.reserve((size_t)n * 14);
    char tmp[32];
    for (int i = 0; i < n; ++i) {
        long long a = readInt(), b = readInt(), c = readInt(), d = readInt(), k = readInt();
        long long ans = solveRect(a, b, c, d, k);
        int len = snprintf(tmp, sizeof(tmp), "%lld\n", ans);
        out.append(tmp, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
