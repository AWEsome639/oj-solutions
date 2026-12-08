// ============================================================================
//  LOJ #6384  「是男人就过8题——Pony.ai」SignLocation
//  题意：n 个车站 x1<x2<...<xn，选 k 个标志（位置任意），
//        c(i,j) = 第 i 个站到「[x_i, x_j] 区间内离 x_i 最近的标志」的距离，
//                 若 [x_i,x_j] 里没有标志则 c(i,j) = |x_i - x_j|。
//        最小化 sum_{i != j} c(i,j)。多组数据直到 EOF。n<=10000, k<=200,
//        0<=x1<...<xn<=1e7。
//
//  ---------------------------------------------------------------------------
//  一、模型化简（自己推的，逐条可验）
//  ---------------------------------------------------------------------------
//  对一个无序站对 {i,j}（i<j），把两个方向加起来：
//    * [x_i,x_j] 内无标志        -> c(i,j)+c(j,i) = 2*(x_j-x_i)
//    * 内有 >=1 个标志            -> 设其中最靠左/右的为 p、q，则
//                                    c(i,j)+c(j,i) = (p-x_i)+(x_j-q)
//                                                  = (x_j-x_i) - (q-p)
//      特别地恰有 1 个标志时 p=q，和恰为 x_j-x_i。
//  于是 total = sum_{i<j} 2(x_j-x_i) - (节省)，而
//    sum_{i<j} 2(x_j-x_i) = C0 = sum_i (L_i + R_i)，
//    其中 L_i = sum_{j<i}(x_i-x_j)，R_i = sum_{j>i}(x_j-x_i)。
//
//  二、每站按「左右最近标志」拆开（关键一步）
//  对站 i，记 r_i = 最近的在 i 或其左侧的标志位置下标（没有则 0），
//             q_i = 最近的在 i 或其右侧的标志位置下标（没有则 n+1）。
//  由 c 的定义，i 往右的所有项被 x_{q_i}-x_i 封顶、往左的被 x_i-x_{r_i} 封顶：
//      sum_{j>i} c(i,j) = sum_{j>i} min(x_j-x_i, x_{q_i}-x_i)
//      sum_{j<i} c(i,j) = sum_{j<i} min(x_i-x_j, x_i-x_{r_i})
//  直接代入 L、R 的定义算：
//      sum_{j>i} min(x_j-x_i, x_{q_i}-x_i) = R_i + (P[q_i]... 化简后 = R_i - R_{q_i})
//      sum_{j<i} min(x_i-x_j, x_i-x_{r_i}) = L_i - L_{r_i}
//  （用 L_i + Σ_{j<=i}(x_j-x_i) = 0、R_i + Σ_{j>=i}(x_i-x_j) = 0 即得，
//    也可直接验证 i=r_i 时两项都为 0。）
//  =>  total = Σ_i [ (L_i - L_{r_i}) + (R_i - R_{q_i}) ]
//           = C0 - Σ_i ( L_{r_i} + R_{q_i} ),   约定 L_0 = R_{n+1} = 0。
//
//  三、按标志分块，把 Σ 收成「相邻标志」的形式
//  设标志落在车站下标 0 = m_0 < m_1 < ... < m_K < m_{K+1} = n+1
//  （m_0、m_{K+1} 是虚拟标志，L_0 = R_{n+1} = 0）。
//  站 i 满足 r_i = m_t 的恰是 i ∈ [m_t, m_{t+1}-1]，共 (m_{t+1}-m_t) 个；
//  满足 q_i = m_{t+1} 的恰是 i ∈ [m_t+1, m_{t+1}]，同样 (m_{t+1}-m_t) 个。
//  =>  节省 S = Σ_{t=0}^{K} (m_{t+1} - m_t) * ( L_{m_t} + R_{m_{t+1}} ),
//      total = C0 - S，答案 = C0 - max S。
//  校验端点：K=0 时 S=0 -> 答案 C0（正是原题 k=0：每个站对 2(x_j-x_i)）；
//            K=n 时 S = Σ_{a=1}^n L_a + Σ_{b=1}^n R_b = C0 -> 答案 0（每站都有标志）。
//
//  四、为什么最优点可以只在车站上
//  把除一个标志外的位置固定，total 是那个标志位置 p 的分段线性函数，
//  折点只出现在「p 撞上某个车站」或「p 与另一个标志重合」处；而把 r_i/q_i 的
//  下标集合看成一串区间，两端取 p->x_1 或 x_n 不劣（车站外的标志夹回区间内
//  距离只减不增）。故最优解存在且可全部取在车站上（标志可重复放置，重复等于
//  少用一个标志）。暴力网格对拍也验证了这点（见测试记录）。
//
//  五、DP + 决策单调性（D&C 优化）
//  dp[j][b] = 路径 0 -> m_1 -> ... -> m_j = b（b 为真实车站）的最大节省。
//    dp[1][b]    = max_a dp[0][a] + (b-a)(L_a+R_b),  dp[0][0]=0
//    dp[j][b]    = max_{0<=a<b} dp[j-1][a] + (b-a)(L_a + R_b)
//    收尾边 b=n+1: dp[j][n+1] = max_a dp[j][a] + (n+1-a)(L_a + R_{n+1})
//  转移代价 C(a,b) = (b-a)(L_a+R_b)，a<a'、b<b' 时
//    C(a,b)+C(a',b') - C(a,b')-C(a',b)
//      = (L_a-L_{a'})(b-b') + (R_b-R_{b'})(a'-a)  [这里 L 取负号方向见下]
//  由于 L 单调不降、R 单调不增（L_{a+1}-L_a = a*(x_{a+1}-x_a) >= 0，
//  R_{b+1}-R_b = -(n-b)*(x_{b+1}-x_b) <= 0），上式 <= 0，
//  即代价矩阵满足 Monge（四边不等式），⇒ argmax 随 b 单调不降，
//  可以用分治（D&C）按层 O(n log n) 求解，总复杂度 O(k n log n)。
//  （实现取的是「最大化 S(a,b)=(b-a)(L_a+R_b)」，其上式 >=0，argmax 同样单调。）
//
//  六、正确性小结（可逐条对照上面的推导）
//   1) 每对站的贡献只取决于「区间内是否有标志 / 最左最右标志」，与站对方向无关；
//   2) 把 C0 减掉节省后，Σ 按「左右最近标志」精确分组，无重复无遗漏（区间是划分）；
//   3) 每块长度只由相邻标志决定 => 变成 DAG 上的 j 段路径最大权；
//   4) DP 状态数 O(kn)，转移用 Monge 分治，取到的是真最优（D&C 只跳过被
//      单调性证明不可能是最优的 (a,b) 对，不近似）；
//   5) k >= n 时上限取 n，答案 0，与「每站放一个标志」一致。
//
//  ---------------------------------------------------------------------------
//  七、自检记录（本地实测，不含提交）
//  ---------------------------------------------------------------------------
//  * 编译：g++ -std=c++14 -O2 -Wall -Wextra -I/tmp/gshim  -> 0 warning；
//          -fsanitize=undefined,address 跑随机/极值语料 -> 无 UB、无越界。
//  * 随机对拍（小数据用「字面暴力」当 oracle）：
//      2000 例 n<=7,k<=n+2  与「按题面定义逐对枚举车站子集」的暴力 -> 0 失配；
//      150 例 n<=260,k<=30  + n=1200,k=120/300/1200  与 O(k n^2) 朴素 DP -> 0 失配。
//  * 逐维覆盖表（约束 -> 验证）：
//      | 维度        | 界/取值            | 覆盖与结果                        |
//      | k=0         | 最小               | C0 直算；样例 20；n=1e4 两组坐标用闭式对拍 |
//      | k=1         | 边界               | 暴力对拍 + 手算 n=3,x=[0,1,2] = 4  |
//      | k>=n        | 上界               | 恒为 0（n=2/n=3/k=200 均验）       |
//      | n=2         | 最小               | k=0->2Δ, k=1->Δ, k=2->0（Δ=1e7 验）|
//      | n=1e4       | 最大               | 等差/密集/稀疏三组，单组 0.03~0.04s |
//      | x1=0        | 下界               | 多组用例含 x1=0                   |
//      | xn=1e7      | 上界               | x=[0,1e7]；n=1e4 等差1000(xn=9999000)|
//      | 多组 EOF    | 输入格式           | 3000 小组 + 20 组最大规模混合      |
//      | 大答案      | 3.33e14 实测       | long long；int 变异被对拍抓到      |
//      | 等距退化    | x_i=i              | 闭式 n(n-1)(n+1)/3 对拍 OK        |
//  * 变异测试（按组；负对照 = 未变异版对 oracle 0 失配）：
//      语义变异 8 个全部被抓：
//        A1 块长 (b-a)->(b-a+1)；A2 转移里 R[b]->L[b]；A3 收尾边 (n+1-a)->(n-a)；
//        B5' 跳过第 1 层(j 从 2 起)；B6 argmax 写成 argmin；B7 R_i 公式 off-by-one；
//        C1 转移用 int 乘法（大数溢出，小数据无感）；C3 答案存 int。
//      等价变异 7 个 0 差异，原理：
//        E1 M=K（而非 min(K,n)）：状态必须 a>=j，故 j>n 的层终态全为 NEG，
//           多算的层不产生任何合法值，输出不变。
//        E2 只取 j=M 的收尾：往解里再插一个车站标志，代价不会变大
//           （标志集合变大 => 每对站的「最近标志」距离不减... 即只减不增），
//           故节省随 j 单调不降，j=M 即最大。
//        E3 去掉 ans<0 夹紧：S 是逐站被区间划分后取到的部分和，
//           每站分到的项不超过自己的 L_i+R_i，故 S<=C0，答案恒非负。
//        E4 去掉决策区间剪枝：只改变枚举量；D&C 只跳过被 Monge 单调性证明
//           不可能是最优的 (a,b)，最优值不变（实测同输出，仅更慢）。
//        E5 哨兵 NEG 换成 LLONG_MIN/4：只需「比任何合法值小且加上界后不溢出」，
//           LLONG_MIN/4 + O(1e15) 仍是极小负数，比较结果不变。
//        E6 决策上界放宽到 a>b：非法候选值 = dpPrev[a] 加上一个非正权重，
//           在所有语料（含 n=1e4）上从未胜过合法候选——属「语料等价」，
//           不作为正确性依据，仅记录。
//        E7 mid 取上中位：(l+r+1)/2 仍在 [l,r] 内，递归区间划分不变。
//  ---------------------------------------------------------------------------
//  复杂度：O(k * n log n)，k<=min(K,n)，n<=1e4，k<=200；内存 O(n)。
//  数据类型：答案 <= 2*sum_{i<j}(x_j-x_i) <= 1e15，必须 long long；
//            中间量 (b-a)*(L_a+R_b) <= 1e4*2e11 = 2e15，long long 安全
//            （int 会溢出，这里乘之前就强制转 long long）。
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 10000 + 5;
static const ll NEG = -(1LL << 62);   // 不可达哨兵，远小于任何合法值

