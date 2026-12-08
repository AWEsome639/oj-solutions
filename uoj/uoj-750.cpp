// UOJ #750 【UNR #6】小火车
// 模型: 给定 n<=40, p<2^n, a_i in [0,p). 求非零 b in {-1,0,1}^n 使 sum a_i b_i == 0 (mod p).
// 存在性: 2^n > p => 2^n 个子集和落入 p 个余数 => 两个不同子集同余 => 差向量即解 (必非零).
// 求法: 增量 DP. cur 为已处理元素的子集和余数集合, 且不同子集余数互不相同(否则已得解).
//       cur 每步翻倍, 故至多 ceil(log2(p+1)) 步必撞 => 总工作量 O(p).
// p > CAP 时(必 n>21)退化: 小支撑枚举 + {0,1} 半半 MITM 定和 p + 随机子集生日采样.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

typedef long long ll;
typedef unsigned long long ull;

static int N;
static ll P;
static std::vector<ll> A;      // a_i mod p
static std::vector<int> OUTB;  // 答案

// ---------- 统一校验: 任何候选解都先验证再输出 ----------
static bool verify(const std::vector<int> &b) {
    if ((int)b.size() != N) return false;
    bool nz = false;
    ll s = 0;
    for (int i = 0; i < N; i++) {
        if (b[i] < -1 || b[i] > 1) return false;
        if (b[i]) { nz = true; s = (s + (ll)b[i] % P * A[i]) % P; if (s < 0) s += P; }
    }
    return nz && s == 0;
}
static void emit(const std::vector<int> &b) {
    if (!verify(b)) return;
    OUTB = b;
    for (int i = 0; i < N; i++) printf("%d%c", b[i], i + 1 == N ? '\n' : ' ');
    exit(0);
}
// 输出掩码代表的 +1 向量 (子集本身的和 ≡ 0)
static void emitPlus(ull m) {
    std::vector<int> b(N, 0);
    for (int i = 0; i < N; i++) b[i] = (int)((m >> i) & 1ULL);
    emit(b);
}
// 由两个子集掩码求 b = 1_{m1} - 1_{m2}
static void emitDiff(ull m1, ull m2) {
    std::vector<int> b(N, 0);
    for (int i = 0; i < N; i++) {
        int x = (int)((m1 >> i) & 1ULL), y = (int)((m2 >> i) & 1ULL);
        b[i] = x - y;
    }
    emit(b);
}

static const ll CAP = 4000000;  // p <= CAP 时增量 DP 精确

// ---------- 方案 A: 小 p 增量 DP (精确, O(p) 空间/时间) ----------
static void solveSmallP() {
    size_t cap = 1;
    while (cap < (size_t)P * 2 + 16) cap <<= 1;
    std::vector<uint32_t> key(cap, 0xFFFFFFFFu);
    std::vector<uint64_t> val(cap, 0);
    std::vector<uint32_t> res;  // 当前余数列表
    std::vector<uint64_t> msk;  // 对应掩码
    res.reserve((size_t)P + 2);
    msk.reserve((size_t)P + 2);

    size_t hmask = cap - 1;
    // 插入空集: 余数 0, 掩码 0
    {
        size_t h = ((size_t)0 * 0x9E3779B97F4A7C15ULL) & hmask;
        while (key[h] != 0xFFFFFFFFu) h = (h + 1) & hmask;
        key[h] = 0; val[h] = 0;
    }
    res.push_back(0); msk.push_back(0);

    for (int i = 0; i < N; i++) {
        uint32_t ai = (uint32_t)(A[i] % P);
        size_t snap = res.size();
        for (size_t j = 0; j < snap; j++) {
            uint32_t nr = (uint32_t)(((ull)res[j] + ai) % (ull)P);
            uint64_t nm = msk[j] | (1ULL << i);
            size_t h = ((size_t)nr * 0x9E3779B97F4A7C15ULL) & hmask;
            bool found = false;
            while (key[h] != 0xFFFFFFFFu) {
                if (key[h] == nr) { found = true; break; }
                h = (h + 1) & hmask;
            }
            if (found) {  // 同一余数两个不同子集
                emitDiff(val[h], nm);
            }
            key[h] = nr; val[h] = nm;
            res.push_back(nr); msk.push_back(nm);
        }
    }
}

// ---------- 方案 B: {0,1} 半半 MITM, 目标 sum == p (模意义下落 0) ----------
static bool mitmOnes() {
    int n1 = N / 2, n2 = N - n1;
    size_t L1 = (size_t)1 << n1, L2 = (size_t)1 << n2;
    std::vector<ll> s1(L1), s2(L2);
    std::vector<ull> m1(L1), m2(L2);
    s1[0] = 0; m1[0] = 0;
    for (int i = 0; i < n1; i++)
        for (size_t j = 0; j < ((size_t)1 << i); j++) {
            s1[j + ((size_t)1 << i)] = (s1[j] + A[i]) % P;
            m1[j + ((size_t)1 << i)] = m1[j] | (1ULL << i);
        }
    s2[0] = 0; m2[0] = 0;
    for (int i = 0; i < n2; i++)
        for (size_t j = 0; j < ((size_t)1 << i); j++) {
            s2[j + ((size_t)1 << i)] = (s2[j] + A[n1 + i]) % P;
            m2[j + ((size_t)1 << i)] = m2[j] | (1ULL << (n1 + i));
        }
    // 单半非空且余数 0
    for (size_t j = 1; j < L1; j++) if (s1[j] == 0) emitPlus(m1[j]);
    for (size_t j = 1; j < L2; j++) if (s2[j] == 0) emitPlus(m2[j]);
    // 排序后双指针找 s1 + s2 == p (整数和)
    std::vector<std::pair<ll, ull> > v1(L1), v2(L2);
    for (size_t j = 0; j < L1; j++) v1[j] = std::make_pair(s1[j], m1[j]);
    for (size_t j = 0; j < L2; j++) v2[j] = std::make_pair(s2[j], m2[j]);
    std::sort(v1.begin(), v1.end());
    std::sort(v2.begin(), v2.end());
    size_t j = L2 - 1;
    for (size_t i = 0; i < L1 && P > 0; i++) {
        while (j > 0 && v1[i].first + v2[j].first > P) j--;
        if (v1[i].first + v2[j].first == P && P > 0) {
            emitPlus(v1[i].second | v2[j].second);   // 并集: 两半之和 ≡ 0
        }
    }
    return false;
}

