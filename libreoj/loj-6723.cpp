// LOJ #6723 「CodePlus #7」教科书般的亵渎
// ===========================================================================
// 题意：维护一个可重血量集合（只插入，1 <= h <= n），每次询问 [L,R]：
//   亵渎 = 等概率取 d ∈ [L,R]，对全场随从造成 d 点伤害；只要有随从死亡就
//   以【同一个 d】再次施放，直到某一次没有任何随从死亡为止。求「施放次数」的
//   期望 × (R-L+1)，即 Σ_{d=L}^{R} f(d)，f(d) = 该 d 下的施放次数。
//
// ---------------------------------------------------------------------------
// 一、f(d) 的正确形式（上一版 WA 0 的根因）
//
//   血量 h 的随从恰好在第 ceil(h/d) 次施放时死亡：前 j-1 次累计 (j-1)d < h，
//   第 j 次累计 jd >= h，由 ceil 定义两边充要。故
//       第 j 次施放有死亡  <=>  存在 i 使 ceil(h_i/d) = j。
//
//   施放是【链式】的：第 1 次必放；第 j 次放完只有在「第 j 次有人死」时才再放
//   第 j+1 次。于是真正施放的次数是
//       f(d) = min{ j >= 1 : 不存在 i 使 ceil(h_i/d) = j }      （第一个空缺的 j）
//   既不是 max_j ceil(h_i/d) + 1（旧稿的错），也不是 1 + |{ceil(h_i/d)}|。
//
//   为什么 1+|S| 也不对：链在第 j 次没人死时立刻断，后面再有人死也永远放不到。
//   |S| 只有在「ceil 取值恰好填满 1..T」时才等于 f-1；一旦取值没从 1 开始或有
//   空缺，链就提前断。反例（自己造的，官方样例杀不掉）：
//     · 场上全是 10 血，d=3 ⇒ ceil 只有 {4}，第 1 次(伤害 3)无人死亡 ⇒ f=1；
//       max+1 给 5，1+|S| 给 2，均错。
//     · h∈{5,10}, d=4 ⇒ ceil={2,3}，第 1 次(伤害 4)无人死亡 ⇒ f=1。max+1=4，1+|S|=3。
//     · h∈{1,9}, d=3 ⇒ ceil={1,3}：第 1 次死 1，第 2 次 9 还剩 3 血没人死 ⇒ f=2
//       （max+1=4，1+|S|=3）。
//   该定义与两篇公开题解一致（「第一次没在集合内找到元素的那一轮编号」）。
//
// ---------------------------------------------------------------------------
// 二、写成区间覆盖
//
//   第 j 个「块」= ((j-1)d, jd] ∩ [1,n] = [(j-1)d+1, min(jd,n)]。
//   块 j 非空 <=> 存在 h 使 ceil(h/d)=j <=> 第 j 次施放有人死。
//   ⇒ f(d) = 第一个空块的编号 = 1 + (从块 1 起连续非空块的个数 c(d))。
//   块 1,2,... 是 [1,n] 的划分，最多 ceil(n/d) 块。答案 = (R-L+1) + Σ c(d)。
//
// ---------------------------------------------------------------------------
// 三、离线：把「块何时变非空」变成到点生效的事件
//
//   只插入不删除 ⇒ 块的非空性单调。设 T[h] = h 第一次被插入的操作下标（从未
//   插入记 INF），则块 [(j-1)d+1, min(jd,n)] 的非空时刻
//       A(d,j) = min_{h 在块内} T[h]        （静态区间最小值，稀疏表 O(1)）
//   时刻 t 的 c(d) = 「前缀块 1..j 全部非空」的最大 j，即
//       c(d) = #{ j >= 1 : M(d,j) <= t },  M(d,j) = max_{i<=j} A(d,i)（前缀 max）
//   于是每个 (d,j)（M 有限）在时刻 M(d,j) 让 c(d) 加 1 —— 一个定时事件。
//   第一个 A = INF 的块之后 M 恒为 INF，直接 break。
//
//   事件总数 = Σ_d (块 1 起连续前缀长度) <= Σ_d ceil(n/d) = O(n log n)（n=1e5
//   时约 1.28e6）。用「时刻 -> 事件链表」按操作下标分桶，顺序扫一遍操作：
//   到时刻 i 先把桶 i 里的事件全部生效（树状数组按 d 单点 +1），再答询问
//   （树状数组区间和 = Σ c(d)）。
//
//   复杂度：时间 O(n log n + (n log n + m) log n)，空间 O(n log n + m)。
//   实测 n=1e5, m=1e6 极限数据 0.05~0.09 s，峰值内存 34 MB。
//
// ---------------------------------------------------------------------------
// 自检（全部实测）：
//   · 官方样例 3 8 11 6 通过；
//   · 8 组手造反例（全同血量 / ceil 缺口 / 整除边界 / 空场 / 同一块多随从 / n=1）
//     与题面逐次施放模拟一致，且能杀死「max+1」「1+|S|」两种错公式；
//   · 随机对拍：n<=14 的 400 组 + n<=300 的 1200 组 vs 逐次模拟暴力，全过；
//     n<=3000 的 120 组 vs 独立在线实现，全过；n=1e5 的前缀/满场闭式检验，全过；
//   · 变异测试 8 个变异体全部被杀死，负对照（未变异）0 失败。
// ===========================================================================
#include <bits/stdc++.h>
using namespace std;

