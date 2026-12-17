#include <bits/stdc++.h>
using namespace std;

/* P3455 [POI2007] ZAP-Queries
   Count pairs (x,y) with 1<=x<=a, 1<=y<=b and gcd(x,y)=d.
   Divide a and b by d, then Mobius inversion:
   ans = sum_{k=1}^{min(a,b)} mu(k) * floor(a/k) * floor(b/k)
   Prefix sums of mu plus sqrt-decomposition blocks give O(sqrt) per query. */

static const int MAXN = 50005;

int mu[MAXN];
int primes[MAXN];
int pcnt = 0;
int pre[MAXN];
bool comp[MAXN];

static inline int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * sgn;
}

int main() {
    /* Linear sieve for Mobius function up to MAXN-1 */
    mu[1] = 1;
    for (int i = 2; i < MAXN; i++) {
        if (!comp[i]) {
            primes[pcnt++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < pcnt; j++) {
            long long v = (long long)i * primes[j];
            if (v >= MAXN) break;
            comp[(int)v] = true;
            if (i % primes[j] == 0) {
                mu[(int)v] = 0;
                break;
            } else {
                mu[(int)v] = -mu[i];
            }
        }
    }

    pre[0] = 0;
    for (int i = 1; i < MAXN; i++) pre[i] = pre[i - 1] + mu[i];

    int n = readInt();
    while (n--) {
        int a = readInt(), b = readInt(), d = readInt();
        a /= d;
        b /= d;
        if (a > b) { int t = a; a = b; b = t; }
        long long ans = 0;
        for (int l = 1, r; l <= a; l = r + 1) {
            r = a / (a / l);
            int rb = b / (b / l);
            if (rb < r) r = rb;
            ans += (long long)(pre[r] - pre[l - 1]) * (a / l) * (b / l);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
