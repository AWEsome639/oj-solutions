// UOJ #385  ATHAZA
//
// 题意（严格按题面）：
//   a,b,c,d,e 为 5 个 0..n-1 的排列（两两独立输入，均是排列）。
//   t_i = #{ j | 0 <= j < i, a_j<a_i, b_j<b_i, c_j<c_i, d_j<d_i, e_j<e_i }
//   answer = XOR_{i=0}^{n-1} ( i * t_i )     // 输出 **一个** 数（题面"n 个数"是笔误，见 .md）
//
// 本质：位置序 + 5 维值序 = 6 维支配计数（n <= 1e6, 10s, 1G）。
// 本文件是 O(n^2) 定义式直接实现：
//   - 对 n <= 3000 的样例/对拍完全够用，且是"定义式真值器"本身；
//   - 对 n = 1e6 的官方满规模组无法在 10s 内跑完（见 .md 的验收结论），
//     故故意在 n > LIMIT 时 abort()，绝不假装通过（硬约束②）。
//
// 编译：g++ -O2 -std=c++14 -Wall -Wextra -o uoj-385 uoj-385.cpp

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>

static const int LIMIT = 20000;  // 本实现可承受的最大 n（O(n^2)）

// ---------- 快速读入（题面 n=1e6 时输入约 34MB，必须 fread） ----------
static char *ibuf;
static size_t ipos, ilen;

static void initIn() {
    size_t cap = 1u << 22;
    ibuf = (char *)malloc(cap);
    if (!ibuf) { fprintf(stderr, "OOM input buf\n"); abort(); }
    ilen = 0;
    ipos = 0;
    size_t got;
    while ((got = fread(ibuf + ilen, 1, cap - ilen, stdin)) > 0) {
        ilen += got;
        if (ilen == cap) {
            char *nb = (char *)realloc(ibuf, cap * 2);
            if (!nb) { fprintf(stderr, "OOM input buf grow\n"); abort(); }
            ibuf = nb;
            cap *= 2;
        }
    }
    if (ilen == 0) { fprintf(stderr, "empty input\n"); abort(); }
}

static int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ++ipos;
    if (ipos >= ilen) { fprintf(stderr, "unexpected EOF\n"); abort(); }
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x;
}

int main() {
    initIn();
    int n = readInt();
    if (n < 1) { fprintf(stderr, "bad n=%d\n", n); abort(); }
    if (n > LIMIT) {
        // 硬约束②：超出本实现能力就 abort，绝不静默输出错误答案
        fprintf(stderr, "n=%d exceeds this O(n^2) implementation's limit (%d); abort\n", n, LIMIT);
        abort();
    }

    std::vector<uint32_t> v(5u * (size_t)n);
    std::vector<char> seen((size_t)n);
    for (int k = 0; k < 5; ++k) {
        memset(seen.data(), 0, (size_t)n);
        for (int i = 0; i < n; ++i) {
            int x = readInt();
            if (x < 0 || x >= n) { fprintf(stderr, "value %d out of range at dim %d pos %d\n", x, k, i); abort(); }
            if (seen[x]) { fprintf(stderr, "dim %d is not a permutation (dup %d)\n", k, x); abort(); }
            seen[x] = 1;
            v[(size_t)k * n + i] = (uint32_t)x;
        }
    }

    const uint32_t *A = v.data();
    const uint32_t *B = A + n;
    const uint32_t *C = B + n;
    const uint32_t *D = C + n;
    const uint32_t *E = D + n;

    std::vector<uint32_t> t((size_t)n, 0);

    // 定义式：枚举 j < i，五个严格不等式全成立才 +1。
    // 按 j 外层扫描，i 内层连续，五个数组顺序访问，缓存友好。
    for (int j = 0; j + 1 < n; ++j) {
        const uint32_t aj = A[j], bj = B[j], cj = C[j], dj = D[j], ej = E[j];
        for (int i = j + 1; i < n; ++i) {
            if (aj < A[i] && bj < B[i] && cj < C[i] && dj < D[i] && ej < E[i]) ++t[i];
        }
    }

    uint64_t ans = 0;
    for (int i = 0; i < n; ++i) ans ^= (uint64_t)i * (uint64_t)t[i];

    printf("%llu\n", (unsigned long long)ans);
    return 0;
}