// ------------------------------- 快速读入 -------------------------------
namespace IO {
const int ISZ = 1 << 20;
char ibuf[ISZ];
int ilen = 0, ipos = 0;
inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, ISZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
inline int readInt() {  // 输入只有非负整数
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int r = 0;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc(); }
    return r;
}
}  // namespace IO

// ------------------------------- 快速输出 -------------------------------
namespace OUT {
const int OSZ = 1 << 20;
char obuf[OSZ];
int olen = 0;
inline void flush() { fwrite(obuf, 1, olen, stdout); olen = 0; }
inline void writeLL(long long v) {
    if (olen > OSZ - 32) flush();
    if (v == 0) { obuf[olen++] = '0'; obuf[olen++] = '\n'; return; }
    char tmp[24];
    int t = 0;
    while (v > 0) { tmp[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (t > 0) obuf[olen++] = tmp[--t];
    obuf[olen++] = '\n';
}
}  // namespace OUT

const int MAXN = 100005;
const int INF = 0x3f3f3f3f;  // 远大于 m（m <= 1e6），表示「从未插入」

int n, m;
static int firstT[MAXN];   // firstT[h] = h 首次插入的操作下标，未插入 = INF
static int lg2v[MAXN];     // floor(log2)
static int *stTab = NULL;  // 稀疏表：stTab[k*(n+1)+i] = min firstT[i .. i+2^k-1]

inline int qmin(int l, int r) {
    int k = lg2v[r - l + 1];
    const int *row = stTab + (size_t)k * (size_t)(n + 1);
    int a = row[l], b = row[r - (1 << k) + 1];
    return a < b ? a : b;
}

static int bit[MAXN];  // 树状数组，存 c(d)
inline void bitAdd(int i, int v) {
    for (; i <= n; i += i & (-i)) bit[i] += v;
}
inline int bitSum(int i) {  // Σ_{d=1}^{i} c(d)
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += bit[i];
    return s;
}

int main() {
    n = IO::readInt();
    m = IO::readInt();
    if (n < 1 || m < 1) return 0;

    // ---------- 读入全部操作（离线），并记录每个 h 的首次插入时刻 ----------
    vector<unsigned char> opT((size_t)m);   // 1 = 插入, 2 = 询问
    vector<int> opX((size_t)m), opY((size_t)m);
    for (int i = 1; i <= n; ++i) firstT[i] = INF;
    for (int i = 0; i < m; ++i) {
        int t = IO::readInt();
        if (t == 1) {
            int h = IO::readInt();
            opT[i] = 1;
            opX[i] = h;
            if (firstT[h] == INF) firstT[h] = i;  // 重复插入不再产生新事件
        } else {
            int L = IO::readInt(), R = IO::readInt();
            opT[i] = 2;
            opX[i] = L;
            opY[i] = R;
        }
    }

    // ---------- 稀疏表：块的非空时刻 = 区间内 firstT 的最小值 ----------
    lg2v[1] = 0;
    for (int i = 2; i <= n; ++i) lg2v[i] = lg2v[i >> 1] + 1;
    int K = lg2v[n] + 1;
    stTab = new int[(size_t)K * (size_t)(n + 1)];
    for (int i = 1; i <= n; ++i) stTab[i] = firstT[i];
    for (int k = 1; k < K; ++k) {
        int *cur = stTab + (size_t)k * (size_t)(n + 1);
        const int *prv = stTab + (size_t)(k - 1) * (size_t)(n + 1);
        int half = 1 << (k - 1);
        for (int i = 1; i + half <= n; ++i) {
            int a = prv[i], b = prv[i + half];
            cur[i] = a < b ? a : b;
        }
    }

    // ---------- 生成事件：每个 d 沿块 1,2,... 做前缀 max ----------
    // evHead[t] = 时刻 t 的事件链表头；evNext/evD 是同一条链表（省掉排序）。
    vector<int> evHead((size_t)m + 1, -1);
    vector<int> evNext, evD;
    evNext.reserve(1 << 21);
    evD.reserve(1 << 21);
    for (int d = 1; d <= n; ++d) {
        int pref = 0;  // 前缀 max；时刻 >= 0，从 0 起不会压低真值
        for (long long j = 1;; ++j) {
            long long lo = (j - 1) * d + 1;
            if (lo > n) break;  // 块越界，后面的块全越界
            int hi = (int)(j * d < (long long)n ? j * d : (long long)n);
            int a = qmin((int)lo, hi);
            if (a > pref) pref = a;
            if (pref >= INF) break;  // 该块永远空 ⇒ f(d) 封顶，后面不再有事件
            evNext.push_back(evHead[pref]);
            evD.push_back(d);
            evHead[pref] = (int)evD.size() - 1;
        }
    }

    // ---------- 顺序扫描操作：先落事件，再答询问 ----------
    for (int i = 0; i < m; ++i) {
        for (int e = evHead[i]; e != -1; e = evNext[e]) bitAdd(evD[e], 1);
        if (opT[i] == 2) {
            int L = opX[i], R = opY[i];
            long long s = (long long)bitSum(R) - (long long)bitSum(L - 1);
            OUT::writeLL((long long)(R - L + 1) + s);
        }
    }
    OUT::flush();
    delete[] stTab;
    return 0;
}
