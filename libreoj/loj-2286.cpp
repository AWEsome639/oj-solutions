#include <bits/stdc++.h>
using namespace std;
typedef uint32_t u32;
typedef uint64_t u64;

static inline int pc64(u64 x) {
#if defined(__x86_64__) || defined(__i386__)
    u64 r;
    __asm__("popcnt %1, %0" : "=r"(r) : "r"(x));
    return (int)r;
#else
    return __builtin_popcountll(x);
#endif
}

inline u32 next_integer(u32 x) {
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return x;
}

// ---------------- Task 1: sorting n <= 2e8 u32, 3-pass (10,11,11) radix sort ----------------
void task1() {
    int n;
    u32 seed;
    if (scanf("%d %u", &n, &seed) != 2) return;
    u32 *a = new u32[n];
    u32 *tmp = new u32[n];
    static u32 c[3][2048];
    memset(c, 0, sizeof(c));
    const int bits[3] = {10, 11, 11};
    const int sh[3] = {0, 10, 21};
    int mask[3];
    for (int i = 0; i < 3; i++) mask[i] = (1 << bits[i]) - 1;
    u32 x = seed;
    for (int i = 0; i < n; i++) {
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        a[i] = x;
        c[0][x & mask[0]]++;
    }
    u32 *src = a, *dst = tmp;
    for (int p = 0; p < 3; p++) {
        u32 sum = 0;
        int nb = 1 << bits[p];
        for (int i = 0; i < nb; i++) {
            u32 t = c[p][i];
            c[p][i] = sum;
            sum += t;
        }
        int psh = sh[p], pmask = mask[p];
        if (p < 2) {
            int nsh = sh[p + 1], nmask = mask[p + 1];
            for (int i = 0; i < n; i++) {
                u32 v = src[i];
                dst[c[p][(v >> psh) & pmask]++] = v;
                c[p + 1][(v >> nsh) & nmask]++;
            }
        } else {
            for (int i = 0; i < n; i++) {
                u32 v = src[i];
                dst[c[p][(v >> psh) & pmask]++] = v;
            }
        }
        u32 *t = src; src = dst; dst = t;
    }
    // sorted data now resides in src (tmp)
    u32 ret = (u32)((u32)n * 4u);
    u32 y = 23333333u;
    for (int i = 0; i < n; i++) {
        ret ^= (src[i] + y);
        y ^= y << 13; y ^= y >> 17; y ^= y << 5;
    }
    printf("%u\n", ret);
    delete[] a;
    delete[] tmp;
}

// ---------------- Task 2: rock-paper-scissors range queries, bit-sliced + 64 shifted rows ----------------
struct Rows {
    int W;
    vector<u64> d; // 64 rows, each W+1 words (last word zero)
    Rows() : W(0) {}
    void build(const vector<u64>& base) {
        W = (int)base.size() - 1;
        d.assign((size_t)64 * (W + 1), 0);
        const u64 *b = base.data();
        for (int r = 0; r < 64; r++) {
            u64 *dst = d.data() + (size_t)r * (W + 1);
            if (r == 0) {
                memcpy(dst, b, (size_t)(W + 1) * sizeof(u64));
            } else {
                int sh = 64 - r;
                for (int w = 0; w < W; w++)
                    dst[w] = (b[w] >> r) | (b[w + 1] << sh);
                dst[W] = 0;
            }
        }
    }
    inline const u64* row(int r) const { return d.data() + (size_t)r * (W + 1); }
};

void task2() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return;
    vector<char> s1(n + 1), s2(n + 1);
    scanf("%s", s1.data());
    scanf("%s", s2.data());
    int W = (n + 63) >> 6;
    // encode symbols: 0->00, 1->01, 2->10 in (bit0, bit1)
    vector<u64> base[2][2];
    for (int t = 0; t < 2; t++) {
        base[0][t].assign(W + 1, 0);
        base[1][t].assign(W + 1, 0);
    }
    const char *p1 = s1.data(), *p2 = s2.data();
    for (int i = 0; i < n; i++) {
        int a = p1[i] - '0';
        if (a == 1) base[0][0][i >> 6] |= 1ULL << (i & 63);
        else if (a == 2) base[0][1][i >> 6] |= 1ULL << (i & 63);
        int b = p2[i] - '0';
        if (b == 1) base[1][0][i >> 6] |= 1ULL << (i & 63);
        else if (b == 2) base[1][1][i >> 6] |= 1ULL << (i & 63);
    }
    Rows r1[2], r2[2];
    for (int t = 0; t < 2; t++) {
        r1[t].build(base[0][t]);
        r2[t].build(base[1][t]);
    }
    u32 ret = (u32)q * 4u;
    u32 yseed = 23333333u;
    for (int qi = 0; qi < q; qi++) {
        int x, y, l;
        scanf("%d %d %d", &x, &y, &l);
        int rx = x & 63, wx = x >> 6;
        int ry = y & 63, wy = y >> 6;
        const u64 *a0 = r1[0].row(rx) + wx;
        const u64 *a1 = r1[1].row(rx) + wx;
        const u64 *b0 = r2[0].row(ry) + wy;
        const u64 *b1 = r2[1].row(ry) + wy;
        int words = l >> 6, rem = l & 63;
        u32 ans = 0;
        for (int j = 0; j < words; j++) {
            u64 A0 = a0[j], A1 = a1[j], B0 = b0[j], B1 = b1[j];
            u64 na0 = ~A0, na1 = ~A1, nb0 = ~B0, nb1 = ~B1;
            u64 w = (na0 & na1 & B0 & nb1) | (A0 & na1 & nb0 & B1) | (na0 & A1 & nb0 & nb1);
            ans += (u32)pc64(w);
        }
        if (rem) {
            u64 A0 = a0[words], A1 = a1[words], B0 = b0[words], B1 = b1[words];
            u64 na0 = ~A0, na1 = ~A1, nb0 = ~B0, nb1 = ~B1;
            u64 w = (na0 & na1 & B0 & nb1) | (A0 & na1 & nb0 & B1) | (na0 & A1 & nb0 & nb1);
            w &= (1ULL << rem) - 1;
            ans += (u32)pc64(w);
        }
        ret ^= (ans + yseed);
        yseed ^= yseed << 13; yseed ^= yseed >> 17; yseed ^= yseed << 5;
    }
    printf("%u\n", ret);
}

// ---------------- Task 3: bracket completions mod 2^32, parity-compressed DP ----------------
void task3() {
    int n;
    if (scanf("%d", &n) != 1) return;
    vector<char> s(n + 1);
    scanf("%s", s.data());
    if (n & 1) { printf("0\n"); return; }
    if (n == 0) { printf("1\n"); return; }
    int N = n;
    vector<u32> mem(2 * N + 20, 0);
    u32 *f = mem.data() + N + 5;
    f[0] = 1;
    for (int i = 0; i < n; i++) {
        int len = min(i + 1, n - i + 1);
        len >>= 1;
        len++;
        char c = s[i];
        if (c == '?') {
            if (i & 1) {
                for (int j = len; j >= 1; j--) f[j] += f[j - 1];
            } else {
                for (int j = 0; j < len; j++) f[j] += f[j + 1];
            }
        } else if (c == '(' && (i & 1)) {
            f -= 1;
            f[0] = 0;
        } else if (c == ')' && !(i & 1)) {
            f += 1;
            f[len] = 0;
        }
    }
    printf("%u\n", f[0]);
}

int main() {
    int task_id;
    if (scanf("%d", &task_id) != 1) return 0;
    if (task_id == 1) task1();
    else if (task_id == 2) task2();
    else task3();
    return 0;
}
