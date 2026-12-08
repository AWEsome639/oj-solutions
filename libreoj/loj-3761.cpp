// LibreOJ #3761 「NOI2010」超级钢琴
// 堆 + 稀疏表 RMQ 求前 k 大子段和
// ---------------------------------------------------------------------------
// 推导（为什么"堆 + RMQ"能按序取出前 k 大子段和）
//
// [1] 前缀和化归
//     S[0]=0, S[i]=A[1]+...+A[i]。子段 [l,r] 的和 = S[r] - S[l-1]。
//     令 j = l-1，则长度 = r-l+1 = r-j，于是
//         长度 ∈ [L,R]  <=>  r-j ∈ [L,R]  <=>  j ∈ [r-R, r-L]。
//     记 lo(r)=max(0, r-R), hi(r)=r-L。**固定右端点 r** 时，候选族是
//         F_r = { S[r] - S[j] : j ∈ [lo(r), hi(r)] }
//     每个 (r, j) 与子段 [j+1, r] 一一对应，所以"枚举不同的子段"＝
//     "枚举不同的 (r, j) 对"，且不同 r 的族天然不相交（不影响去重）。
//
// [2] 单个族 F_r 内部如何按降序取出 —— 切块不变式
//     F_r 的最大元 ＝ S[r] - min_{j∈[lo,hi]} S[j]。稀疏表一次 O(1) 取 argmin p。
//     把窗口 [lo,hi] 在 p 处切开：左块 [lo,p-1]，右块 [p+1,hi]。
//     定义"块"= 一个下标区间 [a,b]；块的代表值 = S[r] - min_{j∈[a,b]} S[j]。
//     不变式 I：堆中属于 r 的若干块，**互不相交地精确覆盖** F_r 中"还没被弹出"的
//               全部下标。
//       · 初始：只有整块 [lo,hi]，覆盖全集，I 成立。
//       · 转移：弹出一个块。它的代表值是该块最大值；而堆里同时存着每个块的
//               最大值，故堆顶＝所有块最大值＝F_r 剩余元素的最大值。
//               弹出后弹出的是位置 p，剩余 = [a,p-1] ∪ [p+1,b]，正是两个新块，
//               I 继续保持。
//     于是对单个 r，弹出序列单调不增，且每个 j 恰好被弹出一次（覆盖不相交 +
//     并集等于全集 ⇒ 不重不漏）。
//
// [3] 全局 k 路归并
//     初始把每个 r 的整块 [lo,hi] 放进大根堆，堆里每个 r 恰放它当前的"头"。
//     因为每个族的头 ≥ 族内其余所有元素，所以
//         "堆顶" = "所有族剩余元素里的全局最大"
//     ⇒ 全局弹出序列单调不增 ⇒ 前 k 次弹出就是 k 个最大子段和，累加即答案。
//     （这就是 [2] 的不变式在"族"这一层再做一次：多路归并不需要每族全排序，
//       只需要每族能 O(1) 给出当前最大并支持"取走后补上下一个"。）
//
// [4] 正确性收尾
//     (a) 互不相同：每个 (r,j) 唯一对应 [j+1,r]；[2] 保证每个 j 最多弹一次。
//     (b) 是最优的 k 个：全局弹出序列非递增，前 k 项即最大的 k 项。
//     (c) 完备：长度 ∈[L,R] 的子段全在某个 F_r 里，无遗漏。
//
// 复杂度：建表 O(n log n)，查询 O(1)，共 n+2k 次；堆 O(log(n+k))。
//        总 O((n + k) log n) 时间，O(n log n + n + k) 空间。
//
// 数值边界：|单段和| ≤ 5e5*1000 = 5e8；k 段和 ≤ 5e5*5e8 = 2.5e14 → 必须 long long。
//          RMQ 层数 ≤ floor(log2 5e5) = 18 < 32；且用倍增表 pw2[] 而非 1<<k，规避移位 UB。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int MAXN  = 500000;
static const int MAXLG = 18;                 // 最高层号 k；2^18=262144 <= 5e5 < 2^19

static int n, K, L, R;
static ll  s[MAXN + 2];                      // 前缀和（long long）
static int lg2_[MAXN + 3];                   // lg2_[i] = floor(log2 i)，倍增递推，无移位
static int pw2_[MAXLG + 2];                  // pw2_[k] = 2^k，倍增递推
static vector<int> st;                       // 扁平稀疏表：存 argmin 的**下标**
static int cols, rows;

