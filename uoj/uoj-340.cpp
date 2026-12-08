// UOJ #340 【清华集训2017】小 Y 和恐怖的奴隶主
// 标准 IO：stdin 读入 T,m,k 及 T 个 n；输出每问的期望（对 998244353 取模）。
// 模型：状态 = 各类血量随从个数 (c1..cm)，和 <= k；外加一维累加"已扣 Boss 血量"的期望。
//       每次攻击等概率在 Boss + 现存随从里选；打 Boss 记 1 点伤害；
//       打血量 h 的随从：h==1 死亡（不召唤）；h>1 变 h-1，若此时随从数 < k 再召唤一只 m 血随从。
//       初始状态：Boss 带 1 只 m 血随从。转移矩阵幂 + 二进制分解，逐询问向量乘。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

typedef uint64_t u64;
typedef uint32_t u32;

static const u32 MOD = 998244353u;
static const int MAXS = 200;      // 状态数上限 k=8,m=3 时 165，加累加维 166
static const int MAXB = 62;       // n <= 1e18 < 2^60，留余量

static int K, M;                  // k, m
static int NS;                    // 状态数（不含累加维）
static int ANS;                   // 累加维下标
static int id[16][16][16];        // 状态编码 -> 下标
static int idxOfInit;

static u32 pw[MAXB][MAXS * MAXS];   // pw[b]  = M^(2^b)
static u32 pw3[MAXB / 2 + 1][MAXS * MAXS]; // pw3[p] = M^(3*2^(2p)) = pw[2p]*pw[2p+1]

// ---------- 基础运算 ----------
static inline u32 addmod(u32 a, u32 b) { u32 s = a + b; return s >= MOD ? s - MOD : s; }

static u32 powmod(u32 a, u64 e) {
    u32 r = 1;
    while (e) { if (e & 1) r = (u32)((u64)r * a % MOD); a = (u32)((u64)a * a % MOD); e >>= 1; }
    return r;
}

// dst = a * b （方阵，n x n，行主序）
static void matmul(u32 *dst, const u32 *a, const u32 *b, int n) {
    static u64 acc[MAXS];
    for (int i = 0; i < n; ++i) {
        memset(acc, 0, sizeof(u64) * n);
        const u32 *ai = a + (size_t)i * n;
        for (int k = 0; k < n; ++k) {
            u32 aik = ai[k];
            if (!aik) continue;
            const u32 *bk = b + (size_t)k * n;
            u64 w = aik;
            for (int j = 0; j < n; ++j) acc[j] += w * bk[j];
            // 每 8 个 k 归约一次：8 * (MOD-1)^2 < 8e18 < 2^64
            if ((k & 7) == 7) for (int j = 0; j < n; ++j) acc[j] %= MOD;
        }
        for (int j = 0; j < n; ++j) dst[(size_t)i * n + j] = (u32)(acc[j] % MOD);
    }
}

// out = v * A （v 为行向量）
static void vecmat(u32 *out, const u32 *v, const u32 *A, int n) {
    static u64 acc[MAXS];
    memset(acc, 0, sizeof(u64) * n);
    for (int s = 0; s < n; ++s) {
        u32 vs = v[s];
        if (!vs) continue;
        const u32 *row = A + (size_t)s * n;
        u64 w = vs;
        for (int j = 0; j < n; ++j) acc[j] += w * row[j];
        if ((s & 7) == 7) for (int j = 0; j < n; ++j) acc[j] %= MOD;
    }
    for (int j = 0; j < n; ++j) out[j] = (u32)(acc[j] % MOD);
}

static void die(const char *msg) { std::fprintf(stderr, "value out of range: %s\n", msg); std::abort(); }

