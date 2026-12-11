#include <cstdio>
#include <algorithm>
using namespace std;

static const int V = 50000;
static int mu[V + 1], smu[V + 1];
static int primes[6000], pcnt;
static bool composite[V + 1];

int main() {
    mu[1] = 1;
    for (int i = 2; i <= V; ++i) {
        if (!composite[i]) { primes[pcnt++] = i; mu[i] = -1; }
        for (int j = 0; j < pcnt; ++j) {
            long long v = (long long)i * primes[j];
            if (v > V) break;
            composite[v] = true;
            if (i % primes[j] == 0) { mu[v] = 0; break; }
            mu[v] = -mu[i];
        }
    }
    for (int i = 1; i <= V; ++i) smu[i] = smu[i - 1] + mu[i];

    int q;
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        int a, b, d;
        scanf("%d %d %d", &a, &b, &d);
        a /= d; b /= d;
        if (a > b) { int t = a; a = b; b = t; }
        long long ans = 0;
        for (int l = 1; l <= a; ) {
            int qa = a / l, qb = b / l;
            int r = a / qa;
            int r2 = b / qb;
            if (r2 < r) r = r2;
            ans += (long long)(smu[r] - smu[l - 1]) * qa * qb;
            l = r + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
