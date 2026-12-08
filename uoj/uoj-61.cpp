// UOJ #61 【UR #5】怎样更有力气
// 标准 IO，单组数据，输出一行 long long。
//
// 模型：
//   每天在树上一条链 P_t 上可建"链内任意点对"（除该天的 p 条禁令），每条 w_t。
//   最终要全图连通 => 最优解是 n-1 条边（多建必劣），等价于对点对 (a,b) 取
//     cost(a,b) = min{ w_t : a,b 都在 P_t 且 (t,a,b) 不是禁令 }
//   的完全图上跑 Kruskal。故按 w_t 升序处理每一天，能合并就合并。
//
// 单天做法（题解核心）：若当天链上点数 > 限制数，则链内必全连通；即使链内
//   有禁令，仍可"以某点为星心"连通全链。于是每天：取当前端点为星心 x，
//   沿链往上（v->lca、u->lca）尝试 (a,x) 建边；同块用"向祖先跳跃并查集"跳过，
//   禁令就跳过，否则合并。每个被检查的点对不是禁令就是最终生成树的边
//   => 总检查次数 O(n+p)。
// 本机 /usr/bin/g++ 实为 Apple clang，没有 <bits/stdc++.h>：所有用到的头全显式包含
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <climits>
#include <cmath>
#include <vector>
#include <algorithm>
#include <functional>
#include <numeric>
#include <utility>
#include <string>
#include <queue>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>

using namespace std;

static const int MAXN = 300005;
static const int LOG = 20;   // 2^19 > 3e5

static int n, m, p;
static int anc[LOG][MAXN];   // 倍增祖先
static int tfa[MAXN];        // 树上父亲
static int dep[MAXN];
static int jmp[MAXN];        // 跳跃指针：仅当 (x, tfa[x]) 同块时置为 tfa[x]
static int rep_[MAXN];       // 所在连通块代表
static long long ans = 0;

static vector<int> ch[MAXN];    // 树儿子
static vector<int> mem[MAXN];   // 每块的点表（启发式合并）

struct Day {
    int v, u, id;
    long long w;
};
static Day days_[MAXN];

static inline bool cmpDay(const Day &a, const Day &b) { return a.w < b.w; }

// 跳跃并查集 find：返回 x 向上"整段同块"能到的最高祖先（迭代+路径压缩）
static int gf(int x) {
    int r = x;
    while (jmp[r]) r = jmp[r];
    while (jmp[x]) {
        int nx = jmp[x];
        jmp[x] = r;
        x = nx;
    }
    return r;
}

static void unite(int a, int b) {
    if (a == b) return;
    if (mem[a].size() > mem[b].size()) swap(a, b);
    // 把较小的块 a 并入 b
    for (size_t i = 0; i < mem[a].size(); ++i) {
        int x = mem[a][i];
        rep_[x] = b;
        mem[b].push_back(x);
        int pa = tfa[x];
        if (pa && rep_[pa] == b) jmp[x] = pa;          // 父边现在同块 -> 可向上跳
        for (size_t k = 0; k < ch[x].size(); ++k) {
            int z = ch[x][k];
            if (rep_[z] == b) jmp[z] = x;              // 子边现在同块
        }
    }
    vector<int>().swap(mem[a]);
}

static int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    int d = dep[x] - dep[y];
    for (int k = 0; k < LOG; ++k)
        if (d >> k & 1) x = anc[k][x];
    if (x == y) return x;
    for (int k = LOG - 1; k >= 0; --k)
        if (anc[k][x] != anc[k][y]) { x = anc[k][x]; y = anc[k][y]; }
    return tfa[x];
}

// 限制关系：key = ((id*(n+1) + a)*(n+1) + b), a<b
static unordered_set<long long> forb;
static inline long long fkey(int id, int a, int b) {
    if (a > b) swap(a, b);
    return ((long long)id * (n + 1) + a) * (n + 1) + b;
}

static inline bool isForb(int id, int a, int b) {
    return forb.find(fkey(id, a, b)) != forb.end();
}

static inline int readInt() {
    int x = 0;
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) { fprintf(stderr, "unexpected EOF\n"); abort(); }
        c = getchar();
    }
    bool neg = false;
    if (c == '-') { neg = true; c = getchar(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return neg ? -x : x;
}

int main() {
    n = readInt(); m = readInt(); p = readInt();
    if (n > MAXN - 5 || m > MAXN - 5 || p > MAXN - 5) {
        fprintf(stderr, "size limit exceeded: n=%d m=%d p=%d\n", n, m, p);
        abort();
    }
    dep[0] = 0;
    for (int i = 1; i <= n; ++i) { tfa[i] = 0; dep[i] = 0; jmp[i] = 0; rep_[i] = i; }
    dep[1] = 1;
    for (int i = 2; i <= n; ++i) {
        int f = readInt();
        tfa[i] = f;
        ch[f].push_back(i);
        dep[i] = dep[f] + 1;
    }
    memset(anc[0], 0, sizeof(anc[0]));
    for (int i = 1; i <= n; ++i) anc[0][i] = tfa[i];
    for (int k = 1; k < LOG; ++k)
        for (int i = 1; i <= n; ++i) anc[k][i] = anc[k - 1][anc[k - 1][i]];

    for (int i = 1; i <= m; ++i) {
        int v = readInt(), u = readInt();
        long long w = (long long)readInt();
        if (v < 1 || v > n || u < 1 || u > n || v == u || w < 1) {
            fprintf(stderr, "bad day %d\n", i);
            abort();
        }
        days_[i].v = v; days_[i].u = u; days_[i].w = w; days_[i].id = i;
    }
    forb.reserve((size_t)p * 2 + 16);
    forb.max_load_factor(0.7f);
    for (int i = 0; i < p; ++i) {
        int t = readInt(), a = readInt(), b = readInt();
        if (a > b) swap(a, b);
        forb.insert(((long long)t * (n + 1) + a) * (n + 1) + b);
    }

    sort(days_ + 1, days_ + m + 1, cmpDay);

    for (int i = 1; i <= n; ++i) { mem[i].clear(); mem[i].push_back(i); rep_[i] = i; }

    for (int di = 1; di <= m; ++di) {
        int X = days_[di].v, Y = days_[di].u, id = days_[di].id;
        long long W = days_[di].w;
        int cen = lca(X, Y);
        int x = X, y = Y;
        while (dep[gf(x)] > dep[cen] || dep[gf(y)] > dep[cen]) {
            if (dep[y] > dep[x]) swap(x, y);
            // 以 x 为星心，x -> lca 这一段
            for (int a = x; dep[a] >= dep[cen]; a = tfa[a]) {
                if (rep_[a] == rep_[x]) { a = gf(a); continue; }
                if (isForb(id, a, x)) continue;
                ans += W;
                unite(rep_[a], rep_[x]);
            }
            // y -> lca 这一段，仍然接向星心 x
            for (int a = y; dep[a] >= dep[cen]; a = tfa[a]) {
                if (rep_[a] == rep_[x]) { a = gf(a); continue; }
                if (isForb(id, a, x)) continue;
                ans += W;
                unite(rep_[a], rep_[x]);
            }
            if (x == 0) break;
            x = tfa[x];
        }
    }

    printf("%lld\n", ans);
    return 0;
}
