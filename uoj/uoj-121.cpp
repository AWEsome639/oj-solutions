// UOJ #121 【NOI2013】向量内积
// 模型：随机子集 + "平方核" 判定（详见 uoj-121.md）
//   无解 <=> 所有 i!=j 的 (x_i . x_j) 在 mod k 下非零。
//   取随机子集 R，令 S = sum_{i in R} x_i (mod k)。
//     k=2: t_j = S . x_j = #{i in R : dot_ij = 1} (mod 2)，
//          若"无解"成立则 t_j = |R| - [j in R]，否则必有某个 j 不相等 -> 顺藤摸瓜找到 0 对。
//     k=3: 用二次特征 q_i = vec(x_i x_i^T)（F = d(d+1)/2 维），则 q_i . q_j = (x_i . x_j)^2 mod 3；
//          由于 0^2=0,1^2=2^2=1，"(dot)^2=1" <=> dot != 0。
//          t_j = (sum_{i in R} q_i) . q_j；"无解"成立时 t_j = |R| - [j in R] + [j in R]*dq_j。
//   每轮失手概率 <= 1/2（翻转最小反例对的归属即可翻转判定），T 轮后 <= 2^-T。
//   小 n 直接 O(n^2 d) 判定，确定性。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;

// 小规模走确定性暴力（n <= BRUTE_N）；测试时可用 -DBRUTE_N=0 强制走随机路径
#ifndef BRUTE_N
#define BRUTE_N 400
#endif

static const int T2 = 64;   // k=2 试次
static const int T3 = 22;   // k=3 试次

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
static vector<uint8_t> X;   // n*d, 已 mod k

static inline const uint8_t *row(int i) { return &X[(size_t)i * d]; }

// ---------- 暴力（确定性真值） ----------
static void solveBrute() {
    for (int i = 0; i < n; ++i) {
        const uint8_t *a = row(i);
        for (int j = i + 1; j < n; ++j) {
            const uint8_t *b = row(j);
            int s = 0;
            for (int t = 0; t < d; ++t) s += (int)a[t] * (int)b[t];
            if (s % k == 0) { printf("%d %d\n", i + 1, j + 1); return; }
        }
    }
    printf("-1 -1\n");
}

// 在候选集合 cand 中找 i != j 且 dot(x_i,x_j) % k == 0
static bool scanFor(int j, const vector<int> &cand, int &oi) {
    const uint8_t *b = row(j);
    for (size_t s = 0; s < cand.size(); ++s) {
        int i = cand[s];
        if (i == j) continue;
        const uint8_t *a = row(i);
        int acc = 0;
        for (int t = 0; t < d; ++t) acc += (int)a[t] * (int)b[t];
        if (acc % k == 0) { oi = i; return true; }
    }
    return false;
}

// ---------- k = 2: bitset ----------
static void solveK2() {
    const int W = (d + 63) >> 6;
    vector<uint64_t> A((size_t)n * W, 0);
    vector<uint8_t> dpar(n, 0);
    for (int i = 0; i < n; ++i) {
        const uint8_t *a = row(i);
        uint64_t *w = &A[(size_t)i * W];
        int s = 0;
        for (int t = 0; t < d; ++t) {
            if (a[t] & 1) { w[t >> 6] |= 1ULL << (t & 63); s ^= 1; }
        }
        dpar[i] = (uint8_t)s;   // x_i . x_i mod 2
    }
    vector<uint64_t> U(W);
    vector<int> inR(n), cand;
    for (int tr = 0; tr < T2; ++tr) {
        memset(U.data(), 0, sizeof(uint64_t) * W);
        int rcnt = 0;
        cand.clear();
        for (int i = 0; i < n; ++i) {
            int b = (int)rndBit();
            inR[i] = b;
            if (b) {
                ++rcnt; cand.push_back(i);
                const uint64_t *w = &A[(size_t)i * W];
                for (int t = 0; t < W; ++t) U[t] ^= w[t];
            }
        }
        if (rcnt == 0) {                       // 保证非空
            int i = (int)(rngNext() % (uint64_t)n);
            inR[i] = 1; ++rcnt; cand.push_back(i);
            const uint64_t *w = &A[(size_t)i * W];
            for (int t = 0; t < W; ++t) U[t] ^= w[t];
        }
        for (int j = 0; j < n; ++j) {
            const uint64_t *w = &A[(size_t)j * W];
            int par = 0;
            for (int t = 0; t < W; ++t) par ^= __builtin_popcountll(U[t] & w[t]) & 1;
            int want = ((rcnt - inR[j]) + inR[j] * (int)dpar[j]) & 1;  // "无解"假设下的值（含对角线项）
            if (par != want) {
                int oi = -1;
                if (scanFor(j, cand, oi)) {
                    int p = min(oi, j), q = max(oi, j);
                    printf("%d %d\n", p + 1, q + 1);
                    return;
                }
            }
        }
    }
    printf("-1 -1\n");
}

