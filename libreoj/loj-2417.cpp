// LibreOJ #2417 「USACO 2016 US Open, Platinum」262144
//   displayId = 2417 ; API id = 2417 ; AC 192/306 = 0.627
//
// 题意：N 个数 a_i ∈ [1,40]。每次把相邻且相等的两个 x 换成 x+1；
//       无法再合并时结束，求结束时数列中最大值可能的做大值。
//
// ---------------------------------------------------------------------------
// 一、守恒量与「右端点唯一」
//   把数值 x 看成质量 2^x。合并两个 x：2^x+2^x = 2^{x+1}，故
//   整个过程的 Σ 2^{a_k} 守恒。
//   若区间 [i,j) 能整体合并成单个数 v，则
//       P[j] - P[i] = 2^v ,  其中 P[k] = Σ_{t<k} 2^{a_t}, P[0]=0.      (★)
//   P 严格递增 ⇒ 给定 i 与 v，满足 (★) 的 j 至多一个。
//   所以「f[i][v] = [i,j) 合并成 v 的那个 j」一旦存在，端点是唯一的。
//
// 二、递推
//   若 [i,j) 合并成 v (v≥2)，最后一次合并把区间分成 [i,m) 与 [m,j)，
//   两半各自合并成 v-1。由右端点唯一性，m 必须等于 f[i][v-1]，
//   j 必须等于 f[m][v-1]。因此
//       f[i][v] = f[ f[i][v-1] ][v-1]                                   (1)
//   反过来，若 (1) 两端都有定义，则 [i,e) 与 [e,f[e][v-1]) 都合并成 v-1，
//   再合并一次确实得到 v —— 所以算出的值一定可达（无误报）。
//   初值：f[i][a_i] = i+1（单个元素就地就是 a_i）。
//   答案 = 存在 f[i][v] 的最大 v（初始最大值 maxA 一定可达）。
//
// 三、上界
//   若 [i,j) 合并成 v，由 (★) 2^v = Σ 2^{a_k} ≤ (j-i)·2^{maxA} ≤ n·2^{maxA}，
//   于是 v ≤ maxA + ⌊log2 n⌋。N ≤ 262144=2^18, maxA ≤ 40 ⇒ v ≤ 58。
//   注意这是严格推导出的界，代码按此界循环，不做任何静默截断/夹取。
//
// 四、复杂度
//   时间 O(N·V)，V = maxA+⌊log2 N⌋ ≤ 58；内存 O(N)（滚动两列）。
//   本机与 LOJ 限制：1000 ms / 256 MiB。
//
// 五、子任务覆盖表（LOJ 该题 subtasks 为 null，仅全量一组）
//   +------+----------------------------+------------------------------+
//   | 子任务 | 约束                       | 本解覆盖方式                 |
//   +------+----------------------------+------------------------------+
//   |  1   | N≤262144, 1≤a_i≤40, 无子任务 | 全量 DP，O(N·58)             |
//   +------+----------------------------+------------------------------+
//   边界：N=2（最小）、全同、a_i=40、最大 N=262144 全部实测（见交付说明）。
//
// 六、坑记录
//   - 不要把「Σ2^{a}=2^v」当成充分条件单独用（反例 a=[1,2,1] 质量和 8=2^3，
//     但无法合并）。本解只用它推唯一性，可达性由递推的双半构造保证。
//   - 位移只用 1LL<<(t+1) 且 t+1 ≤ 19 < 32，不触碰 int 位移 UB。
//
#include <cstdio>
#include <cstring>

static const int MAXN = 262144;
static const int INF  = 0x3f3f3f3f;   // 远大于任何合法端点 N

static int a[MAXN + 1];
static int fprev[MAXN + 1];           // f[i][v-1]
static int fcur[MAXN + 1];            // f[i][v]

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int maxA = 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) return 0;
        if (a[i] > maxA) maxA = a[i];
    }

    int t = 0;                        // t = floor(log2 n)
    while ((1LL << (t + 1)) <= n) ++t;
    const int maxV = maxA + t;        // 可达值上界（见「三、上界」）

    int ans = maxA;                   // 初始最大值本身一定在最终序列里可达
    for (int i = 0; i < n; ++i)
        fprev[i] = (a[i] == 1) ? i + 1 : INF;

    for (int v = 2; v <= maxV; ++v) {
        bool any = false;
        for (int i = 0; i < n; ++i) {
            int val;
            if (a[i] == v) {
                val = i + 1;                       // 单元素即 v
            } else {
                int e = fprev[i];                  // e = f[i][v-1]
                val = (e < n) ? fprev[e] : INF;    // f[e][v-1]；否则越界即不存在
            }
            fcur[i] = val;
            if (val < INF) any = true;
        }
        if (any && v > ans) ans = v;               // v 递增且 ans≥maxA，显式取大
        memcpy(fprev, fcur, sizeof(int) * (size_t)n);
    }

    printf("%d\n", ans);
    return 0;
}