int main() {
    long long T;
    if (std::scanf("%lld %d %d", &T, &M, &K) != 3) die("T m k");
    if (T < 1 || T > 1000) die("T");
    if (M < 1 || M > 3) die("m");
    if (K < 1 || K > 8) die("k");

    std::vector<long long> q((size_t)T);
    long long maxn = 0;
    for (long long i = 0; i < T; ++i) {
        if (std::scanf("%lld", &q[(size_t)i]) != 1) die("n");
        if (q[(size_t)i] < 1 || q[(size_t)i] > 1000000000000000000LL) die("n range");
        maxn = std::max(maxn, q[(size_t)i]);
    }

    // ---------- 枚举状态 ----------
    std::memset(id, -1, sizeof(id));
    NS = 0;
    for (int a = 0; a <= K; ++a)
        for (int b = 0; b <= K - a; ++b)
            for (int c = 0; c <= K - a - b; ++c) {
                if (M == 1 && (b || c)) continue;
                if (M == 2 && c) continue;
                id[a][b][c] = NS++;
            }
    // 校验：状态数应为 C(k+m, m)
    {
        long long expect = 1;
        for (int i = 0; i < M; ++i) expect = expect * (K + M - i) / (i + 1);
        if (NS != (int)expect) die("state count");
    }
    ANS = NS;
    int n = NS + 1;
    if (n > MAXS) die("matrix size");

    // 初始：一只 m 血随从
    int ia = 0, ib = 0, ic = 0;
    if (M == 1) ia = 1; else if (M == 2) ib = 1; else ic = 1;
    idxOfInit = id[ia][ib][ic];
    if (idxOfInit < 0) die("init state");

    // ---------- 建转移矩阵 ----------
    static u32 small_inv[16];
    for (int d = 1; d <= K + 1; ++d) small_inv[d] = powmod((u32)d, MOD - 2);

    u32 *base = pw[0];
    std::memset(base, 0, sizeof(u32) * (size_t)n * n);
    for (int a = 0; a <= K; ++a)
        for (int b = 0; b <= K - a; ++b)
            for (int c = 0; c <= K - a - b; ++c) {
                int s = id[a][b][c];
                if (s < 0) continue;
                int cnt[3] = {a, b, c};
                int tot = a + b + c;
                int D = tot + 1;
                u32 invD = small_inv[D];
                base[(size_t)s * n + s] = addmod(base[(size_t)s * n + s], invD);      // 打 Boss：状态不变
                base[(size_t)s * n + ANS] = addmod(base[(size_t)s * n + ANS], invD); // 累加 1 点伤害
                for (int h = 0; h < M; ++h) {
                    if (!cnt[h]) continue;
                    u32 p = (u32)((u64)(u32)cnt[h] * invD % MOD);
                    int l[3] = {a, b, c};
                    --l[h];
                    if (h > 0) {
                        ++l[h - 1];
                        if (tot < K) ++l[M - 1];   // 存活且随从数未达上限 -> 召唤
                    }
                    int t = id[l[0]][l[1]][l[2]];
                    if (t < 0) die("transition target");
                    base[(size_t)s * n + t] = addmod(base[(size_t)s * n + t], p);
                }
            }
    base[(size_t)ANS * n + ANS] = 1;   // 累加维自保持

    // 自检 1：每个状态行的状态列之和必须恰为 1（累加列是额外累加器，按设计重复计数，不参与）
    for (int s = 0; s < ANS; ++s) {
        u32 sum = 0;
        for (int j = 0; j < ANS; ++j) sum = addmod(sum, base[(size_t)s * n + j]);
        if (sum != 1) die("transition row not stochastic");
    }
    // 自检 2：累加维吸收，且不回流到状态
    for (int j = 0; j < n; ++j)
        if (base[(size_t)ANS * n + j] != (j == ANS ? 1u : 0u)) die("accumulator row");

    // ---------- 预处理 2^b 次幂 ----------
    int nbit = 0;
    while ((maxn >> nbit) > 0) ++nbit;   // 需要 bits 0..nbit-1
    if (nbit > MAXB) die("bit");
    for (int b = 1; b < nbit; ++b) matmul(pw[b], pw[b - 1], pw[b - 1], n);
    // 双位合并：一次向量乘处理两位，把每个询问的向量乘次数减半
    for (int b = 0; b + 1 < nbit; b += 2) matmul(pw3[b >> 1], pw[b], pw[b + 1], n);

    // ---------- 逐询问 ----------
    static u32 v[MAXS], t[MAXS];
    for (long long qi = 0; qi < T; ++qi) {
        long long nn = q[(size_t)qi];
        std::memset(v, 0, sizeof(u32) * n);
        v[idxOfInit] = 1;
        for (int b = 0; b < nbit; b += 2) {
            const u32 *A = 0;
            if (b + 1 < nbit) {
                int d = (int)((nn >> b) & 3);          // 两位的值 0..3
                if (d == 1) A = pw[b];
                else if (d == 2) A = pw[b + 1];
                else if (d == 3) A = pw3[b >> 1];
            } else if ((nn >> b) & 1) {
                A = pw[b];                            // 最高位只剩一位
            }
            if (A) { vecmat(t, v, A, n); std::memcpy(v, t, sizeof(u32) * n); }
        }
        std::printf("%u\n", v[ANS]);
    }
    return 0;
}
