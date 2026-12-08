// UOJ 591 新年的密码锁
// 模型：q 条链构成「相交图」（两链相交(共享树点)即相连，权为拆链代价）。
//       求最小代价拆链使剩余链集不连通；不可能则 -1。
// 归约：最小点割 = min over 树边 e of (跨过 e 的链权和)，且只取「e 两侧各存在一条完整落在一侧的链」的 e。
//       形式化：答案 = min over proper c of crossing(c)，
//         in[c]  = 两端都在 subtree(c) 的链权和，out[c] = 两端都在 subtree(c) 外的链权和，
//         proper(c) <=> in[c]>0 && out[c]>0，crossing(c) = 跨过 (par[c],c) 的链权和。
// 维护：crossing(c) = subtreeSum(D)，D 上 u+=w, v+=w, lca-=2w  => 点更新 = 对祖先链做 root-path add。
//       in/out 只增不减 => 每个点至多「变 proper 一次」，用 A∩C 的「≤3 条 root path 并」结构均摊 O(n) 枚举激活。
// 复杂度 O((n+q) log^2 n)。标准 IO + main。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;

static const int MAXN = 200005;
static const ll INF = 4000000000000000000LL;  // 4e18，非激活哨兵（漂移 < 6e14）

int n, q;
vector<int> g[MAXN];
int par[MAXN], dep[MAXN], sz[MAXN], hv[MAXN], hd[MAXN], ps[MAXN], tin[MAXN], tout[MAXN];
int stk[MAXN], ord[MAXN], oc;
int timer_ = 0;

ll bitD[MAXN], bitE[MAXN], bitL[MAXN];
ll total = 0;
bool inA[MAXN];   // in[c] > 0（subtree 内含某条链的 lca）——只增
bool act[MAXN];   // 已成为 proper 并写入线段树
int leafs[8], nl = 0;  // A∩C 表示为若干 root path 的并，存最深端点

static inline void badd(ll *b, int i, ll v) { for (; i <= n; i += i & (-i)) b[i] += v; }
static inline ll bsum(ll *b, int i) { ll s = 0; for (; i > 0; i -= i & (-i)) s += b[i]; return s; }
static inline ll subSum(ll *b, int u) { return bsum(b, tout[u]) - bsum(b, tin[u] - 1); }

