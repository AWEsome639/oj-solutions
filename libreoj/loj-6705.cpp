#include <cstdio>

const int NMAX = 300005;

int n;
long long weight[NMAX], vec[NMAX];
int blen[NMAX];
long long gsum[64];

int main() {
    scanf("%d", &n);
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%lld %lld", &weight[i], &vec[i]);
        total += weight[i];
        int b = 0;
        long long t = vec[i];
        while (t) {
            ++b;
            t >>= 1;
        }
        blen[i] = b;
        gsum[b] += weight[i];
    }
    unsigned long long mask = 0;
    for (int bit = 0; bit < 62; ++bit) {
        int g = bit + 1;
        if (gsum[g] == 0) continue;
        if ((gsum[g] > 0) != (total > 0)) continue;
        mask |= 1ULL << bit;
        for (int i = 0; i < n; ++i) {
            if ((vec[i] >> bit) & 1LL) {
                gsum[blen[i]] -= 2 * weight[i];
                weight[i] = -weight[i];
            }
        }
    }
    printf("%llu\n", mask);
    return 0;
}
