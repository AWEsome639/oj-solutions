// UOJ #121 【NOI2013】向量内积 —— 第二版（只改速度，不改语义）
//   判定模型与 uoj-121.cpp 相同：随机加权 + "平方核" 线性型复核。
//     无解 <=> 所有 i!=j 的 (x_i . x_j) 在 mod k 下非零。
//     k=2: 取随机 0/1 权重 r，S = sum_{i in R} x_i (mod 2)，
//          t_j = S . x_j = #{i in R : dot_ij = 1} (mod 2)；
//          "无解"时 t_j = |R| - [j in R] + [j in R]*dq_j，否则必定有 j 不相等。
//     k=3: 二次特征 q_i = vec(x_i x_i^T)（F = d(d+1)/2 维），q_i . q_j = (x_i . x_j)^2 mod 3，
//          (dot)^2 = 1 <=> dot != 0。等价地 t_j = x_j^T M x_j，M = sum_i r_i x_i x_i^T。
//   第二版的两处改动（都不改变判定式，只改变"权重分布"与常数）：
//     (1) k=3 的权重取 r_i in {+1,-1}（不取 0）。此时 S_r = sum r_i 为整数，
//         "无解"时 t_j = (S_r - r_j) + r_j*dq_j。取 {+1,-1} 的好处：
//         只有一对解的语料里 t_j 偏差 = -r_(伙伴) != 0（mod 3），== 100% 发现，
//         不再有旧版 0/1 权重下 "两端都没被抽中(1/4)" 的漏检；一般情形下
//         每个连通块只要有 1 度点也不会漏检（-1 != 0 mod 3）。
//     (2) 全部访问按 int16 向量化（内层是 axpy / 点积），M 只在最后统一取模一次。
//   每轮失手概率：单点对 0；三角块 0；4-环块 <= 1/4；4-团块 <= 1/8。T3 轮后按块独立衰减。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <chrono>
#ifdef PROFILE
#include <ctime>
#endif
using namespace std;

// 小规模走确定性暴力（n <= BRUTE_N）；测试时可用 -DBRUTE_N=0 强制走随机路径
#ifndef BRUTE_N
#define BRUTE_N 400
#endif

#ifndef T3_ROUNDS
#define T3_ROUNDS 6
#endif

static const int T2 = 64;   // k=2 试次（每轮 O(n*d/64)，总共不到 0.3s）

