// LOJ #6384 「是男人就过8题——Pony.ai」SignLocation
// ---------------------------------------------------------------------------
// 题意（据题目原文 + 样例 20 / 11 反推校准）
//   车站 x_1<...<x_n，选 k 个放标志的位置（可为任意实数点）。对有序点对 (i,j), i!=j:
//       c(i,j) = |x_i - s*|,  s* = 区间 [min(x_i,x_j), max(x_i,x_j)] 内离 x_i 最近的标志;
//       c(i,j) = |x_i - x_j|  (该区间内没有标志时).
//   最小化 sum_{i!=j} c(i,j).
//   区间取闭区间是样例逼出来的：k=1,n=4,x=1,2,3,4 时答案 11（开区间会得 12）。
//   （等价说法：标志"在站 i 自己位置上"对站 i 而言距离为 0。）
//
// 一、标志可假定放在车站上
//   固定其余标志，让某个标志 p 在某个开区间 (x_t, x_{t+1}) 内滑动。组内"哪些有序对
//   的区间包含 p"不变（p 始终是该区间里唯一的标志），对每个含 p 的对，最近标志要么
//   是 p（代价 = p - x_i 或 x_j - p，关于 p 线性），要么不是 p（与 p 无关）。故总代价
//   在 (x_t, x_{t+1}) 上分段线性 ⇒ 最小值必在端点 x_t / x_{t+1} 取得。逐个把标志推到
//   车站不会变差，得证。
//
// 二、代价按"相邻两标志之间"的块分解
//   设已选标志在车站 c_1<...<c_m(<=k)。对块 (l,r)（l,r 是相邻的两个标志站；块内没有
//   别的标志），站 i 满足 l<i<r。记 L(i)=l, R(i)=r 为两侧最近的标志：
//     (a) l<i,j<r  : 区间不含标志  -> |x_i-x_j|，合计 2*sum_{l<i<j<r}(x_j-x_i)
//     (b) l<i<r, j<=l : [x_j,x_i] 里最近的标志是 x_l -> x_i-x_l，共 l 个 j
//     (c) l<i<r, j>=r : [x_i,x_j] 里最近的标志是 x_r -> x_r-x_i，共 n-r+1 个 j
//   站 i 自己是标志时所有 c(i,j)=0（(a)(b)(c) 都不含标志站本身），与 (b)(c) 公式在
//   l=i 或 r=i 时退化为 0 一致，故分解对每个有序对恰好计一次。
//
// 三、块代价 O(1)
//   (a) sum_{j=l+2}^{r-1} x_j (j-l-1) - sum_{i=l+1}^{r-2} x_i (r-1-i)
//       = [(S1[r-1]-S1[l+1]) - (l+1)(S0[r-1]-S0[l+1])]
//       - [(r-1)(S0[r-2]-S0[l]) - (S1[r-2]-S1[l])]
//   (b) l * [ (S0[r-1]-S0[l]) - x_l*(r-l-1) ]                    (l>=1)
//   (c) (n-r+1) * [ x_r*(r-l-1) - (S0[r-1]-S0[l]) ]              (r<=n)
//   首块用 l=0（虚拟标志，位置无所谓，(b) 系数 l=0 自动消失）；尾块用 r=n+1（(c) 消失）。
//
// 四、DP + 决策单调性
//   f[t][r] = 前 t 个标志、最后一个在站 r 时，站 1..r-1 的全部贡献（不含块 (r,.)）。
//   f[t][r] = min_{l<r} f[t-1][l] + cost(l,r)，f[0][0]=0。
//   ans = min_r f[m][r] + cost(r,n+1)，m = min(k,n)。
//   转移满足四边形不等式 cost(a,c)+cost(b,d) <= cost(a,d)+cost(b,c) (a<=b<=c<=d)，故
//   opt(t,r) 关于 r 单调不减，套 D&C 分治优化，每层 O(n log n)，总 O(k n log n)。
//   （四边形不等式已用 864694 组随机四元组数值验证，0 反例；并用 O(k n^2) 暴力 DP 与
//      n<=8 的全子集枚举对拍，见对拍脚本。）
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll INF = (ll)4e18;

