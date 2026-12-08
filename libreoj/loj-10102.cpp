// LibreOJ #10102 「一本通 3.6 练习 3」旅游航道
// 统计无向图（多组数据，以 0 0 结束）中桥（割边）的数目；允许重边、自环，允许多连通块。
// 算法：Tarjan dfn/low。树边 (u,v)（v 是 u 的儿子）是桥 <=> low[v] > dfn[u]。
// 实现要点：
//   1) 迭代（显式栈）而非递归，30000 深链也不会爆栈；
//   2) 跳过父边用「边编号 e == par[v]^1」，不用父顶点 —— 否则重边会把桥误判/漏判；
//   3) 流式输入（按块补充），输入再大也不会被截断。
#include <bits/stdc++.h>
using namespace std;

static const size_t IN_CHUNK = 1 << 16;
static char inbuf[IN_CHUNK];
static size_t inLen = 0, inPos = 0;

static inline int gc() {
    if (inPos == inLen) {
        inLen = fread(inbuf, 1, IN_CHUNK, stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return (unsigned char)inbuf[inPos++];
}

// 读到下一个整数；EOF 时返回 0（配合 0 0 终止符自然收尾）
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

int main() {
    vector<int> head, to, nxt, dfn, low, cur, par, stk;
    string out;

    while (true) {
        int m = readInt();
        int n = readInt();
        if (m == 0 && n == 0) break;          // 终止行，同时兜住 EOF

        // ---- 建图：无向边 i 展开成有向边 2i (a->b) 与 2i+1 (b->a)，互为 e^1 ----
        head.assign(m + 1, -1);
        to.assign(2 * (size_t)n, 0);
        nxt.assign(2 * (size_t)n, -1);
        int ec = 0;
        for (int i = 0; i < n; ++i) {
            int a = readInt(), b = readInt();
            to[ec] = b; nxt[ec] = head[a]; head[a] = ec; ++ec;   // 2i   : a -> b
            to[ec] = a; nxt[ec] = head[b]; head[b] = ec; ++ec;   // 2i+1 : b -> a
        }

        // ---- 迭代 Tarjan ----
        dfn.assign(m + 1, 0);
        low.assign(m + 1, 0);
        cur.assign(m + 1, -1);
        par.assign(m + 1, -1);      // 进入 v 用的那条有向边编号
        long long bridges = 0;
        int timer = 0;
        if (stk.capacity() < (size_t)m + 1) stk.reserve((size_t)m + 1);

        for (int root = 1; root <= m; ++root) {
            if (dfn[root]) continue;
            dfn[root] = low[root] = ++timer;
            cur[root] = head[root];
            stk.clear();
            stk.push_back(root);
            while (!stk.empty()) {
                int v = stk.back();
                int e = cur[v];
                if (e != -1) {
                    cur[v] = nxt[e];
                    if (e == (par[v] ^ 1)) continue;  // 只跳过「来路那条边」，重边因此不被误跳
                    int w = to[e];
                    if (!dfn[w]) {                    // 树边，继续向下
                        par[w] = e;
                        dfn[w] = low[w] = ++timer;
                        cur[w] = head[w];
                        stk.push_back(w);
                    } else if (dfn[w] < low[v]) {     // 回边；指向后代的边不会降低 low，无害
                        low[v] = dfn[w];
                    }
                } else {                              // v 处理完毕，回溯
                    stk.pop_back();
                    int p = par[v];
                    if (p != -1) {
                        int u = to[p ^ 1];            // 父边 p 是 u -> v，故 u = to[p^1]
                        if (low[v] > dfn[u]) ++bridges;
                        if (low[v] < low[u]) low[u] = low[v];
                    }
                }
            }
        }

        // 输出该组答案
        out += to_string(bridges);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