ll st[MAXN << 2], lz[MAXN << 2];
void build(int i, int l, int r) {
    st[i] = INF; lz[i] = 0;
    if (l == r) return;
    int m = (l + r) >> 1;
    build(i << 1, l, m); build(i << 1 | 1, m + 1, r);
}
static inline void apply_(int i, ll v) { st[i] += v; lz[i] += v; }
static inline void push(int i) {
    if (lz[i]) { apply_(i << 1, lz[i]); apply_(i << 1 | 1, lz[i]); lz[i] = 0; }
}
void rupd(int i, int l, int r, int ql, int qr, ll v) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { apply_(i, v); return; }
    push(i);
    int m = (l + r) >> 1;
    rupd(i << 1, l, m, ql, qr, v);
    rupd(i << 1 | 1, m + 1, r, ql, qr, v);
    st[i] = min(st[i << 1], st[i << 1 | 1]);
}
void setp(int i, int l, int r, int p, ll v) {
    if (l == r) { st[i] = v; lz[i] = 0; return; }
    push(i);
    int m = (l + r) >> 1;
    if (p <= m) setp(i << 1, l, m, p, v);
    else setp(i << 1 | 1, m + 1, r, p, v);
    st[i] = min(st[i << 1], st[i << 1 | 1]);
}
// 把 v 加到 x 的所有祖先（含 x）对应的 crossing 上
void rootPathAdd(int x, ll v) {
    while (hd[x] != 1) { rupd(1, 1, n, ps[hd[x]], ps[x], v); x = par[hd[x]]; }
    rupd(1, 1, n, ps[1], ps[x], v);
}
int lca(int u, int v) {
    while (hd[u] != hd[v]) {
        if (dep[hd[u]] > dep[hd[v]]) u = par[hd[u]]; else v = par[hd[v]];
    }
    return dep[u] < dep[v] ? u : v;
}
static inline bool isAnc(int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; }

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    if (n < 1 || n > MAXN - 5 || q < 0 || q > MAXN - 5) abort();   // 超限：直接中止，不越界读
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) abort();
        if (x < 1 || x > n || y < 1 || y > n) abort();
        g[x].push_back(y); g[y].push_back(x);
    }
    // --- 预处理：父/深度/前序 ---
    int sp = 0;
    stk[sp++] = 1; par[1] = 0; dep[1] = 0; oc = 0;
    while (sp) {
        int u = stk[--sp];
        ord[oc++] = u; tin[u] = ++timer_;
        for (size_t i = 0; i < g[u].size(); i++) {
            int w = g[u][i];
            if (w == par[u]) continue;
            par[w] = u; dep[w] = dep[u] + 1; stk[sp++] = w;
        }
    }
    for (int i = oc - 1; i >= 0; i--) {  // 逆前序 => 子树大小
        int u = ord[i];
        sz[u] = 1; hv[u] = 0;
        for (size_t k = 0; k < g[u].size(); k++) {
            int w = g[u][k];
            if (w == par[u]) continue;
            sz[u] += sz[w];
            if (!hv[u] || sz[w] > sz[hv[u]]) hv[u] = w;
        }
        tout[u] = tin[u] + sz[u] - 1;
    }
    // --- 重链剖分：位置 ---
    int cur = 0;
    sp = 0; stk[sp++] = 1; hd[1] = 1;
    while (sp) {
        int u = stk[--sp];
        int x = u;
        while (x) {
            hd[x] = u; ps[x] = ++cur;
            for (size_t k = 0; k < g[x].size(); k++) {
                int w = g[x][k];
                if (w != par[x] && w != hv[x]) { hd[w] = w; stk[sp++] = w; }
            }
            x = hv[x];
        }
    }
    build(1, 1, n);
    for (int qi = 0; qi < q; qi++) {
        int u, v; ll w;
        if (scanf("%d %d %lld", &u, &v, &w) != 3) abort();
        if (u < 1 || u > n || v < 1 || v > n || u == v || w < 1 || w > 1000000000LL) abort();
        int l = lca(u, v);
        total += w;
        badd(bitD, tin[u], w); badd(bitD, tin[v], w); badd(bitD, tin[l], -2 * w);
        badd(bitE, tin[u], w); badd(bitE, tin[v], w);
        badd(bitL, tin[l], w);
        rootPathAdd(u, w); rootPathAdd(v, w); rootPathAdd(l, -2 * w);

        // (1) in 从 0 变正的节点：root..l 上尚未在 A 的一段（自底向上走，均摊）
        int newLeaf = 0;
        {
            int x = l; bool foundC = false;
            while (x && !inA[x]) {
                inA[x] = true;
                ll ix = subSum(bitL, x);
                ll ex = subSum(bitE, x);
                ll ox = total - ex + ix;   // 完全落在 subtree(x) 外的链权和
                if (ox > 0) {              // 立刻 proper
                    act[x] = true;
                    setp(1, 1, n, ps[x], subSum(bitD, x));
                } else if (!foundC) {      // 之后的祖先同样 out==0（单调），归入 A∩C
                    foundC = true; newLeaf = x;
                }
                x = par[x];
            }
        }
        // (2) out 从 0 变正的节点：旧 A∩C 中不在 root..u / root..v 上的部分
        int cand[8], nc = 0;
        for (int i = 0; i < nl; i++) {
            int a = leafs[i];
            int q1 = lca(a, u), q2 = lca(a, v);
            int qq = (dep[q1] >= dep[q2]) ? q1 : q2;   // root..a ∩ (root..u ∪ root..v) = root..qq
            int x = a;
            while (x != qq) {
                if (!act[x]) { act[x] = true; setp(1, 1, n, ps[x], subSum(bitD, x)); }
                x = par[x];
            }
            cand[nc++] = qq;
        }
        if (newLeaf) cand[nc++] = newLeaf;
        // 归并为「root path 并」的极小端点集（≤3 个，彼此不可互达）
        for (int i = 0; i < nc; i++)
            for (int j = i + 1; j < nc; j++)
                if (dep[cand[j]] > dep[cand[i]]) { int t = cand[i]; cand[i] = cand[j]; cand[j] = t; }
        nl = 0;
        for (int i = 0; i < nc; i++) {
            bool ok = true;
            for (int k = 0; k < nl; k++) if (isAnc(cand[i], leafs[k])) { ok = false; break; }
            if (ok) leafs[nl++] = cand[i];
        }

        ll m = st[1];
        if (m >= INF / 2) printf("-1\n");
        else printf("%lld\n", m);
    }
    return 0;
}
