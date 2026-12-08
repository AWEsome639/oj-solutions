// LibreOJ #6502 「雅礼集训 2018 Day4」Divide
// 题意: n 艘飞船(武力值 w_i, 允许为 0)分成 A/B 两队(队可为空, 两队的编号区别视为不同方案),
//       一对 (i,j) 若 w_i+w_j>=m 且异队则"配合默契". 求最大默契对数, 及达到该值的方案数 mod 1e9+7.
// 约束: n<=2000, m<=2e6, 0<=w_i<=1e6.
//
// ================= 自己推的算法（含正确性证明） =================
// 先把 w 升序排序（排序不影响答案: 图只由权值多重集决定, 方案数按"哪艘船在哪队"计,
// 而重排只是重新标号, 方案数与配对数的统计是标号对称的 —— 见下方"排序不变性"）。
// 记 G 为"默契图": 顶点 i, 边 (i,j)(i!=j) 当 w_i+w_j>=m. 答案 = G 的最大割(MaxCut)值与最大割数。
//
// 【一】G 是 split 图: 令 C = { i : 2*w_i >= m } (排序后是后缀), I = 其余 (前缀)。
//   * C 是团: i,j∈C, i!=j 时 w_i+w_j >= m/2+m/2 = m, 故 C 内任意两点相邻。
//   * I 是独立集: i,j∈I 时 w_i+w_j < m/2+m/2 = m, 故 I 内无任何边。
//   * I 中元素的邻居全在 C: w_i<m/2 且 w_i+w_j>=m 蕴含 w_j>m/2 ⇒ j∈C。
//   ⇒ 边集被划分为【C 内边】与【I-C 之间的边】两类, 互不重叠, 且 I 内无边。
//
// 【二】固定 C 的一个二分方案(C_A, C_B), a=|C_A|, b=|C_B|=c-a:
//   1) C 是团 ⇒ C 内被割的边数恒为 a*b（与"哪些点进 A"无关, 只与计数有关）。
//   2) 对 i∈I: 它只与 N(i)⊆C 相连, 若 i 放 A 则贡献 |N(i)∩C_B|, 放 B 则贡献 |N(i)∩C_A|;
//      又 I 内部无边 ⇒ 各 i∈I 的选择互不影响 ⇒ 每个 i 独立地选"邻居更少的一侧", 贡献
//      = max(x_i, s_i-x_i), 其中 s_i=|N(i)|, x_i=|N(i)∩C_A|。
//      方案数因子: x_i != s_i-x_i 时该船只有 1 种放法; 相等(平局)时有 2 种。
//   于是 MaxCut(方案) = a*b + Σ_{i∈I} max(x_i, s_i-x_i), 且"最大"可在固定 C 方案下逐 i 取到。
//   ⇒ 求最大割 = 只需在 C 的 2^c 个方案里最大化上式。
//
// 【三】N(i) 是 C 的后缀: 排序后 N(i) = [f(i), n-1], f(i) = 最小 j 满足 w_i+w_j>=m
//   (f(i)>=t, t=|I|)。于是 x_i 只由后缀 S_p={p..n-1} 中进 A 的个数决定。
//   DP: 从 n-1 往 t 顺序摆放 C 的元素, 状态 k = 已摆元素中进 A 的个数。
//       摆到位置 p 时, 选择 y∈{A,B} 得 k2=k+y, 此刻恰好 S_p 已全部确定, x=k2, s=n-p,
//       于是所有 f(i)=p 的 i∈I 的贡献 Σ max(x,s-x) 与平局因子 2^{同组平局个数} 可当场结算。
//       这是无后效的: 之后处理的 p'<p 只会访问更长的后缀 S_{p'} ⊇ S_p 的后缀计数,
//       而 S_p 之后的计数信息已全部用尽。
//   枚举全部 k 后总答案 = dp.best[k] + k*(c-k)（k*(c-k) 即 C 内被割边数), 取最大并累加方案数。
//   注意 k=c (C 全进 A) 与 k=0 (C 全进 B) 都在 DP 内 ⇒ 空队方案被自然计入,
//   与官方题解 dp[1][0]=dp[1][1]={0,1}、终态对 j=0..n 全取 max 的口径一致。
//
// 【四】排序不变性: 题目对飞船只按"编号"区分方案, 排序是固定重标号后的等价问题;
//   配对贡献只依赖权值对 (w_i,w_j), 最大割与"多少个二分方案取到最大"都是标号对称的量,
//   故排序不改变答案与方案数。（本题两篇公开 AC 题解同样先排序, 交叉验证已通过。）
//
// 【五】边界/溢出: 2*w_i 用 long long; k*(c-k)<=n^2/4≈1e6; 配对数上界 C(2000,2)≈2e6, long long 安全。
//   f(i)=n 表示 w_i 与最大者都不相容, s_i=0, 贡献 0、平局因子 2, 单独结算(不进 DP 循环)。
//
// 复杂度: O(n log n + n^2) 时间, O(n) 空间。
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll MOD = 1000000007LL;
static const ll NEG = LLONG_MIN / 4;   // 不可达标记（远离 -INF 溢出）

