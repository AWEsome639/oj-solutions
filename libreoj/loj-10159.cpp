// LibreOJ #10159  「一本通 5.2 练习 2」旅游规划
// 题意：树，输出所有“位于某条最长路径上”的结点编号（点集之并），按编号升序。
//
// 做法（自推，O(n) reroot）：
//   把树扎在 0。对每个点 v 的每个邻居方向定义高度
//       h(v,u) = max{ dist(v,x) : x 在 v 经 u 的那一侧 }            (u 是 v 的邻居)
//   一条经过 v 的路径，两个端点必然落在 v 的两个不同方向里；若其中一端就是 v，
//   就用长度 0 的“空方向”顶替（每个点恰好有一个空方向）。于是过 v 的路径长度
//   必为 h(v,u1)+h(v,u2)（u1≠u2）或 h(v,u)+0。设直径（按边数）为 D，则
//       v 在某条最长路径上  <=>  {0} ∪ {h(v,u)} 中最大两个数之和等于 D。
//   (<=) 取到和为 D 的那对方向，对应路径长度恰是 D，故 v 被某条最长路径穿过；
//   (=>) 若 v 在某条最长路径上，那条路径给出一对和 D 的数 h_i+h_j = D；
//        而任何一对都 <= D，于是最大的一对 h1+h2 满足 h1+h2 >= h_i+h_j = D
//        且 h1+h2 <= D ⇒ h1+h2 = D。
//   h(v,父) 就是 up[v]（reroot 得来），h(v,子) 就是 down[子]+1。
//   直径 D = max_v (h1[v]+h2[v]) —— 即“过 v 的最长路径”取最大。
//
// 细节：v 的“空方向”只补一个 0，不重复计数；n=1 时 h1=h2=0=D，自然输出 0。
// 全程只用加法与比较，没有 clamp，也没有对 int 做 >=32 位的移位。

#include <bits/stdc++.h>
using namespace std;

namespace io {
static const int IN_BUF = 1 << 16;
static char ibuf[IN_BUF];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IN_BUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = x * sign;
    return true;
}
static char obuf[1 << 20];
static int opos = 0;
static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
}
static inline void writeInt(int x) {
    if (opos + 12 >= (1 << 20)) flushOut();
    if (x == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    char tmp[12];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}
}  // namespace io

int main() {
    int n;
    if (!io::readInt(n) || n <= 0) return 0;

    vector<int> head((size_t)n, -1), nxt, to;
    nxt.reserve((size_t)(2 * (n - 1)) + 2);
    to.reserve((size_t)(2 * (n - 1)) + 2);
    for (int i = 0; i + 1 < n; ++i) {
        int u, v;
        io::readInt(u);
        io::readInt(v);
        to.push_back(v); nxt.push_back(head[(size_t)u]); head[(size_t)u] = (int)to.size() - 1;
        to.push_back(u); nxt.push_back(head[(size_t)v]); head[(size_t)v] = (int)to.size() - 1;
    }

    vector<int> par((size_t)n, -2), order;
    order.reserve((size_t)n);
    par[0] = -1;
    order.push_back(0);
    for (size_t qi = 0; qi < order.size(); ++qi) {
        int v = order[qi];
        for (int e = head[(size_t)v]; e != -1; e = nxt[(size_t)e]) {
            int u = to[(size_t)e];
            if (u == par[(size_t)v]) continue;
            par[(size_t)u] = v;
            order.push_back(u);
        }
    }

    // down[v]：v 到其子树内最远点的距离（叶子为 0，即 v 自己）
    vector<int> down((size_t)n, 0);
    for (int i = n - 1; i >= 1; --i) {
        int v = order[(size_t)i];
        int p = par[(size_t)v];
        if (down[(size_t)v] + 1 > down[(size_t)p]) down[(size_t)p] = down[(size_t)v] + 1;
    }

    vector<int> up((size_t)n, 0);       // up[v]：v 经父亲方向能到的最远距离；根没有该方向
    vector<char> hasUp((size_t)n, 0);
    vector<int> h1((size_t)n, 0), h2((size_t)n, 0);

    for (size_t qi = 0; qi < order.size(); ++qi) {
        int v = order[qi];
        int b1 = 0, b2 = 0, src1 = -2;  // 初值 0 = v 自身那个空方向；src1=-2 表示“无来源”
        // 用显式栈式插入维护 top1/top2（同值允许出现两次，因为方向不同）
        auto add = [&](int val, int src) {
            if (val > b1) { b2 = b1; b1 = val; src1 = src; }
            else if (val > b2) { b2 = val; }
        };
        if (hasUp[(size_t)v]) add(up[(size_t)v], -1);
        for (int e = head[(size_t)v]; e != -1; e = nxt[(size_t)e]) {
            int c = to[(size_t)e];
            if (c == par[(size_t)v]) continue;
            add(down[(size_t)c] + 1, c);
        }
        h1[(size_t)v] = b1;
        h2[(size_t)v] = b2;
        // 给每个儿子算 up：v 处“排除该儿子方向”后的最大高度，再加 1（v 自己到儿子这条边）
        for (int e = head[(size_t)v]; e != -1; e = nxt[(size_t)e]) {
            int c = to[(size_t)e];
            if (c == par[(size_t)v]) continue;
            int bestExcl = (src1 != c) ? b1 : b2;  // 不含 c 方向的最大高度（0 = v 自身）
            up[(size_t)c] = 1 + (bestExcl > 0 ? bestExcl : 0);
            hasUp[(size_t)c] = 1;
        }
    }

    int D = 0;
    for (int v = 0; v < n; ++v) {
        int through = h1[(size_t)v] + h2[(size_t)v];
        if (through > D) D = through;
    }

    for (int v = 0; v < n; ++v) {
        int through = h1[(size_t)v] + h2[(size_t)v];
        if (through == D) io::writeInt(v);
    }
    io::flushOut();
    return 0;
}