static inline uint64_t rngNext() {
    static uint64_t s = 0;
    if (s == 0) {
#ifdef TEST_SEED
        s = 0x243F6A8885A308D3ULL ^ (uint64_t)(TEST_SEED)*0x9E3779B97F4A7C15ULL;
#else
        s = (uint64_t)chrono::steady_clock::now().time_since_epoch().count()
            * 0x9E3779B97F4A7C15ULL ^ 0xD1B54A32D192ED03ULL;
#endif
        if (s == 0) s = 88172645463325252ULL;
    }
    uint64_t z = (s += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}
static inline uint32_t rndBit() { return (uint32_t)(rngNext() >> 40) & 1u; }

static int n, d, k;
static vector<int16_t> X;      // n*d, 已 mod k（0/1/2）
static vector<uint8_t> dq;     // dq_j = (x_j . x_j)^2 mod 3（仅 k=3 用）

static inline const int16_t *row(int i) { return &X[(size_t)i * (size_t)d]; }

// ---------- 暴力（确定性真值） ----------
static void solveBrute() {
    for (int i = 0; i < n; ++i) {
        const int16_t *a = row(i);
        for (int j = i + 1; j < n; ++j) {
            const int16_t *b = row(j);
            int s = 0;
            for (int t = 0; t < d; ++t) s += (int)a[t] * (int)b[t];
            if (s % k == 0) { printf("%d %d\n", i + 1, j + 1); return; }
        }
    }
    printf("-1 -1\n");
}

// 枚举候选，找 i != j 且 dot(x_i,x_j) % k == 0（只在判定报警时调用，代价 O(n*d)）
static bool scanFor(int j, int &oi) {
    const int16_t *b = row(j);
    for (int i = 0; i < n; ++i) {
        if (i == j) continue;
        const int16_t *a = row(i);
        int acc = 0;
        for (int t = 0; t < d; ++t) acc += (int)a[t] * (int)b[t];
        if (acc % k == 0) { oi = i; return true; }
    }
    return false;
}

// ---------- k = 2: bitset ----------
static void solveK2() {
    const int W = (d + 63) >> 6;
    vector<uint64_t> A((size_t)n * (size_t)W, 0);
    vector<uint8_t> dpar(n, 0);
    for (int i = 0; i < n; ++i) {
        const int16_t *a = row(i);
        uint64_t *w = &A[(size_t)i * (size_t)W];
        int s = 0;
        for (int t = 0; t < d; ++t) {
            if (a[t] & 1) { w[t >> 6] |= 1ULL << (t & 63); s ^= 1; }
        }
        dpar[i] = (uint8_t)s;   // x_i . x_i mod 2
    }
    vector<uint64_t> U((size_t)W);
    vector<uint8_t> inR((size_t)n);
    vector<int> cand;
    cand.reserve((size_t)n);
    for (int tr = 0; tr < T2; ++tr) {
        memset(U.data(), 0, sizeof(uint64_t) * (size_t)W);
        int rcnt = 0;
        cand.clear();
        for (int i = 0; i < n; ++i) {
            int b = (int)rndBit();
            inR[i] = (uint8_t)b;
            if (b) {
                ++rcnt; cand.push_back(i);
                const uint64_t *w = &A[(size_t)i * (size_t)W];
                for (int t = 0; t < W; ++t) U[t] ^= w[t];
            }
        }
        if (rcnt == 0) {                       // 保证非空
            int i = (int)(rngNext() % (uint64_t)n);
            inR[i] = 1; ++rcnt; cand.push_back(i);
            const uint64_t *w = &A[(size_t)i * (size_t)W];
            for (int t = 0; t < W; ++t) U[t] ^= w[t];
        }
        for (int j = 0; j < n; ++j) {
            const uint64_t *w = &A[(size_t)j * (size_t)W];
            int par = 0;
            for (int t = 0; t < W; ++t) par ^= __builtin_popcountll(U[t] & w[t]) & 1;
            int want = ((rcnt - (int)inR[j]) + (int)inR[j] * (int)dpar[j]) & 1;
            if (par != want) {
                int oi = -1;
                if (scanFor(j, oi)) {
                    int p = min(oi, j), q = max(oi, j);
                    printf("%d %d\n", p + 1, q + 1);
                    return;
                }
            }
        }
    }
    printf("-1 -1\n");
}

// ---------- k = 3: 平方核（int16 向量化，权重 +-1） ----------
static inline int mod3(int v) { int m = v % 3; if (m < 0) m += 3; return m; }

static void solveK3() {
    const size_t dd = (size_t)d * (size_t)d;
    vector<int32_t> M(dd, 0);        // 原样累加，最后才取模
    vector<int16_t> Mb(dd, 0);       // 分块 int16 累加器（|M| 上界 4n，必须分块）
    vector<int16_t> M3(dd, 0);       // M mod 3, 取值 0/1/2
    vector<int16_t> R((size_t)n, 1); // 每轮权重 in {+1,-1}
    // 每块 4096 行：|Mb| <= 4096*2*2 = 16384 < 32767，不溢出
    const int BLK = 4096;
    const int16_t *base = X.data();
    const size_t stride = (size_t)d;
#ifdef PROFILE
    double tRnd = 0, tBuild = 0, tRed = 0, tEval = 0;
    clock_t c0;
#endif
    for (int tr = 0; tr < T3_ROUNDS; ++tr) {
#ifdef PROFILE
        c0 = clock();
#endif
        int S = 0;
        for (int i = 0; i < n; ++i) {
            int s = ((int)(rngNext() >> 40) & 1) ? 1 : -1;
            R[i] = (int16_t)s; S += s;
        }
#ifdef PROFILE
        tRnd += (double)(clock() - c0) / CLOCKS_PER_SEC; c0 = clock();
#endif
        // 1) M = sum_i r_i x_i x_i^T ：秩 1 更新，内层是 int16 的 axpy（8 路可向量化）
        memset(M.data(), 0, sizeof(int32_t) * dd);
        memset(Mb.data(), 0, sizeof(int16_t) * dd);        for (int i0 = 0; i0 < n; i0 += BLK) {
            const int i1 = (i0 + BLK < n) ? (i0 + BLK) : n;
            for (int i = i0; i < i1; ++i) {
                const int16_t *a = base + (size_t)i * stride;
                const int16_t sg = R[i];
                for (int s = 0; s < d; ++s) {
                    const int16_t as = a[s];
                    if (!as) continue;
                    const int16_t w = (int16_t)(sg * as);
                    int16_t *ms = &Mb[(size_t)s * stride];
                    for (int t = s; t < d; ++t) ms[t] = (int16_t)(ms[t] + w * a[t]);   // M 对称，只填上三角
                }
            }
            // 溢出前并回 int32
            if (i1 < n) {
                for (size_t z = 0; z < dd; ++z) { M[z] += (int32_t)Mb[z]; Mb[z] = 0; }
            }
        }
        for (size_t z = 0; z < dd; ++z) M[z] += (int32_t)Mb[z];
#ifdef PROFILE
        tBuild += (double)(clock() - c0) / CLOCKS_PER_SEC; c0 = clock();
#endif
        // 2) 统一取模一次，并把上三角镜像到下半（M 对称）
        for (int s = 0; s < d; ++s) {
            for (int t = s; t < d; ++t) {
                int16_t v = (int16_t)mod3((int)M[(size_t)s * stride + t]);
                M3[(size_t)s * stride + t] = v;
                M3[(size_t)t * stride + s] = v;
            }
        }
#ifdef PROFILE
        tRed += (double)(clock() - c0) / CLOCKS_PER_SEC; c0 = clock();
#endif
        // 3) t_j = x_j^T M x_j，与"无解"假设下的值比对
        for (int j = 0; j < n; ++j) {
            const int16_t *a = base + (size_t)j * stride;
            int sum = 0;
            for (int s = 0; s < d; ++s) {
                const int as = (int)a[s];
                if (!as) continue;
                const int16_t *ms = &M3[(size_t)s * stride];
                int p = 0;
                for (int t = 0; t < d; ++t) p += (int)ms[t] * (int)a[t];
                sum += as * (p % 3);
            }
            const int rj = (int)R[j];
            if (sum % 3 != mod3(S - rj + rj * (int)dq[j])) {
                int oi = -1;
                if (scanFor(j, oi)) {
                    int p = min(oi, j), q = max(oi, j);
                    printf("%d %d\n", p + 1, q + 1);
                    return;
                }
            }
        }
#ifdef PROFILE
        tEval += (double)(clock() - c0) / CLOCKS_PER_SEC;
#endif
    }
#ifdef PROFILE
    fprintf(stderr, "[prof] rnd=%.3f build=%.3f red=%.3f eval=%.3f\n", tRnd, tBuild, tRed, tEval);
#endif
    printf("-1 -1\n");
}

int main() {
    // 流式快速读入（不设固定缓冲上限）
    static char buf[1 << 20];
    size_t len = 0, pos = 0;
    bool eof = false;
    auto refill = [&]() -> bool {
        if (eof) return false;
        len = fread(buf, 1, sizeof(buf), stdin);
        pos = 0;
        if (len == 0) { eof = true; return false; }
        return true;
    };
    auto readInt = [&](long long &out) -> bool {
        for (;;) {
            while (pos < len) {
                char c = buf[pos];
                if ((c >= '0' && c <= '9') || c == '-') break;
                ++pos;
            }
            if (pos < len) break;
            if (!refill()) return false;
        }
        bool neg = false;
        if (buf[pos] == '-') { neg = true; ++pos; }
        long long v = 0;
        for (;;) {
            while (pos < len && buf[pos] >= '0' && buf[pos] <= '9') { v = v * 10 + (buf[pos] - '0'); ++pos; }
            if (pos < len) break;
            if (!refill()) break;
        }
        out = neg ? -v : v;
        return true;
    };
    long long tn, td, tk;
    if (!readInt(tn) || !readInt(td) || !readInt(tk)) abort();
    if (tn < 1 || td < 1 || tn > 200000 || td > 200) abort();
    if (tk != 2 && tk != 3) abort();
    n = (int)tn; d = (int)td; k = (int)tk;
    X.assign((size_t)n * (size_t)d, 0);
    for (size_t i = 0; i < (size_t)n * (size_t)d; ++i) {
        long long v;
        if (!readInt(v)) abort();
        if (v < 0) abort();
        X[i] = (int16_t)(v % k);
    }
    if (n < 2) { printf("-1 -1\n"); return 0; }
    if (n <= BRUTE_N && (long long)n * n * d <= 400000000LL) { solveBrute(); return 0; }
    if (k == 2) { solveK2(); return 0; }
    // dq_j = (x_j . x_j)^2 mod 3
    dq.assign((size_t)n, 0);
    for (int i = 0; i < n; ++i) {
        const int16_t *a = row(i);
        int self = 0;
        for (int t = 0; t < d; ++t) self += (int)a[t] * (int)a[t];
        self %= 3;
        dq[i] = (uint8_t)((self * self) % 3);
    }
    solveK3();
    return 0;
}
