// NOI2024 集合 (UOJ #893)
// 判定 [l,r] 是否等价：元素 x 的"签名" = x 在 A 中出现位置集合与 [l,r] 的交；
// 等价 <=> A 侧与 B 侧签名多重集相同（含"非空"个数）。
// 双指针 + 乘积哈希：签名加入位置 i 时乘 alpha_i，删除 i 时乘 alpha_i^{-1}。
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <chrono>

typedef uint64_t u64;

static const u64 MOD = (1ULL << 61) - 1;

static inline u64 mulmod(u64 a, u64 b) {
    unsigned __int128 c = (unsigned __int128)a * b;
    u64 r = (u64)(c & MOD) + (u64)(c >> 61);
    r = (r & MOD) + (r >> 61);
    if (r >= MOD) r -= MOD;
    return r;
}

static inline u64 powmod(u64 a, u64 e) {
    u64 r = 1;
    while (e) { if (e & 1) r = mulmod(r, a); a = mulmod(a, a); e >>= 1; }
    return r;
}

static inline u64 splitmix(u64 &s) {
    u64 z = (s += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

static const int IBUF = 1 << 25;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, IBUF, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c <= ' ') { if (c < 0) return -1; c = gc(); }
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// 数据: n<=2e5, m<=6e5, q<=1e6
static int A[600005], B[600005];
static int gi[200005];
static u64 al1[200005], al2[200005], iv1[200005], iv2[200005], pre[200005];
static u64 hA1[600005], hA2[600005], hB1[600005], hB2[600005];
static int cA[600005], cB[600005];
static char obuf[1 << 23];

static u64 S1A, S2A, S1B, S2B;
static int NA, NB;

static inline void addE(u64 *h1, u64 *h2, int *cnt, u64 &S1, u64 &S2, int &N, int x, u64 p1, u64 p2) {
    if (cnt[x] == 0) {
        cnt[x] = 1; h1[x] = p1; h2[x] = p2;
        S1 += h1[x]; S2 += h2[x];
        ++N;
    } else {
        S1 -= h1[x]; S2 -= h2[x];
        h1[x] = mulmod(h1[x], p1); h2[x] = mulmod(h2[x], p2);
        S1 += h1[x]; S2 += h2[x];
        ++cnt[x];
    }
}

static inline void remE(u64 *h1, u64 *h2, int *cnt, u64 &S1, u64 &S2, int &N, int x, u64 q1, u64 q2) {
    S1 -= h1[x]; S2 -= h2[x];
    --cnt[x];
    if (cnt[x] == 0) { h1[x] = 1; h2[x] = 1; --N; }
    else { h1[x] = mulmod(h1[x], q1); h2[x] = mulmod(h2[x], q2); S1 += h1[x]; S2 += h2[x]; }
}

static inline void addIdx(int i) {
    for (int k = 0; k < 3; ++k) addE(hA1, hA2, cA, S1A, S2A, NA, A[3 * i - 3 + k], al1[i], al2[i]);
    for (int k = 0; k < 3; ++k) addE(hB1, hB2, cB, S1B, S2B, NB, B[3 * i - 3 + k], al1[i], al2[i]);
}

static inline void remIdx(int i) {
    for (int k = 0; k < 3; ++k) remE(hA1, hA2, cA, S1A, S2A, NA, A[3 * i - 3 + k], iv1[i], iv2[i]);
    for (int k = 0; k < 3; ++k) remE(hB1, hB2, cB, S1B, S2B, NB, B[3 * i - 3 + k], iv1[i], iv2[i]);
}

static inline bool ok() {
    return S1A == S1B && S2A == S2B && NA == NB;
}

int main() {
    int n = readInt(), m = readInt(), q = readInt();
    for (int i = 0; i < 3 * n; ++i) A[i] = readInt();
    for (int i = 0; i < 3 * n; ++i) B[i] = readInt();
    (void)m;

    u64 seed = (u64)std::chrono::steady_clock::now().time_since_epoch().count()
             ^ ((u64)(uintptr_t)&n << 17) ^ 0x243F6A8885A308D3ULL;
    for (int i = 1; i <= n; ++i) {
        al1[i] = splitmix(seed) % (MOD - 1) + 1;
        al2[i] = splitmix(seed) % (MOD - 1) + 1;
    }
    pre[0] = 1;
    for (int i = 1; i <= n; ++i) pre[i] = mulmod(pre[i - 1], al1[i]);
    u64 t = powmod(pre[n], MOD - 2);
    for (int i = n; i >= 1; --i) { iv1[i] = mulmod(t, pre[i - 1]); t = mulmod(t, al1[i]); }
    pre[0] = 1;
    for (int i = 1; i <= n; ++i) pre[i] = mulmod(pre[i - 1], al2[i]);
    t = powmod(pre[n], MOD - 2);
    for (int i = n; i >= 1; --i) { iv2[i] = mulmod(t, pre[i - 1]); t = mulmod(t, al2[i]); }

    int r = 0;
    for (int l = 1; l <= n; ++l) {
        while (r + 1 <= n) {
            addIdx(r + 1);
            if (ok()) ++r;
            else { remIdx(r + 1); break; }
        }
        gi[l] = r;
        if (r >= l) remIdx(l);
    }

    int op = 0;
    for (int qi = 0; qi < q; ++qi) {
        int l = readInt(), r2 = readInt();
        if (r2 <= gi[l]) { obuf[op++] = 'Y'; obuf[op++] = 'e'; obuf[op++] = 's'; }
        else { obuf[op++] = 'N'; obuf[op++] = 'o'; }
        obuf[op++] = '\n';
        if (op > (int)sizeof(obuf) - 16) { fwrite(obuf, 1, (size_t)op, stdout); op = 0; }
    }
    fwrite(obuf, 1, (size_t)op, stdout);
    return 0;
}
