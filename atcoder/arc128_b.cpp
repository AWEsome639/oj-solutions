#include <cstdio>
#include <algorithm>

static long long cand(long long t0, long long a, long long b) {
    if (t0 <= 0) return -1;
    long long diff = a - b;
    if (((diff % 3) + 3) % 3 != 0) return -1;
    long long d = diff / 3;
    long long z = std::max(0LL, std::max(-d, d - a));
    return a + 3 * z;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int i = 0; i < T; i++) {
        long long R, G, Bc;
        scanf("%lld %lld %lld", &R, &G, &Bc);
        long long best = -1;
        long long c[3];
        c[0] = cand(R, G, Bc);
        c[1] = cand(G, R, Bc);
        c[2] = cand(Bc, R, G);
        for (int k = 0; k < 3; k++) {
            if (c[k] >= 0 && (best < 0 || c[k] < best)) best = c[k];
        }
        printf("%lld\n", best);
    }
    return 0;
}
