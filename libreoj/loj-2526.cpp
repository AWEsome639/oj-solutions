// LOJ #2526 「HAOI2018」苹果树
//
// 题意：第 1 天长出根；此后每天在“当前树上所有还没长出过结点的分支”里
// 等概率随机选一条，在其上长出一个新结点。每个结点恰有两条（可区分的）分支。
// N 天后求树上“两两结点距离之和”的期望 E，输出 E * N! mod P。
//
// 建模：
//   第 d 天开始（已有 d-1 个结点）时，空分支数 = 2(d-1) - (d-2) = d，
//   所以全部生长历史的条数 = ∏_{d=2..N} d = N!（N=1 时视为 1 条），
//   且“一条历史”与“一棵给 N 个结点标上 1..N、沿根到叶严格递增的平面双分支树”
//   一一对应。于是 E * N! = Σ_{全部历史} D(树)，D = 距离和，全部是整数运算。
//
// 计数（D = Σ_{边 e} s_e * (N - s_e)，s_e 为 e 下方子树大小）：
//   对非根结点 c，设它出生于第 t 天、最终子树含 s 个结点。
//   从第 t 天起逐日观察：c 的子树有 a 个结点时，其内部空分支 a+1 条，外部空分支 k-a 条
//   （k 为当时总结点数），故每次选择“落进 c 的子树”的概率为 (a+1)/(k+1)。
//   s-1 次落入 + m 次落外（m = N-t-s+1）的任一具体排布的分子为
//      ∏_{a=1..s-1}(a+1) · ∏_{j=1..m}(t+j-2) = s! · (N-s-1)!/(t-2)!，
//   分母 ∏_{k=t..N-1}(k+1) = N!/t!。故
//      P = C(N-t, s-1) · s! (N-s-1)! t(t-1) / N!，
//   两边乘 N! 得到整数计数（因 t!/(t-2)! = t(t-1)）：
//      cnt[t][s] = C(N-t, s-1) · s! · (N-s-1)! · t(t-1)。
//   最终 ans = Σ_{s=1..N-1} ( Σ_{t=2..N-s+1} cnt[t][s] ) · s · (N-s)  mod P。
//
// 上式只含加法与乘法，不需要除法/逆元，故 P 不必是素数（P=1 时答案为 0）。
// 复杂度 O(N^2) 时间、O(N) 额外空间：按 t 从 N 递减滚动维护二项式系数第 N-t 行。

#include <cstdio>
#include <vector>

int main() {
    int N = 0;
    long long P = 0;
    if (std::scanf("%d %lld", &N, &P) != 2) return 1;
    if (P <= 1) { std::printf("0\n"); return 0; }  // 模 1（或非法 P）时答案恒为 0
    if (N <= 1) { std::printf("0\n"); return 0; }  // 只有一个结点，没有点对，答案为 0

    // 阶乘 mod P，下标 0..N（N <= 2000，long long 足够）
    std::vector<long long> fact(N + 1);
    fact[0] = 1 % P;
    for (int i = 1; i <= N; ++i)
        fact[i] = fact[i - 1] * static_cast<long long>(i) % P;

    std::vector<long long> acc(N + 1, 0);  // acc[s] = Σ_t cnt[t][s]
    std::vector<long long> row(N + 1, 0);  // 二项式系数第 N-t 行（滚动）
    row[0] = 1 % P;

    for (int t = N; t >= 2; --t) {
        const int nRow = N - t;                         // 当前行号 N-t
        for (int k = nRow; k >= 1; --k)                 // 帕斯卡递推，原地从高到低
            row[k] = (row[k] + row[k - 1]) % P;
        const long long tt = static_cast<long long>(t) * (t - 1) % P;  // t(t-1) mod P
        for (int si = 0; si <= nRow; ++si) {            // si = s-1，故 s <= N-t+1
            const int s = si + 1;
            const long long term =
                row[si] * fact[s] % P * fact[N - s - 1] % P * tt % P;
            acc[s] = (acc[s] + term) % P;
        }
    }

    long long ans = 0;
    for (int s = 1; s <= N - 1; ++s) {
        const long long w = static_cast<long long>(s) * (N - s) % P;  // s(N-s) mod P
        ans = (ans + acc[s] * w) % P;
    }
    std::printf("%lld\n", ans);
    return 0;
}