// ---------- k = 3: 平方核 ----------
static void solveK3() {
    const long long F = (long long)d * (d + 1) / 2;
    const long long total = (long long)n * F;
    vector<uint8_t> Q;
    bool haveQ = (total <= 120000000LL);       // <=120MB 才存
    if (haveQ) Q.assign((size_t)total, 0);
    vector<uint8_t> dq(n, 0);
    // 填 Q / dq
    vector<int> pa((size_t)F), pb((size_t)F);
    {
        int idx = 0;
        for (int a = 0; a < d; ++a)
            for (int b = a; b < d; ++b) { pa[idx] = a; pb[idx] = b; ++idx; }
    }
    for (int i = 0; i < n; ++i) {
        const uint8_t *a = row(i);
        int self = 0;
        for (int t = 0; t < d; ++t) self += (int)a[t] * (int)a[t];
        self %= 3;
        dq[i] = (uint8_t)((self * self) % 3);   // (x_i.x_i)^2 mod 3  == q_i . q_i
        if (haveQ) {
            uint8_t *q = &Q[(size_t)i * F];
            for (int t = 0; t < (int)F; ++t)
                q[t] = (uint8_t)(((int)a[pa[t]] * (int)a[pb[t]]) % 3);
        }
    }
    vector<uint8_t> U(haveQ ? (size_t)F : 0);
    vector<int> inR(n), cand;
    // 无 Q 时走 M = sum x_i x_i^T 的二次型路径
    vector<int> M;
    if (!haveQ) M.assign((size_t)d * d, 0);

    for (int tr = 0; tr < T3; ++tr) {
        int rcnt = 0;
        cand.clear();
        if (haveQ) {
            memset(U.data(), 0, U.size());
            for (int i = 0; i < n; ++i) {
                int b = (int)rndBit();
                inR[i] = b;
                if (!b) continue;
                ++rcnt; cand.push_back(i);
                const uint8_t *q = &Q[(size_t)i * F];
                for (int t = 0; t < (int)F; ++t) {
                    int v = (int)U[t] + (int)q[t];
                    if (v >= 3) v -= 3;
                    U[t] = (uint8_t)v;
                }
            }
            if (rcnt == 0) {
                int i = (int)(rngNext() % (uint64_t)n);
                inR[i] = 1; ++rcnt; cand.push_back(i);
                const uint8_t *q = &Q[(size_t)i * F];
                for (int t = 0; t < (int)F; ++t) {
                    int v = (int)U[t] + (int)q[t];
                    if (v >= 3) v -= 3;
                    U[t] = (uint8_t)v;
                }
            }
        } else {
            memset(M.data(), 0, sizeof(int) * (size_t)d * d);
            for (int i = 0; i < n; ++i) {
                int b = (int)rndBit();
                inR[i] = b;
                if (!b) continue;
                ++rcnt; cand.push_back(i);
                const uint8_t *a = row(i);
                for (int s = 0; s < d; ++s) {
                    if (!a[s]) continue;
                    int *ms = &M[(size_t)s * d];
                    for (int t = 0; t < d; ++t) ms[t] += (int)a[s] * (int)a[t];
                }
            }
            if (rcnt == 0) {
                int i = (int)(rngNext() % (uint64_t)n);
                inR[i] = 1; ++rcnt; cand.push_back(i);
                const uint8_t *a = row(i);
                for (int s = 0; s < d; ++s) {
                    if (!a[s]) continue;
                    int *ms = &M[(size_t)s * d];
                    for (int t = 0; t < d; ++t) ms[t] += (int)a[s] * (int)a[t];
                }
            }
        }
        for (int j = 0; j < n; ++j) {
            long long sum = 0;
            if (haveQ) {
                const uint8_t *q = &Q[(size_t)j * F];
                for (int t = 0; t < (int)F; ++t) sum += (int)U[t] * (int)q[t];
            } else {
                const uint8_t *a = row(j);
                for (int s = 0; s < d; ++s) {
                    if (!a[s]) continue;
                    const int *ms = &M[(size_t)s * d];
                    long long part = 0;
                    for (int t = 0; t < d; ++t) part += (long long)ms[t] * a[t];
                    sum += part * a[s];
                }
            }
            int t = (int)(sum % 3);
            int want = (rcnt - inR[j]) % 3;
            if (inR[j]) want = ((want + dq[j]) % 3 + 3) % 3;
            if (t != want) {
                int oi = -1;
                if (scanFor(j, cand, oi)) {
                    int p = min(oi, j), q2 = max(oi, j);
                    printf("%d %d\n", p + 1, q2 + 1);
                    return;
                }
            }
        }
    }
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
    X.assign((size_t)n * d, 0);
    for (size_t i = 0; i < (size_t)n * d; ++i) {
        long long v;
        if (!readInt(v)) abort();
        if (v < 0) abort();
        X[i] = (uint8_t)(v % k);
    }
    if (n < 2) { printf("-1 -1\n"); return 0; }
    if (n <= BRUTE_N && (long long)n * n * d <= 400000000LL) { solveBrute(); return 0; }
    if (k == 2) solveK2(); else solveK3();
    return 0;
}
