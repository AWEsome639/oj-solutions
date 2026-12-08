// UOJ #692 【UR #23】民意调查
// 题意：给定 n 个正整数 a_i（1<=a_i<=V<=800, n<=70），统计大小为奇数的非空子集个数，
//       满足 subset 的平均数 < 中位数（中位数按数值排序后取中间那个）。
// 做法：排序后枚举中位数所在下标 i（0-index），奇数集合大小 2k+1，
//       必是「i 左侧选 k 个 + a_i + i 右侧选 k 个」。设左侧和 sL、右侧和 sR，
//       条件 sum < (2k+1)*a_i  <=>  sL + sR < 2k*a_i。
//       前缀 DP pre[i][k][s] = a[0..i-1] 中选 k 个和为 s 的方案数（对每个 i 都存下），
//       后缀 DP 在倒序扫描时增量维护；每个 i 对后缀做一遍前缀和，单点查询答案。
//       时间 O(n^2 V)，空间 O(n^2 V)（约 90MB）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

static const int MOD = 998244353;

static int n, V;
static int a[80];

// 一块 DP 里第 k 个子块（k 个元素、和 0..k*V）的起始偏移
static inline size_t start_of(size_t base, int k) {
    if (k <= 0) return base;
    return base + (size_t)V * ((size_t)(k - 1) * (size_t)k / 2) + (size_t)k;
}

int main() {
    if (scanf("%d %d", &n, &V) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) return 0;
    }
    std::sort(a, a + n);

    int K = (n - 1) / 2;                    // 每侧最多选几个（n<=2 时为 0，循环自然给出 0，无需特判）

    // ---------- 前缀 DP 表（对每个前缀长度 i=0..n 都保存一份） ----------
    std::vector<size_t> base((size_t)n + 1);
    size_t total = 0;
    for (int i = 0; i <= n; ++i) {
        base[i] = total;
        int km = std::min(i, K);
        for (int k = 0; k <= km; ++k) total += (size_t)k * V + 1;
    }
    std::vector<int> pre(total, 0);
    pre[start_of(base[0], 0)] = 1;          // 空前缀：选 0 个、和 0，一种方案

    for (int i = 1; i <= n; ++i) {
        int x = a[i - 1];
        int km = std::min(i, K), kp = std::min(i - 1, K);
        for (int k = 0; k <= km; ++k) {
            size_t cur = start_of(base[i], k);
            int lim = k * V;
            if (k <= kp) {                  // 不选集：从同 k 的上一前缀继承
                memcpy(&pre[cur], &pre[start_of(base[i - 1], k)],
                       sizeof(int) * (size_t)(lim + 1));
            } else {
                memset(&pre[cur], 0, sizeof(int) * (size_t)(lim + 1));
            }
            if (k >= 1 && k - 1 <= kp) {    // 选集：从 k-1、和 s-x 转移
                size_t pv = start_of(base[i - 1], k - 1);
                int limc = (k - 1) * V;
                int hi = std::min(lim, limc + x);
                for (int s = x; s <= hi; ++s) {
                    int v = pre[pv + (s - x)];
                    if (v) {
                        int t = pre[cur + s] + v;
                        pre[cur + s] = (t >= MOD) ? (t - MOD) : t;
                    }
                }
            }
        }
    }

    // ---------- 后缀 DP（倒序增量维护） + 每个 i 的前缀和 ----------
    size_t totK = 0;
    for (int k = 0; k <= K; ++k) totK += (size_t)k * V + 1;
    std::vector<int> suf(totK, 0), cum(totK, 0);
    suf[start_of(0, 0)] = 1;

    long long ans = 0;
    for (int i = n - 1; i >= 0; --i) {
        int jcnt = n - 1 - i;               // i 右侧元素个数
        int kk = std::min(jcnt, K);

        // 后缀 DP 的 k 维前缀和（k=0..kk 才可能被查询）
        for (int k = 0; k <= kk; ++k) {
            int lim = k * V;
            int* cs = &cum[start_of(0, k)];
            int* ss = &suf[start_of(0, k)];
            int acc = 0;
            for (int s = 0; s <= lim; ++s) {
                acc += ss[s];
                if (acc >= MOD) acc -= MOD;
                cs[s] = acc;
            }
        }

        int ilim = std::min(i, K);
        for (int k = 1; k <= ilim && k <= kk; ++k) {
            size_t fb = start_of(base[i], k);
            int limL = k * V;
            int thr = 2 * k * a[i] - 1;     // 需要 sR <= thr - sL
            int* cs = &cum[start_of(0, k)];
            long long acc = 0;
            for (int sL = 0; sL <= limL; ++sL) {
                int t = thr - sL;
                if (t < 0) break;           // sL 递增，后面都为负
                int cL = pre[fb + sL];
                if (cL) {
                    int cR = (t >= limL) ? cs[limL] : cs[t];  // 后缀和同样 <= k*V
                    acc += (long long)cL * cR % MOD;
                }
            }
            ans += acc % MOD;
        }
        ans %= MOD;

        // 把 a[i] 加入后缀（下一轮 i-1 的后缀为 a[i..n-1]）
        int x = a[i];
        int knew = std::min(K, n - i);
        for (int k = knew; k >= 1; --k) {
            int lim = k * V;
            int* cur = &suf[start_of(0, k)];
            int* pv = &suf[start_of(0, k - 1)];
            int limc = (k - 1) * V;
            int hi = std::min(lim, limc + x);
            for (int s = hi; s >= x; --s) {
                int v = pv[s - x];
                if (v) {
                    int t = cur[s] + v;
                    cur[s] = (t >= MOD) ? (t - MOD) : t;
                }
            }
        }
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
