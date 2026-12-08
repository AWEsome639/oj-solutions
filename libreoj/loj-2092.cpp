// LOJ 2092 「ZJOI2016」大森林
// 离线扫描树编号 i = 1..n，用 LCT 维护 "第 i 棵树的虚/实节点树"：
//  * 每个 0 操作产生的节点 v 是实点（边权 1），其父固定为 "它出现时刻之前最近的 1 操作虚点"
//    （没有则节点 1）；v 在 i ∈ [l_v, r_v] 时被 link，出去时 cut。
//  * 每个 1 操作产生一个虚点 p（边权 0），其父为 x_p（当 i 同时属于 p 与 x_p 的区间，即该操作生效）
//    否则挂到 "上一个 1 操作虚点"（没有则节点 1）。这样虚点链自动跳过不生效的 1 操作。
//  * 每步把不生效的虚点切回、把生效的挂到 x 上，再把 0 操作节点 cut/link，按顺序在 LCT 上
//    查询 dist(u,v) = dep(u)+dep(v)-2*dep(lca)（access(u) 后 access(v) 的返回值即 lca）。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

// ---------- fast input ----------
static const int BUFSZ = 1 << 20;
static char inbuf[BUFSZ];
static int inpos = 0, inlen = 0;
static inline int readInt() {
    while (inpos < inlen && (inbuf[inpos] < '0' || inbuf[inpos] > '9')) inpos++;
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, BUFSZ, stdin);
        inpos = 0;
        if (inlen <= 0) return 0;
        while (inpos < inlen && (inbuf[inpos] < '0' || inbuf[inpos] > '9')) inpos++;
    }
    int x = 0;
    while (inpos < inlen && inbuf[inpos] >= '0' && inbuf[inpos] <= '9') {
        x = x * 10 + (inbuf[inpos] - '0');
        inpos++;
        if (inpos >= inlen) {
            inlen = (int)fread(inbuf, 1, BUFSZ, stdin);
            inpos = 0;
            if (inlen <= 0) return x;
        }
    }
    return x;
}

// ---------- LCT (rooted, no makeroot/rev) ----------
static const int MAXN = 400005;
static int ch[MAXN][2], fa[MAXN], val[MAXN];
static long long sm[MAXN];

static inline bool isroot(int x) {
    int f = fa[x];
    return f == 0 || (ch[f][0] != x && ch[f][1] != x);
}
static inline void pushup(int x) { sm[x] = sm[ch[x][0]] + sm[ch[x][1]] + val[x]; }
static inline void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    int w = ch[x][k ^ 1];
    if (!isroot(y)) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][k ^ 1] = y; fa[y] = x;
    ch[y][k] = w; if (w) fa[w] = y;
    pushup(y); pushup(x);
}
static inline void splay(int x) {
    while (!isroot(x)) {
        int y = fa[x], z = fa[y];
        if (!isroot(y)) rotate(((ch[y][0] == x) ^ (ch[z][0] == y)) ? x : y);
        rotate(x);
    }
}
static inline int access(int x) {
    int y = 0;
    for (; x; x = fa[y = x]) {
        splay(x);
        ch[x][1] = y;
        pushup(x);
    }
    return y;
}
static inline void cutpar(int x) {
    access(x); splay(x);
    int l = ch[x][0];
    if (l) { ch[x][0] = 0; fa[l] = 0; pushup(x); }
}
static inline void linkto(int x, int p) { fa[x] = p; }

// ---------- problem data ----------
struct Op { int t, l, r, x, u, v; };
static Op ops[200005];
struct Ev { int type, id; };  // 0 = OFF1, 1 = CUT0, 2 = LINK0, 3 = ON1
static vector<Ev> ev[100005];
struct Qr { int u, v, qid; };
static vector<Qr> qs[100005];

int main() {
    int n = readInt(), m = readInt();
    int C0 = 0;
    for (int i = 0; i < m; i++) {
        int t = readInt();
        ops[i].t = t;
        if (t == 0) { ops[i].l = readInt(); ops[i].r = readInt(); C0++; }
        else if (t == 1) { ops[i].l = readInt(); ops[i].r = readInt(); ops[i].x = readInt(); }
        else { ops[i].x = readInt(); ops[i].u = readInt(); ops[i].v = readInt(); }
    }
    int V0 = C0 + 1;             // 实点 id: 1..V0 ; 虚点 id: V0+1 ...
    vector<int> la(V0 + 1), ra(V0 + 1);
    la[1] = 1; ra[1] = n;
    static int parent0[MAXN], fallback[MAXN], target[MAXN];
    int last1 = 1, cnt0 = 0, virt = 0;
    val[1] = 0; sm[1] = 0;
    vector<long long> ans;
    vector<Qr> queries;  // temp in order
    for (int i = 0; i < m; i++) {
        Op &o = ops[i];
        if (o.t == 0) {
            int label = 2 + cnt0++;
            la[label] = o.l; ra[label] = o.r;
            parent0[label] = last1;
            val[label] = 1; sm[label] = 1;
            if (o.l <= o.r) {
                ev[o.l].push_back({2, label});
                if (o.r + 1 <= n) ev[o.r + 1].push_back({1, label});
            }
        } else if (o.t == 1) {
            int vp = V0 + (++virt);
            val[vp] = 0; sm[vp] = 0;
            fallback[vp] = last1;
            target[vp] = o.x;
            fa[vp] = last1;    // 初始（不生效）挂在 fallback 上
            int Lx = la[o.x], Rx = ra[o.x];
            int L = max(o.l, Lx), R = min(o.r, Rx);
            if (L <= R) {
                ev[L].push_back({3, vp});
                if (R + 1 <= n) ev[R + 1].push_back({0, vp});
            }
            last1 = vp;
        } else {
            Qr q; q.u = o.u; q.v = o.v; q.qid = (int)queries.size();
            queries.push_back(q);
            qs[o.x].push_back(q);
            // 记录答案槽位
            ans.push_back(0);
        }
    }
    (void)queries;
    for (int i = 1; i <= n; i++) {
        if (ev[i].empty() && qs[i].empty()) continue;
        // 1) 失效虚点：先切回 fallback
        for (size_t k = 0; k < ev[i].size(); k++)
            if (ev[i][k].type == 0) { int p = ev[i][k].id; cutpar(p); linkto(p, fallback[p]); }
        // 2) 0 操作节点离开
        for (size_t k = 0; k < ev[i].size(); k++)
            if (ev[i][k].type == 1) cutpar(ev[i][k].id);
        // 3) 0 操作节点进入
        for (size_t k = 0; k < ev[i].size(); k++)
            if (ev[i][k].type == 2) linkto(ev[i][k].id, parent0[ev[i][k].id]);
        // 4) 虚点生效：挂到 target
        for (size_t k = 0; k < ev[i].size(); k++)
            if (ev[i][k].type == 3) { int p = ev[i][k].id; cutpar(p); linkto(p, target[p]); }
        // 5) 回答询问
        for (size_t k = 0; k < qs[i].size(); k++) {
            int u = qs[i][k].u, v = qs[i][k].v, qi = qs[i][k].qid;
            access(u); splay(u);
            long long su = sm[u];
            int L = access(v); splay(v);
            long long sv = sm[v];
            access(L); splay(L);
            long long sl = sm[L];
            ans[qi] = su + sv - 2 * sl;
        }
    }
    for (size_t i = 0; i < ans.size(); i++) printf("%lld\n", ans[i]);
    return 0;
}
