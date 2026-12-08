// LOJ-2609 「NOIP2013」火柴排队
// 题意：两列各 n 根火柴，列内高度互不相同；只能交换同列相邻两根。
//       先使距离 sum (a_i-b_i)^2 最小，再求达到该最小距离所需的最少交换次数，
//       输出次数 mod 99,999,997。n <= 100000，高度 <= 2^31-1。
//
// ============================ 推导与证明 ============================
// 1) 距离 = sum a_i^2 + sum b_i^2 - 2*sum a_i*b_i，两个平方和固定，
//    故“距离最小” <=> “sum a_i*b_i 最大”。
//    由重排不等式：两列各自升序配对时 sum a_i*b_i 最大，且因列内元素互不相同，
//    最大配对唯一 —— 第 k 小配第 k 小。证明：若 a_i<a_j 却把较大的 b 配给 a_i，
//    交换这两个 b 后 sum 增加 (a_j-a_i)(b_i-b_j)>0，故最优配对必同序；不同高度保证严格。
//    于是“达到最小距离”<=> 每个位置上 rank_A(i)=rank_B(i)（rank 为列内 1..n 名次）。
//
// 2) 交换代价：一列内相邻交换实现位置置换，达到目标排列的最少交换数 = 该置换的逆序数。
//    记 posA[k] = A 中名次 k 的火柴当前所在位置，posB[k] 同理；目标由 t[k]=名次 k 的
//    最终位置（t 为排列）刻画。A 的代价 = 使 posA 变成 t 的 Kendall 距离 d(posA,t)
//    （两排列中相对次序不同的名次对数），B 的代价 = d(posB,t)。
//    总代价 = d(posA,t)+d(posB,t) >= d(posA,posB)（三角不等式），
//    取 t=posA（A 不动、只动 B）即取等，故最优 = d(posA,posB)。
//    直觉：只动一列即可，因为最小距离只要求两列名次序列相同，A 的名次序列本身
//    就是一个合法目标；动两列不可能比“把 B 直接对齐到 A”更省。
//
// 3) 计算 d(posA,posB)：按 B 的当前位置 j 写出 c[j] = posA[rankB[j]]，
//    即“把名次按 B 的位置排列、取值换成该名次在 A 中的位置”。
//    一对名次 {k,l} 在两种排列里相对次序不同 <=> posA[k],posA[l] 的大小关系与
//    posB[k],posB[l] 相反 <=> 在 c 中构成一个逆序。故 d(posA,posB) = inv(c)。
//    答案 = inv(c) mod 99,999,997。
//
// 4) 数值范围：inv <= n(n-1)/2 = 100000*99999/2 = 4,999,950,000 > 2^32-1，
//    必须用 long long 累计（用 int 会溢出，属于必错）。末尾只取一次模，无需中间取模，
//    也不存在需要 clamp 的情形（逆序数非负，模后仍在 [0,MOD)）。
//
// 逐子任务覆盖：
//   n<=10 / n<=100 / n<=5000 / n<=100000 全部由同一 O(n log n) 算法覆盖；
//   小 n 另有“BFS 真实双列交换”暴力对拍，见 loj2609_verify.md。
//
// 复杂度：排序 O(n log n) + 树状数组 O(n log n)；空间 O(n)。
// =====================================================================

#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

static const int MOD = 99999997;

int n;
vector<int> bit;

// 树状数组：1..n
static inline void bitAdd(int i) {
    for (; i <= n; i += i & -i) ++bit[i];
}
static inline int bitSum(int i) {           // 前缀和 [1..i]
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;

    vector<ll> a(n), b(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);   // 高度到 2^31-1，用 ll 免边界争议
    for (int i = 0; i < n; ++i) scanf("%lld", &b[i]);

    // 名次压缩：按高度升序排下标，第 k 个（0-based）即名次 k（列内高度互不相同）
    vector<int> ordA(n), ordB(n), posA(n), rankB(n);
    for (int i = 0; i < n; ++i) ordA[i] = ordB[i] = i;
    sort(ordA.begin(), ordA.end(), [&](int x, int y) { return a[x] < a[y]; });
    sort(ordB.begin(), ordB.end(), [&](int x, int y) { return b[x] < b[y]; });

    for (int k = 0; k < n; ++k) posA[k] = ordA[k];      // 名次 k 在 A 中的位置
    for (int k = 0; k < n; ++k) rankB[ordB[k]] = k;     // B 中位置 j 的名次

    // c[j] = posA[rankB[j]]：按 B 的位置写 A 中期次相同元素的位置
    vector<int> c(n);
    for (int j = 0; j < n; ++j) c[j] = posA[rankB[j]];

    // 从右往左扫，统计每个 c[j] 右侧比它小的个数 = 逆序数
    bit.assign(n + 1, 0);
    ll inv = 0;
    for (int j = n - 1; j >= 0; --j) {
        inv += bitSum(c[j]);        // c[j] 为 0-based，查询 <= c[j]-1 的已插入个数
        bitAdd(c[j] + 1);
    }

    printf("%lld\n", inv % MOD);
    return 0;
}
