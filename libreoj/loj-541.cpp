#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef unsigned long long u64;
typedef unsigned int u32;

static const u32 MOD = 998244353u;
static const int MAXN = 2000006;

static u32 seed;
static inline u32 randnum() {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

static u64 a0[(MAXN + 63) / 64 + 2];
static u64 a1[((MAXN + 63) / 64 + 64) / 64 + 2];
static u64 a2[32];
static u64 a3[2];
static int W0, W1, W2;

static inline void upd0(int w) {
    int i1 = w >> 6, b1 = w & 63;
    u64 m1 = 1ULL << b1;
    u64 old1 = a1[i1];
    if (a0[w] != ~0ULL) a1[i1] |= m1; else a1[i1] &= ~m1;
    if (old1 == a1[i1]) return;
    int i2 = i1 >> 6, b2 = i1 & 63;
    u64 m2 = 1ULL << b2;
    u64 old2 = a2[i2];
    if (a1[i1] != 0) a2[i2] |= m2; else a2[i2] &= ~m2;
    if (old2 == a2[i2]) return;
    int i3 = i2 >> 6, b3 = i2 & 63;
    u64 m3 = 1ULL << b3;
    if (a2[i2] != 0) a3[i3] |= m3; else a3[i3] &= ~m3;
}

static inline int getMex() {
    int j3 = __builtin_ctzll(a3[0]);
    int j2 = (j3 << 6) + __builtin_ctzll(a2[j3]);
    int j1 = (j2 << 6) + __builtin_ctzll(a1[j2]);
    return (j1 << 6) + __builtin_ctzll(~a0[j1]);
}

static bool onTruck[MAXN];
static bool ever[MAXN];
static int P[MAXN], Q[MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int m, a, b, d; u32 sd; int c;
        scanf("%d %u %d %d %d %d", &m, &sd, &a, &b, &c, &d);
        seed = sd;
        int negc = 0;
        for (int i = 1; i <= m; i++) {
            if (randnum() % (u32)c == 0) P[i] = -1;
            else P[i] = (int)(randnum() % (u32)b);
        }
        int maxv = max(a, b);
        int N = maxv + 2;
        W0 = (N + 63) >> 6; W1 = (W0 + 63) >> 6; W2 = (W1 + 63) >> 6;
        memset(a0, 0, sizeof(u64) * W0);
        memset(a1, 0, sizeof(u64) * W1);
        memset(a2, 0, sizeof(u64) * W2);
        a3[0] = 0; a3[1] = 0;
        if (a >= 0) {
            int fullWords = (a + 1) >> 6;
            for (int i = 0; i < fullWords; i++) a0[i] = ~0ULL;
            int rem = (a + 1) & 63;
            if (rem) a0[fullWords] = (1ULL << rem) - 1;
        }
        int lastRem = N & 63;
        if (lastRem) a0[W0 - 1] |= ~((1ULL << lastRem) - 1);
        for (int w = 0; w < W0; w++) if (a0[w] != ~0ULL) a1[w >> 6] |= 1ULL << (w & 63);
        for (int w = 0; w < W1; w++) if (a1[w] != 0) a2[w >> 6] |= 1ULL << (w & 63);
        for (int w = 0; w < W2; w++) if (a2[w] != 0) a3[w >> 6] |= 1ULL << (w & 63);
        memset(onTruck, 0, N);
        memset(ever, 0, N);
        for (int x = 0; x <= a; x++) { onTruck[x] = true; ever[x] = true; }
        int head = 0, tail = 0;
        u32 ans_sum = 0;
        for (int i = 1; i <= m; i++) {
            u32 cur = 0;
            int p = P[i];
            if (d == 1) {
                if (p != -1 && !ever[p]) {
                    ever[p] = true; onTruck[p] = true;
                    a0[p >> 6] |= 1ULL << (p & 63); upd0(p >> 6);
                    cur = (u32)getMex();
                }
            } else {
                if (p == -1) {
                    if (head < tail) {
                        int y = Q[head++];
                        onTruck[y] = true;
                        a0[y >> 6] |= 1ULL << (y & 63); upd0(y >> 6);
                        cur = (u32)getMex();
                    }
                } else {
                    if (!ever[p]) {
                        ever[p] = true; onTruck[p] = true;
                        a0[p >> 6] |= 1ULL << (p & 63); upd0(p >> 6);
                        cur = (u32)getMex();
                    } else if (onTruck[p]) {
                        onTruck[p] = false;
                        a0[p >> 6] &= ~(1ULL << (p & 63)); upd0(p >> 6);
                        Q[tail++] = p;
                        cur = (u32)getMex();
                    } else {
                        if (head < tail) {
                            int y = Q[head++];
                            onTruck[y] = true;
                            a0[y >> 6] |= 1ULL << (y & 63); upd0(y >> 6);
                            cur = (u32)getMex();
                        }
                    }
                }
            }
            ans_sum ^= (u32)((long long)i * (i + 7) % MOD * cur % MOD);
        }
        printf("%u\n", ans_sum);
        (void)negc;
    }
    return 0;
}