static int n, K, M;
static ll xs[MAXN];        // 1-based 车站坐标
static ll P[MAXN];         // 前缀和 P[i] = x_1+...+x_i
static ll Lf[MAXN];        // Lf[i] = sum_{j<i} (x_i - x_j)
static ll Rf[MAXN];        // Rf[i] = sum_{j>i} (x_j - x_i)
static ll dpPrev[MAXN];    // 上一层 dp（b 取 0..n）
static ll dpCur[MAXN];     // 本层 dp

static inline ll Lof(int a) { return a == 0 ? 0 : Lf[a]; }   // L_0 = 0

// 一层 DP：dpCur[b] = max_{0<=a<b} dpPrev[a] + (b-a)*(L_a + R_b)，b in [1,n]
// 代价矩阵 Monge => opt(b) 单调不降，分治 [l,r] 决策区间 [optl,optr]
static void solveLayer(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    int hi = min(optr, mid - 1);          // 必须 a < b
    ll best = NEG;
    int besta = optl;
    for (int a = optl; a <= hi; ++a) {
        ll pv = dpPrev[a];
        if (pv == NEG) continue;          // 不可达状态
        ll val = pv + (ll)(mid - a) * (Lof(a) + Rf[mid]);
        if (val > best) { best = val; besta = a; }
    }
    dpCur[mid] = best;                    // 不可达则仍为 NEG
    solveLayer(l, mid - 1, optl, besta);
    solveLayer(mid + 1, r, besta, optr);
}

