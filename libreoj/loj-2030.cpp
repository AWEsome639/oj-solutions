#include <cstdio>
#include <cstring>
using namespace std;
typedef unsigned long long ull;

static int B = 60;

static inline ull cnt1(ull X, int t, ull mod) {
    // number of x in [0,X) with bit t set
    if (X == 0) return 0;
    ull high = (X >> (t + 1)) << t;
    ull rem = X & ((1ULL << (t + 1)) - 1);
    ull extra = rem > (1ULL << t) ? rem - (1ULL << t) : 0;
    return (high + extra) % mod;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ull n, m, k, p;
        scanf("%llu %llu %llu %llu", &n, &m, &k, &p);
        if (p <= 1) { printf("0\n"); continue; }
        ull nm = (ull)((__int128)(n % p) * (m % p) % p);
        // A = sum_{i<n,j<m} (i xor j) mod p
        ull A = 0, w = 1 % p;
        for (int t = 0; t < B; t++) {
            ull ci = cnt1(n, t, p), cj = cnt1(m, t, p);
            ull c0i = (p + (n % p) - ci) % p, c0j = (p + (m % p) - cj) % p;
            ull term = (ci * c0j % p + c0i * cj % p) % p;
            A = (A + w * term % p) % p;
            w = w * 2 % p;
        }
        // DP: count/sum of (i xor j) restricted to < k
        ull cnt[2][2][2], sum[2][2][2], ncnt[2][2][2], nsum[2][2][2];
        memset(cnt, 0, sizeof cnt); memset(sum, 0, sizeof sum);
        cnt[1][1][0] = 1 % p;
        for (int t = B - 1; t >= 0; t--) {
            int nb = (int)((n - 1) >> t & 1ULL);
            int mb = (int)((m - 1) >> t & 1ULL);
            int kb = (int)((k >> t) & 1ULL);
            memset(ncnt, 0, sizeof ncnt); memset(nsum, 0, sizeof nsum);
            for (int tn = 0; tn < 2; tn++) for (int tm = 0; tm < 2; tm++) for (int r = 0; r < 2; r++) {
                ull c = cnt[tn][tm][r], s = sum[tn][tm][r];
                if (!c && !s) continue;
                int hi = tn ? nb : 1, hj = tm ? mb : 1;
                for (int bi = 0; bi <= hi; bi++) for (int bj = 0; bj <= hj; bj++) {
                    int xb = bi ^ bj;
                    int nr;
                    if (r) nr = 1;
                    else {
                        if (xb > kb) continue;
                        nr = (xb < kb) ? 1 : 0;
                    }
                    int ntn = tn && (bi == nb);
                    int ntm = tm && (bj == mb);
                    ncnt[ntn][ntm][nr] = (ncnt[ntn][ntm][nr] + c) % p;
                    nsum[ntn][ntm][nr] = (nsum[ntn][ntm][nr] + s * 2 % p + (ull)xb * c % p) % p;
                }
            }
            memcpy(cnt, ncnt, sizeof ncnt); memcpy(sum, nsum, sizeof nsum);
        }
        ull C0 = 0, C1 = 0;
        for (int tn = 0; tn < 2; tn++) for (int tm = 0; tm < 2; tm++) {
            C0 = (C0 + cnt[tn][tm][1]) % p;
            C1 = (C1 + sum[tn][tm][1]) % p;
        }
        ull ans = (A + p - C1) % p;
        ull kk = k % p;
        ans = (ans + p - kk * nm % p) % p;
        ans = (ans + kk * C0 % p) % p;
        printf("%llu\n", ans);
    }
    return 0;
}