int main() {
    int n;
    long long m;
    if (!(cin >> n >> m)) return 0;
    vector<ll> w(n);
    for (int i = 0; i < n; i++) cin >> w[i];
    sort(w.begin(), w.end());

    // t = |I|: 满足 2*w_i < m 的个数（排序后为前缀）
    int t = 0;
    while (t < n && 2 * w[t] < m) t++;
    const int c = n - t;                 // |C|

    // bucket[p] = #{ i∈I : f(i) == p }, p ∈ [t, n];  p==n 表示无任何相容伙伴(s=0)
    vector<int> bucket(n + 2, 0);
    for (int i = 0; i < t; i++) {
        int l = 0, r = n - 1, pos = n;    // pos=n 哨兵: 不存在 j
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (w[i] + w[mid] >= m) { pos = mid; r = mid - 1; }
            else l = mid + 1;
        }
        bucket[pos]++;
    }

    // dp: 状态 k = 已摆放的 C 元素中进 A 的个数
    vector<ll> bv(n + 2, NEG), bw(n + 2, 0);
    bv[0] = 0; bw[0] = 1;
    int done = 0;                        // 已摆放的 C 元素个数
    for (int p = n - 1; p >= t; p--) {
        const int s = n - p;             // |S_p|
        const int q = bucket[p];
        ll mulTie = 1;
        for (int e = 0; e < q; e++) mulTie = mulTie * 2 % MOD;   // 2^q：全组平局时的因子
        vector<ll> nv(n + 2, NEG), nw(n + 2, 0);
        for (int k = 0; k <= done; k++) {
            if (bv[k] == NEG) continue;
            for (int y = 0; y <= 1; y++) {
                int k2 = k + y;
                ll x = k2, b = (ll)s - k2;                      // S_p 中 A/B 的个数
                ll addv = (ll)q * max(x, b);                    // q 个 I 元素各自的贡献
                ll mul = (x == b) ? mulTie : 1;
                ll val = bv[k] + addv;
                ll ways = bw[k] * mul % MOD;
                if (nv[k2] < val) { nv[k2] = val; nw[k2] = ways; }
                else if (nv[k2] == val) nw[k2] = (nw[k2] + ways) % MOD;
            }
        }
        bv.swap(nv); bw.swap(nw); done++;
    }

    // f(i)=n 的 I 元素: s=0, 贡献 0, 两种放法都最优
    ll mul0 = 1;
    for (int e = 0; e < bucket[n]; e++) mul0 = mul0 * 2 % MOD;

    ll best = -1, cnt = 0;
    for (int k = 0; k <= c; k++) {
        if (bv[k] == NEG) continue;
        ll tot = bv[k] + (ll)k * (ll)(c - k);    // 加上 C 内被割边数
        ll ways = bw[k] * mul0 % MOD;
        if (tot > best) { best = tot; cnt = ways; }
        else if (tot == best) cnt = (cnt + ways) % MOD;
    }
    cout << best << ' ' << cnt % MOD << '\n';
    return 0;
}
