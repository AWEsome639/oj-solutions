#include <cstdio>
#include <cstring>

const int MAXN = 1000000;
static int phi[MAXN + 1];
static long long sf[MAXN + 1];
static char outbuf[1 << 16];

int main() {
    for (int i = 1; i <= MAXN; ++i) phi[i] = i;
    for (int i = 2; i <= MAXN; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= MAXN; j += i) phi[j] -= phi[j] / i;
        }
    }
    memset(sf, 0, sizeof(sf));
    for (long long d = 1; d <= MAXN; ++d) {
        long long w = d * phi[d];
        for (int m = (int)d; m <= MAXN; m += (int)d) sf[m] += w;
    }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    int used = 0;
    while (t--) {
        int n;
        scanf("%d", &n);
        long long v = (long long)n * (1 + sf[n]) / 2;
        int len = snprintf(outbuf + used, sizeof(outbuf) - used, "%lld\n", v);
        used += len;
        if (used > 60000) {
            fwrite(outbuf, 1, used, stdout);
            used = 0;
        }
    }
    if (used) fwrite(outbuf, 1, used, stdout);
    return 0;
}
