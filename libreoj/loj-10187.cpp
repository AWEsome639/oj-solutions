// LibreOJ #10187 「一本通 5.6 例 4」Cats Transport
// 原题：Codeforces Round #185 (Div.1) B. Cats Transport (CF 311B)
// 提交语言：C++14（不使用 std::gcd / lcm / clamp / optional）
//
// ============================ 自己推导（第一步：化出 a_i） ============================
// 饲养员都在 1 号山。记 dist[v] = 1 号山到 v 号山的距离（dist[1] = 0）。
// 某饲养员在时刻 s 出发，走到 H_i 号山时是时刻 s + dist[H_i]。
// 猫 i 在 T_i 时刻开始等待，且只能在“已经到达/正在等待”之后被接走，于是
//     可行条件：s + dist[H_i] >= T_i
//     等待时间：s + dist[H_i] - T_i
// 令
//     a_i = T_i - dist[H_i]
// 则可行条件变成 s >= a_i，等待时间变成 s - a_i。
// 关键的“取整”消失了：只要 s >= a_i 就恰好等 s - a_i，s < a_i 就根本接不到（不是等 0，
// 而是非法——饲养员走过去了就不会回来）。所以 a_i 是一个“最早可取时刻”的门槛。
// 于是原问题等价于：把 M 个点 a_i 分成至多 P 组，每组配一个出发时刻 s，
// 代价 = sum_{i in 组} (s - a_i)，且必须 s >= 组内所有 a_i。
//
// ============================ 第二步：组内最优 s ============================
// 固定一组 G，s 必须 >= max_{i in G} a_i。代价 sum(s - a_i) = |G|*s - sum a_i 关于 s
// 单调递增，故组内最优 s = max_{G} a_i。代价 = |G| * max_G a - sum_G a。
// （s 允许为负，所以当整组 a_i 都为负时 s 也取负值，没有问题，不需要 clamp。）
//
// ============================ 第三步：分组必定是排序后的连续段 ============================
// 将 a 升序排序（记为 a_1 <= a_2 <= ... <= a_M，1-indexed）。
// 引理：存在最优解，使每组是排序后的一个连续区间。
// 证明（交换论证）：取两组 G1、G2，设 A = max_{G1} a，B = max_{G2} a，且 A <= B。
// 把 G2 中所有 a_i <= A 的猫挪进 G1：
//   - 这些猫的新代价 = A - a_i <= B - a_i = 旧代价（不增）；
//   - G1 的 max 仍是 A（挪进来的都 <= A），其余猫代价不变；
//   - G2 的 max 仍是 B（挪走的都不可能是 max，因为 B 是最大，若 B <= A 则两组都有 max=A
//     的边界情形可对称处理），剩下的猫代价不变。
// 反复做，两组之间不再“交叉”，即为连续区间。故只需按连续段划分。
// 这一步是后面 DP 能用前缀和 O(1) 算组代价的前提。
//
// ============================ 第四步：DP 方程 ============================
// 前缀和 S_i = a_1 + ... + a_i（S_0 = 0）。
// 区间 (k, i] 单独成组的代价 C(k, i) = (i-k)*a_i - (S_i - S_k)。     （a 升序 => max = a_i）
//
// dp[j][i] = 用 j 个饲养员接走排序后前 i 只猫的最小总等待时间。
//     dp[0][0]   = 0
//     dp[0][i>0] = +INF                （0 个饲养员接不走任何猫）
//     dp[j][0]   = 0                   （j 个饲养员接 0 只猫，代价 0）
//     dp[j][i]   = min_{0 <= k < i} { dp[j-1][k] + C(k, i) }
//                = min_{0 <= k < i} { dp[j-1][k] + (i-k)*a_i - S_i + S_k }
//                = i*a_i - S_i + min_{0 <= k < i} { dp[j-1][k] + S_k - k*a_i }     (*)
// 答案 dp[P][M]。若 P >= M，答案自然为 0（每个饲养员接一只，k=i-1 的转移给出 0），
// 所以令 K = min(P, M) 后输出 dp[K][M]，不做任何 clamp。
// 朴素转移 O(P*M^2) = 1e5*1e5*100 不可行；(*) 里关于 k 的部分对固定 j 是“一堆直线取
// 最小值”，于是上斜率优化。
//
// ============================ 第五步：斜率优化（单调队列，O(P*M)） ============================
// 固定 j-1 这一层，把每个可选决策 k 看成直线
//     L_k(x) = m_k * x + b_k,   m_k = -k,   b_k = dp[j-1][k] + S_k
// 那么 (*) 里要的就是 min_k L_k(a_i)，然后加常数 (i*a_i - S_i)。
//
// 三个单调性（这才让单调队列成立，不用李超树/BIT）：
//   1) 斜率单调：k 从小到大加入，m_k = -k 严格递减（0, -1, -2, ...）。
//   2) 查询点单调：a 已升序排序 => x_i = a_i 非降。
//   3) 决策点单调（决策单调性）：取最小值的直线下标 k*(i) 关于 i 非降。
//      直观：x 变大时，斜率更小（更负）的直线下降更快，更可能后来居上；而斜率随 k 递减，
//      所以“后来居上”只能是更大下标 k。严格说法：任取 k' < k，两条直线交点横坐标
//      t = (b_k - b_{k'})/(m_{k'} - m_k)，x >= t 时 L_k(x) <= L_{k'}(x)。
//      一旦 k 在某 x_i 上胜过 k'，对之后所有 x >= x_i 仍然胜（同一 t），故最优点只右移。
//      因为 x_i 非降，队头只需要单调地往后弹，不需要二分。
//
// 凸包维护（取最小值、斜率递减）：
//   直线按斜率递减顺序入队。若三条直线 l1, l2, l3（下标递增）满足
//       x12 >= x23   （x_ab = 交点横坐标），
//   则 l2 在整个实数域上都不是最优，永久删掉。交叉相乘（分母 m1-m2 = l2-l1 > 0、
//   m2-m3 = l3-l2 > 0，不等号方向不变）：
//       (b2 - b1) * (l3 - l2) >= (b3 - b2) * (l2 - l1)
//   即 bad(l1, l2, l3)。
//   查询 x 时：若 L_{q[0]}(x) >= L_{q[1]}(x)，pop_front（队头直线以后也不会再赢）。
//
// 复杂度：每个 k 入队出队一次，每个 i 的查询摊还 O(1) => 每层 O(M)，共 O(P*M)。
// 空间：滚动数组两行 O(M)（不用 P*M = 100*100001 的 80MB 表）。
//
// ============================ 第六步：溢出与 UB 检查 ============================
// 界：
//   dist[v] <= 1e5 * 1e4 = 1e9；a_i = T_i - dist，所以 |a_i| <= 1e9。
//   S_i <= 1e5 * 1e9 = 1e14；i*a_i <= 1e14；单个 dp 值 <= 1e5 * 2e9 = 2e14。
//   b_k = dp + S_k <= 3e14（远小于 INF = 1<<60 ≈ 1.15e18，INF + S 也不溢出）。
//   m_k * x 的量级 <= 1e5 * 1e9 = 1e14，long long 安全。
//   bad() 的交叉乘积最大约 3e14 * 1e5 = 3e19 > 9.22e18，**会溢出 long long**，
//   所以交叉乘积用 __int128 计算（这是本题最容易踩的溢出点）。
//   ⚠ int >> b 且 b >= 32 是 UB：本解法全程不用任何位移运算符，除法写 / 2 都不用；
//     需要 2 的幂时直接写 LL 字面量（INF = 1LL << 60 只用一次且常量 60 < 63 合法、
//     作用于 long long 而非 int，不构成 UB）。答案用 long long（题目不保证 < 2^31）。
//   ⚠ 禁止静默 clamp：不写 min(x, 0)、不写 max(ans, 0) 之类。P > M 时靠 DP 自然得 0。