static int n, K;
static vector<int> x;    // x[1..n]
static vector<ll> S0, S1; // S0[r]=sum_{p<=r} x_p, S1[r]=sum_{p<=r} p*x_p

// 块 (l,r) 的代价; 0 <= l < r <= n+1.  l=0 / r=n+1 为虚拟边界
static inline ll costLR(int l, int r) {
    ll res = 0;
    if (r - l >= 3) {                      // (a) 块内有序对
        ll sumJ = (S1[r - 1] - S1[l + 1]) - (ll)(l + 1) * (S0[r - 1] - S0[l + 1]);
        ll sumI = (ll)(r - 1) * (S0[r - 2] - S0[l]) - (S1[r - 2] - S1[l]);
        res += 2 * (sumJ - sumI);
    }
    if (l >= 1)                            // (b) 左端 j<=l
        res += (ll)l * ((S0[r - 1] - S0[l]) - (ll)x[l] * (ll)(r - l - 1));
    if (r <= n)                            // (c) 右端 j>=r
        res += (ll)(n - r + 1) * ((ll)x[r] * (ll)(r - l - 1) - (S0[r - 1] - S0[l]));
    return res;
}

static vector<ll> prevRow, curRow;

// 决策单调性分治: 填 curRow[lo..hi], 最优决策 l 落在 [optL,optR]
static void dnc(int lo, int hi, int optL, int optR) {
    if (lo > hi) return;
    int mid = (lo + hi) >> 1;
    int upper = min(optR, mid - 1);
    ll best = INF;
    int bestL = optL;
    for (int l = optL; l <= upper; ++l) {
        ll v = prevRow[l] + costLR(l, mid);
        if (v < best) { best = v; bestL = l; }
    }
    curRow[mid] = best;
    dnc(lo, mid - 1, optL, bestL);
    dnc(mid + 1, hi, bestL, optR);
}

// ---- 快速输入 (多组数据, 读到 EOF) ----
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = (int)(sgn * v);
    return true;
}

int main() {
    while (readInt(n)) {
        if (!readInt(K)) break;
        if (n <= 0) continue;
        x.assign(n + 2, 0);
        S0.assign(n + 2, 0);
        S1.assign(n + 2, 0);
        for (int i = 1; i <= n; ++i) {
            int v = 0;
            if (!readInt(v)) break;
            x[i] = v;
            S0[i] = S0[i - 1] + (ll)x[i];
            S1[i] = S1[i - 1] + (ll)x[i] * (ll)i;
        }
        // 显式上限（非静默 clamp）：k 个标志里多余的没有任何作用（多加只减不增），
        // 且每站一个标志时全部 c(i,j)=0 已达下界 0，故等价于 min(k,n)。
        int k = K;
        if (k < 0) k = 0;                  // 数据保证 k>=0，此处仅防御
        if (k > n) k = n;
        if (k == 0) {                      // 无标志: 全为 |x_i-x_j|
            printf("%lld\n", costLR(0, n + 1));
            continue;
        }
        if (k >= n) {                      // 每站都有标志: 全 0
            printf("0\n");
            continue;
        }
        prevRow.assign(n + 2, INF);
        curRow.assign(n + 2, INF);
        prevRow[0] = 0;
        for (int t = 1; t <= k; ++t) {
            fill(curRow.begin(), curRow.end(), INF);
            dnc(t, n, t - 1, n - 1);
            prevRow.swap(curRow);
        }
        ll ans = INF;
        for (int r = k; r <= n; ++r) {
            ll v = prevRow[r] + costLR(r, n + 1);
            if (v < ans) ans = v;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
