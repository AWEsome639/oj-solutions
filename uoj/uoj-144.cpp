// UOJ #144 【UER #5】万圣节的糖果
// 标准 IO（附件只有 ex_candy*.in/out，无 xxx.h + grader.cpp，故必须有 main）
//
// 题意：把 1..n 分成 m 个有标号的非空堆，每堆按编号排序后相邻元素奇偶性不同，求方案数 mod 998244353。
//
// 记 O=ceil(n/2) 个奇数、E=floor(n/2) 个偶数。按值 1,2,...,n 依次放到某个堆里（新元素永远是该堆当前最大元），
// 于是只需知道每堆"末元素奇偶"：第 p 步（p 为奇数时放奇数）可选的堆 = 空堆 + 末元素为偶数的堆。
// 设 a=末元素为奇数的堆数、b=末元素为偶数的堆数、u=m-a-b=空堆数：
//   奇数步：u 种开新堆（→a+1），b 种合并到"末偶数"堆（→a+1,b-1）
//   偶数步：u 种开新堆（→b+1），a 种合并（→a-1,b+1）
// 故每个奇数步 a 必 +1，每个偶数步 b 必 +1；令 t=奇数步中合并的次数、s=偶数步中合并的次数，
// 则 a=O-s、b=E-t、u=m-(n-s-t)。"开新堆"的权重只与已开堆数有关 ⇒ 全部乘起来恒为 m!（所有堆非空时），
// 与合并/开堆的顺序无关。合并的权重可分离：第 j 个奇数步合并的权重 (j-1)-t_before，第 j 个偶数步合并的权重 j-s_before。
// 于是答案 = m! * sum_t A_O[t] * A_{E+1}[n-m-t]，其中
//   A_j[t] = A_{j-1}[t] + (j-t)*A_{j-1}[t-1]   （A_1=[1,0]，只保留权重>0 的项；A_{E+1} 即偶数步侧序列）
#include <cstdio>
#include <vector>

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    const long long MOD = 998244353;

    const int O = (n + 1) / 2;   // 奇数步数 = ceil(n/2)
    const int E = n / 2;         // 偶数步数 = floor(n/2)

    // build(steps) 返回 A_steps[]，下标 t = 合并次数
    auto build = [&](int steps) -> std::vector<long long> {
        std::vector<long long> A(steps + 1, 0);
        A[0] = 1;
        for (int j = 1; j <= steps; ++j) {
            int hi = (j < steps) ? j : steps;   // 至多 j 次合并，且不超过数组上界
            for (int t = hi; t >= 1; --t) {
                int w = j - t;                  // 第 j 步合并的权重 = (j-1)-(t-1)
                if (w <= 0) continue;
                A[t] = (A[t] + (long long)w * A[t - 1]) % MOD;
            }
        }
        return A;
    };

    std::vector<long long> oddSeq = build(O);
    std::vector<long long> evenSeq = build(E + 1);

    long long fact = 1;
    for (int i = 2; i <= m; ++i) fact = fact * (long long)i % MOD;

    const int need = n - m;
    long long sum = 0;
    for (int t = 0; t < (int)oddSeq.size(); ++t) {
        int u = need - t;
        if (u < 0 || u >= (int)evenSeq.size()) continue;
        sum = (sum + oddSeq[t] * evenSeq[u]) % MOD;
    }
    printf("%lld\n", sum * fact % MOD);
    return 0;
}