// 取前缀和更小的那个下标记（相等时任取，argmin 的任意选取都不影响正确性）
static inline int argmin2(int a, int b) { return (s[a] <= s[b]) ? a : b; }

// 闭区间 [l,r] 上的 argmin 下标，O(1)
static inline int rmqArgMin(int l, int r) {
    int len = r - l + 1;
    int k   = lg2_[len];                      // k <= 18，绝不 >= 32
    int p1  = st[(size_t)k * cols + l];
    int p2  = st[(size_t)k * cols + (r - pw2_[k] + 1)];
    return argmin2(p1, p2);
}

struct Node {
    ll  val;      // S[r] - min S[j]
    int r, lo, hi;
    int p;        // argmin 的位置
};
struct CmpVal {                               // 大根堆
    bool operator()(const Node &a, const Node &b) const { return a.val < b.val; }
};

int main() {
    if (scanf("%d %d %d %d", &n, &K, &L, &R) != 4) return 0;
    s[0] = 0;
    for (int i = 1; i <= n; ++i) {
        int a;
        if (scanf("%d", &a) != 1) return 0;
        s[i] = s[i - 1] + (ll)a;
    }

    // lg2_ / pw2_：全部用加法与乘 2 递推，不用 i>>b 形式的移位
    lg2_[1] = 0;
    for (int i = 2; i <= n + 1; ++i) lg2_[i] = lg2_[i / 2] + 1;
    pw2_[0] = 1;
    for (int k = 1; k <= MAXLG + 1; ++k) pw2_[k] = pw2_[k - 1] * 2;

    // 稀疏表：下标范围 0..n（共 n+1 个）
    cols = n + 1;
    rows = lg2_[n] + 1;                       // k = 0..lg2_[n]
    st.assign((size_t)rows * cols, 0);
    for (int i = 0; i <= n; ++i) st[i] = i;   // k=0 层
    for (int k = 1; k < rows; ++k) {
        int half = pw2_[k - 1];
        int lim  = n - pw2_[k] + 1;           // i + 2^k - 1 <= n
        size_t base  = (size_t)k * cols;
        size_t base0 = (size_t)(k - 1) * cols;
        for (int i = 0; i <= lim; ++i)
            st[base + i] = argmin2(st[base0 + i], st[base0 + i + half]);
    }

    priority_queue<Node, vector<Node>, CmpVal> pq;

    // 初始：每个右端点 r 一个整块，代表值 = 该族最大值
    for (int r = 1; r <= n; ++r) {
        // j = l-1 的定义域是 [0, n-1]。r-R 可能为负，那是"窗口左端越过 0"，
        // 取区间与定义域的交集——这是集合求交，不是掩盖越界（不改变任何合法窗口）。
        // hi = r-L：若 r < L 则 hi < 0，窗口本就为空，交给下面的 lo<=hi 判空。
        int lo = (r - R > 0) ? (r - R) : 0;
        int hi = r - L;                       // L>=1 ⇒ hi <= n-1，落在表范围内
        if (lo <= hi) {
            int p = rmqArgMin(lo, hi);
            Node t; t.val = s[r] - s[p]; t.r = r; t.lo = lo; t.hi = hi; t.p = p;
            pq.push(t);
        }
    }

    ll ans = 0;
    for (int cnt = 0; cnt < K; ++cnt) {
        // 题目保证"一定存在满足要求的乐曲"，即长度∈[L,R]的子段总数 >= k，
        // 所以下面这个空堆分支不可达；保留仅为防御，不改变任何合法输入的输出。
        if (pq.empty()) break;
        Node cur = pq.top(); pq.pop();
        ans += cur.val;

        int p = cur.p;
        if (cur.lo <= p - 1) {                // 左块
            int q = rmqArgMin(cur.lo, p - 1);
            Node t; t.val = s[cur.r] - s[q]; t.r = cur.r;
            t.lo = cur.lo; t.hi = p - 1; t.p = q;
            pq.push(t);
        }
        if (p + 1 <= cur.hi) {                // 右块
            int q = rmqArgMin(p + 1, cur.hi);
            Node t; t.val = s[cur.r] - s[q]; t.r = cur.r;
            t.lo = p + 1; t.hi = cur.hi; t.p = q;
            pq.push(t);
        }
    }

    printf("%lld\n", ans);
    return 0;
}
