// LOJ #3706 「ZJOI2022」树
//
// 题意：对每个 n in [2,N]，统计 (T1,T2) 的方案数，其中
//   T1: 根为 1，p(i) in [1,i-1] (i>=2)；T2: 根为 n，q(i) in [i+1,n] (i<=n-1)；
//   且对每个 i：i 在 T1 中是叶子  <=>  i 在 T2 中是非叶子。
// 输出 n=2..N 各一行，答案对任意 M (10 <= M <= 2^30，可合数) 取模。
//
// 算法（O(N^3)，纯加法/乘法，不做除法 => 与 M 是否素数无关）：
// 1) 记 leaf(T) 为叶子集，则条件等价于 image(p) 与 image(q) 恰好划分 [n]：
//    i 是 T1 叶子 <=> i 不属于 image(p)；"非叶子" <=> 属于 image。
//    故条件 <=> i 不属于 image(p) 与 i 不属于 image(q) 恰有一个成立。
// 2) 令 a_i=[i 不属于 image(p)]（T1 叶子）, b_i=[i 不属于 image(q)]，则
//    条件 <=> Π_i (a_i + b_i - 2 a_i b_i) = 1，否则为 0。
//    展开后每个点 i 取三种标记之一：
//      A: i 不属于 image(p)（系数 +1）  B: i 不属于 image(q)（+1）  C: 两者（-2）
//    给定标记后 T1、T2 独立，方案数分别是一个乘积：
//      T1: Π_{j=2..n} #{i<j : mark(i)=B}   （B 点才允许当 T1 的父亲）
//      T2: Π_{j=1..n-1} #{i>j : mark(i)=A} （A 点才允许当 T2 的父亲）
//    所以 Ans_n = Σ_标记 (-2)^{|C|} * 上述两个乘积。
// 3) 顺扫 i=1..N 的 DP：状态 (b, a)
//      b = [1,i] 中标记 B 的个数（= 当前可当父亲的数量，供 i+1.. 用）
//      a = [i+1,n] 中标记 A 的个数（右侧还可当父亲的数量）
//    对"中间的"点 i+1（3 <= i+1 <= n-1）三种标记转移（乘上该点的两个因子）：
//      B: b*a, 状态 (b+1, a)      A: b*(a-1), 状态 (b, a-1)      C: -2*b*a, 状态 (b, a)
//    i=1 必须是 B、i=n 必须是 A（否则对应乘积为 0），故初始 g[1][1][a]=a (a=1..N-1)，
//    而 Ans_n = Σ_b b * g[n-1][b][1]（此时 a=1 表示只剩 n 是 A）。
//    注意该 DP 与 n 无关：一次 run 到 N 即可同时得到所有 n 的答案。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 502;
static ll G[2][MAXN][MAXN];      // 滚动数组
static int N;
static ll M;

int main() {
    if (scanf("%d %lld", &N, &M) != 2) return 0;
    if (N < 2) return 0;

    int cur = 0;
    // 初始：只有 1 号点，标记必为 B；a = [2,n] 中 A 的个数，权重 a 即 q(1) 的选择数
    for (int a = 1; a <= N - 1; ++a) G[cur][1][a] = (ll)a % M;

    for (int i = 1; i <= N - 1; ++i) {        // 已处理 1..i，n = i+1 的答案在此刻读出
        ll ans = 0;
        for (int b = 1; b <= i; ++b) {
            ll v = G[cur][b][1];
            if (!v) continue;
            ans = (ans + (ll)(b % M) * v) % M;   // 乘上 n 号点作为 T1 子节点的父亲选择数 b
        }
        printf("%lld\n", ans % M);
        if (i == N - 1) break;

        int nxt = cur ^ 1;
        // 清空将写入的区域：b in [1, i+1], a in [0, N-i]
        for (int b = 1; b <= i + 1; ++b)
            memset(G[nxt][b], 0, sizeof(ll) * (size_t)(N - i + 1));
        for (int b = 1; b <= i; ++b) {
            for (int a = 0; a <= N - i; ++a) {
                ll v = G[cur][b][a];
                if (!v) continue;
                ll ba = v * b % M * a % M;                 // 该点作为"中间点"的两个因子之积
                G[nxt][b + 1][a] = (G[nxt][b + 1][a] + ba) % M;                 // 标记 B
                G[nxt][b][a] = (G[nxt][b][a] - 2 * ba % M + M) % M;             // 标记 C（系数 -2）
                if (a >= 1) {                                                   // 标记 A
                    ll w = v * b % M * ((ll)(a - 1) % M) % M;
                    G[nxt][b][a - 1] = (G[nxt][b][a - 1] + w) % M;
                }
            }
        }
        cur = nxt;
    }
    return 0;
}