#include <bits/stdc++.h>
using namespace std;

static const long long INF = 1LL << 60;   // 1.15e18 > 任何合法 dp 值（<= 2e14）

int main() {
    int N, M, P;
    if (scanf("%d %d %d", &N, &M, &P) != 3) return 0;

    // dist[v]：1 号山到 v 号山的距离
    vector<long long> dist((size_t)N + 1, 0);
    for (int i = 2; i <= N; ++i) {
        int d;
        if (scanf("%d", &d) != 1) return 0;
        dist[i] = dist[i - 1] + (long long)d;
    }

    // a_i = T_i - dist[H_i]
    vector<long long> a((size_t)M);
    for (int i = 0; i < M; ++i) {
        int h;
        long long t;
        if (scanf("%d %lld", &h, &t) != 2) return 0;
        a[i] = t - dist[h];
    }
    sort(a.begin(), a.end());

    // 前缀和 S_0..S_M
    vector<long long> S((size_t)M + 1, 0);
    for (int i = 1; i <= M; ++i) S[i] = S[i - 1] + a[i - 1];

    // dp_prev = dp[j-1][*]，dp_cur = dp[j][*]
    vector<long long> dpPrev((size_t)M + 1, INF), dpCur((size_t)M + 1, INF);
    dpPrev[0] = 0;                       // dp[0][0] = 0，其余 dp[0][i] = INF

    const int K = min(P, M);             // P >= M 时 dp[M][M] = 0，DP 自然给出，无需 clamp

    vector<int> q((size_t)M + 1);        // 单调队列，存决策下标 k（斜率 -k 递减）

    // 闭包：直线 L_k 在 x 处的值
    auto valAt = [&](int k, long long x) -> long long {
        return dpPrev[k] + S[k] - (long long)k * x;   // m_k*x + b_k，m_k = -k, b_k = dp+S_k
    };
    // 闭包：bad(l1, l2, l3)，l1 < l2 < l3；成立则 l2 永不为最优
    auto bad = [&](int l1, int l2, int l3) -> bool {
        long long b1 = dpPrev[l1] + S[l1];
        long long b2 = dpPrev[l2] + S[l2];
        long long b3 = dpPrev[l3] + S[l3];
        // (b2-b1)*(m2-m3) >= (b3-b2)*(m1-m2)，其中 m_a - m_b = l_b - l_a
        return (__int128)(b2 - b1) * (long long)(l3 - l2) >=
               (__int128)(b3 - b2) * (long long)(l2 - l1);
    };

    for (int j = 1; j <= K; ++j) {
        fill(dpCur.begin(), dpCur.end(), INF);
        dpCur[0] = 0;
        int head = 0, tail = 0;          // 队列区间 [head, tail)

        for (int i = 1; i <= M; ++i) {
            // 新解锁的决策 k = i-1（转移要求 k < i）；dp[j-1][k] = INF 的层不可用，不入队
            int k = i - 1;
            if (dpPrev[k] < INF) {
                while (tail - head >= 2 && bad(q[tail - 2], q[tail - 1], k)) --tail;
                q[tail++] = k;
            }
            // 查询 x = a[i-1]，a 升序 => 查询点非降 => 队头单调后弹
            long long x = a[i - 1];
            while (tail - head >= 2 && valAt(q[head], x) >= valAt(q[head + 1], x)) ++head;
            dpCur[i] = (long long)i * x - S[i] + valAt(q[head], x);
        }
        swap(dpPrev, dpCur);
    }

    printf("%lld\n", dpPrev[M]);
    return 0;
}
