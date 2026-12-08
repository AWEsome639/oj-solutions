// UOJ #1070 【UER #13】双料高级特工（alt version）
// 传统题：标准输入输出，输出单个整数（异或压缩输出）。
//
// 题意：密码为长度 m、元素在 {1..n} 的单调不降序列 <=> 计数向量 c_i = i 出现次数，
//       c_i >= 0, sum c_i = m。t_i in {0,1,2} 表示 c_i 与 c_{i+1} 的 </=/>。
//       f(t) = 满足 t 的 c 的方案数 mod p；h(t) = sum_i 3^{i-1} t_i（即 t 的三进制编码）；
//       输出 XOR_{t} ( h(t) * (f(t) + h(t)) )。
//
// 本实现：枚举全部 3^{n-1} 个 t，对每个 t 做 (当前值 v, 已用和 s) 的 DP 计数。
// 复杂度 O(3^{n-1} * n * m^2)，因此只适用于 m 较小的数据（样例 1/2/3）。
// 样例 4（n=15, m=1000）模式数 3^14 太大，该实现会超时；满分解法未完成。
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <vector>

int main() {
    long long n = 0, m = 0;
    unsigned long long p = 0;
    if (scanf("%lld %lld %llu", &n, &m, &p) != 3) return 0;
    if (n < 2) { printf("0\n"); return 0; }

    const int N = (int)n;
    const int M = (int)m;
    // 该暴力实现只在 m 不太大时可行（内存 (M+1)^2）
    if (M > 3000) {
        // 无法在本实现下求解：按题意仍需输出，但此处不具备正确算法，直接返回。
        // （正式提交请勿使用该分支。）
        printf("0\n");
        return 0;
    }

    const int W = M + 1;
    std::vector<unsigned int> dp((size_t)W * W, 0), ndp((size_t)W * W, 0);
    std::vector<unsigned int> pre((size_t)W * W, 0);

    unsigned long long total_patterns = 1;
    for (int i = 0; i < N - 1; ++i) total_patterns *= 3ULL;

    int t[16];
    unsigned long long ans = 0;

    for (unsigned long long k = 0; k < total_patterns; ++k) {
        // 解码三进制：t[i] = 第 i 位（t_1 是低位），h(t) = k
        unsigned long long kk = k;
        for (int i = 0; i < N - 1; ++i) { t[i] = (int)(kk % 3); kk /= 3; }

        // 第 1 个位置：dp[v][s] = 1 iff s == v
        std::memset(&dp[0], 0, sizeof(unsigned int) * dp.size());
        for (int v = 0; v <= M; ++v) dp[(size_t)v * W + v] = 1u % (unsigned int)p;

        for (int i = 1; i < N; ++i) {
            // pre[v][s] = sum_{u <= v} dp[u][s]
            for (int s = 0; s <= M; ++s) {
                unsigned int acc = 0;
                for (int v = 0; v <= M; ++v) {
                    acc += dp[(size_t)v * W + s];
                    if (acc >= p) acc -= (unsigned int)p;
                    pre[(size_t)v * W + s] = acc;
                }
            }
            std::memset(&ndp[0], 0, sizeof(unsigned int) * ndp.size());
            int rel = t[i - 1];
            for (int s = 0; s <= M; ++s) {
                for (int v = 0; v <= M; ++v) {
                    int rem = s - v;
                    if (rem < 0) continue;
                    unsigned int val;
                    if (rel == 1) {                    // c_i = c_{i+1}
                        val = dp[(size_t)v * W + rem];
                    } else if (rel == 0) {             // c_i < c_{i+1}: u < v
                        val = (v == 0) ? 0u : pre[(size_t)(v - 1) * W + rem];
                    } else {                            // c_i > c_{i+1}: u > v
                        unsigned int tot = pre[(size_t)M * W + rem];
                        unsigned int le = pre[(size_t)v * W + rem];
                        val = (tot >= le) ? (tot - le) : (tot + (unsigned int)p - le);
                    }
                    ndp[(size_t)v * W + s] = val;
                }
            }
            dp.swap(ndp);
        }

        unsigned long long f = 0;
        for (int v = 0; v <= M; ++v) f += dp[(size_t)v * W + M];
        f %= p;

        ans ^= (unsigned long long)k * ((f + (unsigned long long)k));
    }

    printf("%llu\n", ans);
    return 0;
}
