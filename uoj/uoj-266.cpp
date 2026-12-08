// UOJ #266 【清华集训2016】Alice和Bob又在玩游戏
// 标准 IO（附件仅样例 .in/.ans，无 .h/grader.cpp）=> 需要 main
//
// 做法：删掉 x 及其所有未删祖先  <==>  Green Hackenbush 删边
// 对节点 u 定义 A_u = 删除 u 子树中某个点后 剩余局面的 SG 异或值集合
//   base = xor_{v child of u} sg(v)          (直接删 u 本身 => 剩余 base)
//   A_u  = {base} U { base ^ sg(v) ^ t : t in A_v }
//   sg(u) = mex(A_u)
// 森林整体 SG = 各树根 sg 的异或，非 0 则 Alice 胜。
// A_v 需要「整体异或常数」(lazy tag) + 「合并」+ 「mex」 => 01-Trie 合并。
// 复杂度 O(n log n)，值域 2^17 足够（每棵大小 <= 5e4，mex <= |A|）。

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

const int TRIE_DEPTH = 17;      // 覆盖 [0, 2^17)，足够 n <= 5e4 的每棵树
const int MAX_NODE = 2000000;   // 每测试点插入次数 <= n <= 1e5，每次最多 17 个新点
const int MAX_V = 200005;

int s_ch0[MAX_NODE], s_ch1[MAX_NODE], s_cnt[MAX_NODE], s_tag[MAX_NODE];
int s_tot;

inline int newNode() {
    ++s_tot;
    s_ch0[s_tot] = 0;
    s_ch1[s_tot] = 0;
    s_cnt[s_tot] = 0;
    s_tag[s_tot] = 0;
    return s_tot;
}

// tag 语义：该节点(深度 d，覆盖 bit d-1..0)的整棵子树还需异或 tag
inline void pushdown(int t, int d) {
    int x = s_tag[t];
    if (!x) return;
    if ((x >> (d - 1)) & 1) {
        int tmp = s_ch0[t]; s_ch0[t] = s_ch1[t]; s_ch1[t] = tmp;
    }
    int low = x & ((1 << (d - 1)) - 1);
    if (s_ch0[t]) s_tag[s_ch0[t]] ^= low;
    if (s_ch1[t]) s_tag[s_ch1[t]] ^= low;
    s_tag[t] = 0;
}

// 插入 v（v 为「逻辑」值）；added 报告是否真的新增
int ins(int t, int d, int v, bool &added) {
    if (!t) t = newNode();
    if (d == 0) {
        if (!s_cnt[t]) { s_cnt[t] = 1; added = true; }
        return t;
    }
    pushdown(t, d);
    int b = (v >> (d - 1)) & 1;
    if (b == 0) s_ch0[t] = ins(s_ch0[t], d - 1, v, added);
    else        s_ch1[t] = ins(s_ch1[t], d - 1, v, added);
    if (added) ++s_cnt[t];
    return t;
}

int mergeTrie(int a, int b, int d) {
    if (!a) return b;
    if (!b) return a;
    if (d == 0) { s_cnt[a] = 1; return a; }   // 同一值，去重计数仍为 1
    pushdown(a, d);
    pushdown(b, d);
    s_ch0[a] = mergeTrie(s_ch0[a], s_ch0[b], d - 1);
    s_ch1[a] = mergeTrie(s_ch1[a], s_ch1[b], d - 1);
    s_cnt[a] = s_cnt[s_ch0[a]] + s_cnt[s_ch1[a]];
    return a;
}

// 调用前提：子树 t 未满（cnt < 2^d）
int mexOf(int t, int d) {
    if (!t) return 0;
    if (d == 0) return 0;
    pushdown(t, d);
    int l = s_ch0[t];
    if (l && s_cnt[l] == (1 << (d - 1))) return (1 << (d - 1)) + mexOf(s_ch1[t], d - 1);
    return mexOf(l, d - 1);
}

// ---- 输入 ----
const int IBUF = 1 << 22;
char s_ibuf[IBUF];
int s_ipos = 0, s_ilen = 0;

inline int gc() {
    if (s_ipos == s_ilen) {
        s_ilen = (int)fread(s_ibuf, 1, IBUF, stdin);
        s_ipos = 0;
        if (s_ilen <= 0) return -1;
    }
    return s_ibuf[s_ipos++];
}
inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c < 0) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// ---- 图 ----
int s_head[MAX_V], s_nxt[2 * MAX_V], s_to[2 * MAX_V], s_ecnt;
inline void addEdge(int a, int b) {
    ++s_ecnt;
    s_to[s_ecnt] = b;
    s_nxt[s_ecnt] = s_head[a];
    s_head[a] = s_ecnt;
}

int s_rt[MAX_V], s_sg[MAX_V], s_par[MAX_V];
int s_q[MAX_V], s_ord[MAX_V];
char s_vis[MAX_V];

}  // namespace

int main() {
    int T = readInt();
    char out[64];
    int outLen = 0;
    for (int tc = 0; tc < T; ++tc) {
        int n = readInt();
        int m = readInt();
        s_ecnt = 0;
        for (int i = 1; i <= n; ++i) {
            s_head[i] = 0;
            s_vis[i] = 0;
            s_rt[i] = 0;
            s_sg[i] = 0;
            s_par[i] = 0;
        }
        for (int i = 0; i < m; ++i) {
            int a = readInt(), b = readInt();
            addEdge(a, b);
            addEdge(b, a);
        }
        s_tot = 0;
        int total = 0;
        for (int root = 1; root <= n; ++root) {
            if (s_vis[root]) continue;         // 编号递增 => 该连通块最小点即根
            int qh = 0, qt = 0, oc = 0;
            s_par[root] = 0;
            s_vis[root] = 1;
            s_q[qt++] = root;
            while (qh < qt) {
                int u = s_q[qh++];
                s_ord[oc++] = u;
                for (int e = s_head[u]; e; e = s_nxt[e]) {
                    int v = s_to[e];
                    if (!s_vis[v]) { s_vis[v] = 1; s_par[v] = u; s_q[qt++] = v; }
                }
            }
            for (int i = oc - 1; i >= 0; --i) {
                int u = s_ord[i];
                int base = 0;
                for (int e = s_head[u]; e; e = s_nxt[e]) {
                    int v = s_to[e];
                    if (v == s_par[u]) continue;
                    base ^= s_sg[v];
                }
                int t = 0;
                for (int e = s_head[u]; e; e = s_nxt[e]) {
                    int v = s_to[e];
                    if (v == s_par[u]) continue;
                    int w = base ^ s_sg[v];
                    if (w) s_tag[s_rt[v]] ^= w;    // 整体异或 lazy
                    t = mergeTrie(t, s_rt[v], TRIE_DEPTH);
                }
                bool added = false;
                t = ins(t, TRIE_DEPTH, base, added);
                s_rt[u] = t;
                s_sg[u] = mexOf(t, TRIE_DEPTH);
            }
            total ^= s_sg[root];
        }
        const char *s = total ? "Alice" : "Bob";
        while (*s) out[outLen++] = *s++;
        out[outLen++] = '\n';
    }
    fwrite(out, 1, outLen, stdout);
    return 0;
}