// ---------- 随机源 ----------
static ull rs = 0x243F6A8885A308D3ULL;
static inline ull rnd64() {
    rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17;
    return rs;
}

// ---------- 方案 C: 小支撑枚举 (单/双/三元素, 8 种符号) ----------
static void smallSupport() {
    for (int i = 0; i < N; i++) if (A[i] % P == 0) { std::vector<int> b(N, 0); b[i] = 1; emit(b); }
    for (int i = 0; i < N; i++)
        for (int k = i + 1; k < N; k++) {
            ll d = (A[i] + A[k]) % P;
            if (d == 0) { std::vector<int> b(N, 0); b[i] = 1; b[k] = 1; emit(b); }
            ll e = (A[i] - A[k]) % P; if (e < 0) e += P;
            if (e == 0) { std::vector<int> b(N, 0); b[i] = 1; b[k] = -1; emit(b); }
        }
    for (int i = 0; i < N; i++)
        for (int k = i + 1; k < N; k++)
            for (int t = k + 1; t < N; t++) {
                ll v[3] = {A[i], A[k], A[t]};
                for (int m = 1; m < 8; m++) {
                    ll s = 0;
                    for (int q = 0; q < 3; q++) { int c = ((m >> q) & 1) ? 1 : -1; s += c * v[q]; }
                    s %= P; if (s < 0) s += P;
                    if (s == 0) {
                        std::vector<int> b(N, 0);
                        b[i] = ((m >> 0) & 1) ? 1 : -1;
                        b[k] = ((m >> 1) & 1) ? 1 : -1;
                        b[t] = ((m >> 2) & 1) ? 1 : -1;
                        emit(b);
                    }
                }
            }
}

// ---------- 方案 D: 随机子集生日采样 (利用已算好的两半子集和) ----------
static void birthdaySample() {
    if (N > 40) return;
    int n1 = N / 2, n2 = N - n1;
    size_t L1 = (size_t)1 << n1, L2 = (size_t)1 << n2;
    std::vector<ll> s1(L1), s2(L2);
    s1[0] = 0;
    for (int i = 0; i < n1; i++)
        for (size_t j = 0; j < ((size_t)1 << i); j++)
            s1[j + ((size_t)1 << i)] = (s1[j] + A[i]) % P;
    s2[0] = 0;
    for (int i = 0; i < n2; i++)
        for (size_t j = 0; j < ((size_t)1 << i); j++)
            s2[j + ((size_t)1 << i)] = (s2[j] + A[n1 + i]) % P;

    const size_t M = 4000000;
    size_t cap = 1; while (cap < M * 2) cap <<= 1;
    std::vector<uint64_t> key(cap, 0xFFFFFFFFFFFFFFFFULL);
    std::vector<uint32_t> u1(cap), u2(cap);
    size_t hmask = cap - 1;
    for (size_t t = 0; t < M; t++) {
        uint32_t x = (uint32_t)(rnd64() & (L1 - 1));
        uint32_t y = (uint32_t)(rnd64() & (L2 - 1));
        uint64_t r = (uint64_t)((s1[x] + s2[y]) % P);
        size_t h = (size_t)(r * 0x9E3779B97F4A7C15ULL) & hmask;
        while (key[h] != 0xFFFFFFFFFFFFFFFFULL) {
            if (key[h] == r) {
                ull maskA = (ull)x | ((ull)y << n1);
                ull maskB = (ull)u1[h] | ((ull)u2[h] << n1);
                if (maskA != maskB) emitDiff(maskA, maskB);
            }
            h = (h + 1) & hmask;
        }
        key[h] = r; u1[h] = x; u2[h] = y;
    }
}

int main() {
    if (scanf("%d %lld", &N, &P) != 2) abort();
    if (N < 1 || N > 40) abort();              // 超限
    if (P < 1) abort();
    A.resize(N);
    for (int i = 0; i < N; i++) {
        long long x;
        if (scanf("%lld", &x) != 1) abort();
        if (x < 0 || x >= P) abort();          // 超限: 0 <= a_i < p
        A[i] = x;
    }
    // 特判 p == 1: 所有 b 都合法
    if (P == 1) {
        std::vector<int> b(N, 0); b[0] = 1; emit(b);
    }
    smallSupport();
    if (P <= CAP) solveSmallP();               // p 小: 精确鸽巢 DP
    mitmOnes();
    birthdaySample();
    printf("IMPOSSIBLE\n");
    return 0;
}
