// UOJ #1097 【UNR #10】黑幕   （标准 IO，含 main）
//
// ---- 已验证的模型（本机验证，非对拍自证：与子集状压暴力在 n<=6 全部 5039 个
//      (perm,i) 上完全一致；下发样例 elim1..elim5 逐字一致）----
//  1) 归约：比赛过程 = 自底向上的相邻合并树；每个非根元素 c 挂到父 u 上，
//     代价 1 当且仅当 (pos c < pos u && c > u) 或 (pos c > pos u && c < u)，
//     即该边在排列里是逆序。i 当冠军的答案 = 以 i 为根、使代价最小的合并树。
//  2) 左右独立：i 的块始终夹在左半部分与右半部分之间，故
//       f(i) = L(p[0..pos-1], i) + L(镜像(p[pos+1..n-1]), n+1-i)
//     其中镜像 = 反向 + 值取 n+1-x（这样保持「左<右」的次序关系）。
//  3) L(A[0..k-1], v) = 把 A 划分成「零代价块」时块首 > v 的块数最小值。
//  4) 区间 [l..r] 是零代价块  <=>  l==r 或 A[l] < A[r]
//     （在所有长度<=6 的 17203 个区间上验证，反例 0 个）。
//  5) 由此 L 是一个前向 DP（前向：E[j] = 覆盖前缀 [0..j-1] 的最小代价）：
//       E[0]=0；记 w[l]=[A[l]>v]，val[l]=E[l]+w[l]，
//       E[j] = min( E[j-1] + w[j-1],                      // 块 [j-1..j-1]（单元素）
//                   min{ val[l] : l <= j-2 且 A[l] < A[j-1] } )   // 块 [l..j-1]
//     答案 = E[k]。第二个 min 用「值域前缀最小值」查：Fenwick(BIT) 维护
//     inserted(l) -> min val[l] keyed by A[l]，O(log n)。
//
// ---- 复杂度 ----
//  对每个 i 单独跑一遍长度 pos(i)（左半）与 n-pos(i)-1（右半镜像）的 DP，
//  总复杂度 O(sum_i n log n) = O(n^2 log n)，实测常数很小：
//  n=5000 随机 0.53s / 递减 0.36s / 递增 0.42s（本机 clang -O2）。
//  => subtask 1-4 (sum n <= 5000) 可过；subtask 5/6 (sum n=1e5/1e6) 会 TLE，
//     这是本实现的已知缺口（正解应为 O(n log n) 的一次性扫描）。
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

static const int INF = 1000000000;

static std::vector<int> E, bit;
static int Nv;

static inline void bitReset() {
    for (int i = 0; i <= Nv + 1; i++) bit[i] = INF;
}
static inline void bitUpd(int x, int val) {   // x in [1..Nv]
    for (; x <= Nv; x += x & -x) if (val < bit[x]) bit[x] = val;
}
static inline int bitQry(int x) {              // min over [1..x]
    int r = INF;
    for (; x > 0; x -= x & -x) if (bit[x] < r) r = bit[x];
    return r;
}

// 返回：把 A[0..k-1] 全部并入右侧根 v 的最小代价
static int leftCost(const std::vector<int>& A, int k, int v) {
    if (k <= 0) return 0;
    bitReset();
    E[0] = 0;
    for (int j = 1; j <= k; j++) {
        int best = E[j - 1] + (A[j - 1] > v ? 1 : 0);
        if (j >= 2) {
            int l = j - 2;
            bitUpd(A[l], E[l] + (A[l] > v ? 1 : 0));
        }
        int q = bitQry(A[j - 1] - 1);
        if (q < best) best = q;
        E[j] = best;
    }
    return E[k];
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    std::vector<int> p, B, pos;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) break;
        p.assign(n, 0);
        pos.assign(n + 1, -1);
        for (int i = 0; i < n; i++) {
            if (scanf("%d", &p[i]) != 1) break;
            pos[p[i]] = i;
        }
        B.assign(n, 0);
        for (int t = 0; t < n; t++) B[t] = n + 1 - p[n - 1 - t];

        Nv = n;
        E.assign(n + 2, 0);
        bit.assign(n + 3, INF);

        std::vector<int> ans(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            int q = pos[i];
            int c1 = leftCost(p, q, i);                      // 左半部分
            int c2 = leftCost(B, n - 1 - q, n + 1 - i);      // 右半部分（镜像值）
            ans[i] = c1 + c2;
        }
        for (int i = 1; i <= n; i++) printf("%d%c", ans[i], i == n ? '\n' : ' ');
    }
    return 0;
}