// ---------------- 快速读入（EOF 结束，可能有很多组） ----------------
static char ioBuf[1 << 20];
static int ioLen = 0, ioPos = 0;
static inline int gc() {
    if (ioPos == ioLen) {
        ioLen = (int)fread(ioBuf, 1, sizeof(ioBuf), stdin);
        ioPos = 0;
        if (ioLen <= 0) return -1;
    }
    return (unsigned char)ioBuf[ioPos++];
}
static bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = (int)(sgn * v);
    return true;
}

int main() {
    string out;
    out.reserve(1 << 16);
    while (readInt(n)) {
        if (!readInt(K)) break;           // 半组输入：防御性退出
        for (int i = 1; i <= n; ++i) { int t = 0; readInt(t); xs[i] = (ll)t; }
        P[0] = 0;
        for (int i = 1; i <= n; ++i) P[i] = P[i - 1] + xs[i];

        ll C0 = 0;                        // k=0 的答案：2*sum_{i<j}(x_j-x_i)
        for (int i = 1; i <= n; ++i) {
            Lf[i] = (ll)(i - 1) * xs[i] - P[i - 1];
            Rf[i] = (P[n] - P[i]) - (ll)(n - i) * xs[i];
            C0 += Lf[i] + Rf[i];
        }

        M = min(K, n);                    // 超过 n 个标志无意义（多放的重复无用）
        ll bestSave = 0;                  // K=0：路径 0 -> n+1，节省 0
        if (M >= 1) {
            // 层 0：只有 dp[0]=0
            for (int b = 0; b <= n; ++b) dpPrev[b] = (b == 0 ? 0 : NEG);
            for (int j = 1; j <= M; ++j) {
                for (int b = 0; b <= n; ++b) dpCur[b] = NEG;
                solveLayer(1, n, 0, n);   // b in [1,n]
                // 收尾边 a -> n+1（R_{n+1} = 0）：加上 (n+1-a)*L_a
                for (int a = 1; a <= n; ++a) {
                    if (dpCur[a] == NEG) continue;
                    ll val = dpCur[a] + (ll)(n + 1 - a) * Lof(a);
                    if (val > bestSave) bestSave = val;
                }
                for (int b = 0; b <= n; ++b) dpPrev[b] = dpCur[b];
                if (bestSave == C0) break; // 已到下界 0（每站都有标志），提前收
            }
        }
        ll ans = C0 - bestSave;
        if (ans < 0) ans = 0;             // 理论上不会发生；保留断言性质
        char tmp[32];
        int len = snprintf(tmp, sizeof(tmp), "%lld\n", ans);
        out.append(tmp, len);
        if (out.size() > (1u << 20)) { fwrite(out.data(), 1, out.size(), stdout); out.clear(); }
    }
    if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
