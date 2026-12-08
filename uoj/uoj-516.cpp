// UOJ #516 【美团杯2020测试赛】子序列
// s_i = c_i s_{i-1}[1] c_i ... s_{i-1}[m] c_i  =>  s_n 关于中点 c_1 左右对称,
// 剥掉中点后两侧都是 "c_2..c_n 如此操作" 的结果:  W_d = W_{d+1} c_d W_{d+1}, W_n = c_n.
// 统计本质不同子序列的状态 (dp, h[c]) 对追加字符是线性的 =>
// 每层做一次矩阵复合 M <- M * C(c_d) * M, 从后往前倍增.  O(n * K^3), K <= 26.
#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
typedef unsigned long long u64;
typedef unsigned int u32;
static const u32 MOD = 998244353u;

static int K, dim;

static void mul(const u32 *A, const u32 *B, u32 *C) {
    for (int i = 0; i < dim; i++) {
        for (int j = 0; j < dim; j++) {
            const u32 *pa = A + (size_t)i * dim;
            const u32 *pb = B + j;
            u64 a0 = 0, a1 = 0;
            int k = 0;
            for (; k + 1 < dim; k += 2) {
                a0 += (u64)pa[k] * pb[(size_t)k * dim];
                a1 += (u64)pa[k + 1] * pb[(size_t)(k + 1) * dim];
                if ((k & 7) == 6) { a0 %= MOD; a1 %= MOD; }
            }
            for (; k < dim; k++) a0 += (u64)pa[k] * pb[(size_t)k * dim];
            C[(size_t)i * dim + j] = (u32)((a0 + a1) % MOD);
        }
    }
}

int main() {
    int n;
    static char s[4005];
    if (scanf("%d", &n) != 1) return 0;
    if (scanf("%4000s", s) != 1) return 0;
    if (n <= 0) { printf("0\n"); return 0; }
    int id[26];
    memset(id, -1, sizeof(id));
    K = 0;
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        if (c < 0 || c > 25) { printf("0\n"); return 0; }
        if (id[c] < 0) id[c] = K++;
    }
    dim = K + 1;  // 0 = dp(含空串), 1+c = h[c] (以 c 结尾的本质不同非空子序列数)

    vector<u32> M((size_t)dim * dim, 0), T((size_t)dim * dim, 0), R((size_t)dim * dim, 0);

    // M = 单字符 s[n-1] 的转移矩阵
    {
        int hc = 1 + id[s[n - 1] - 'a'];
        for (int i = 0; i < dim; i++) M[(size_t)i * dim + i] = 1;
        M[0] = 2 % MOD;
        M[(size_t)0 * dim + hc] = MOD - 1;
        M[(size_t)hc * dim + 0] = 1;
        M[(size_t)hc * dim + hc] = 0;
    }

    for (int i = n - 2; i >= 0; i--) {
        int hc = 1 + id[s[i] - 'a'];
        // T = M * C(c):  C 只有三处非单位行
        for (int r = 0; r < dim; r++) {
            const u32 *mr = &M[(size_t)r * dim];
            u32 *tr = &T[(size_t)r * dim];
            for (int j = 0; j < dim; j++) tr[j] = mr[j];
            u32 m0 = mr[0];
            tr[0] = (u32)((2ULL * m0 + mr[hc]) % MOD);
            tr[hc] = (u32)((MOD - m0) % MOD);
        }
        mul(T.data(), M.data(), R.data());  // R = T * M
        M.swap(R);
    }
    u32 ans = (u32)((M[0] + MOD - 1ULL) % MOD);
    printf("%u\n", ans);
    return 0;
}
