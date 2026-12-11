// UOJ #754  game (交互/函数式：implement init + add_teleporter)
//
// 判据推导（自己推的，不抄题解）：
//   游客能拿无穷多邮票 <=> 存在特殊点 s 与一条闭合游走 s -> ... -> s（长度 >= 1）。
//   记 f[v] = v 能到的最小特殊点编号（无则 K），g[v] = 能到 v 的最大特殊点编号（无则 -1）。
//   因为 0->1->...->k-1 的初始链存在，"能到 v 的特殊点集合" = {0..g[v]} 是下闭集，
//   "v 能到的特殊点集合" = {f[v]..k-1} 是上闭集。
//
//   **必须用边形而不是点形**：若 v 是特殊点且无环，则恒有 f[v]=g[v]=v，
//   点形判据 g[v]>=f[v] 会立刻误报 1。正确判据是
//       存在边 (u,v) 使 g[u] >= f[v]
//   必要性：闭合游走 s=w0..wt=s 的最后一条边 (w_{t-1}, s)：g[w_{t-1}] >= s >= f[s]。
//   充分性：取 s ∈ [f[v], g[u]]，则 s ->* u ->v ->* s 即所求闭合游走（含这条边，长度>=1）。
//
//   实现：f 只减、g 只增，故任一时刻仅"标签刚变"的点可能新出现违规。
//   g 的更新沿出边前推，f 的更新沿入边后推；两个传播过程各自扫边时顺手判违规。
#include "game.h"
#include <vector>

namespace {

int N_, K_;
std::vector<int> f, g;                 // f: min special reachable, g: max special reaching
std::vector<int> head, rhead;          // out / in adjacency
std::vector<int> to, nxt, rto, rnxt;   // link lists
std::vector<char> ing, inf_;           // in-stack flags
std::vector<int> sg, sf;               // label stacks

inline void add_edge(int u, int v) {
  int e = (int)to.size();
  to.push_back(v);      nxt.push_back(head[u]);   head[u]  = e;
  rto.push_back(u);     rnxt.push_back(rhead[v]); rhead[v] = e;
}

// label of a vertex changed: scan its edges, report violation, propagate.
// returns 1 if a violation (cycle through a special) was found.
int push_g(int src) {
  sg.clear();
  sg.push_back(src);
  ing[src] = 1;
  while (!sg.empty()) {
    int x = sg.back();
    sg.pop_back();
    ing[x] = 0;
    int gx = g[x];
    for (int e = head[x]; e != -1; e = nxt[e]) {
      int y = to[e];
      if (gx >= 0 && f[y] < K_ && gx >= f[y]) return 1;
      if (g[y] < gx) {
        g[y] = gx;
        if (!ing[y]) { ing[y] = 1; sg.push_back(y); }
      }
    }
  }
  return 0;
}

int push_f(int src) {
  sf.clear();
  sf.push_back(src);
  inf_[src] = 1;
  while (!sf.empty()) {
    int y = sf.back();
    sf.pop_back();
    inf_[y] = 0;
    int fy = f[y];
    if (fy == K_) continue;
    for (int e = rhead[y]; e != -1; e = rnxt[e]) {
      int x = rto[e];
      if (g[x] >= 0 && g[x] >= fy) return 1;
      if (f[x] > fy) {
        f[x] = fy;
        if (!inf_[x]) { inf_[x] = 1; sf.push_back(x); }
      }
    }
  }
  return 0;
}

}  // namespace

void init(int n, int k) {
  N_ = n; K_ = k;
  f.assign(n, k);                          // k == "no special reachable"
  g.assign(n, -1);
  head.assign(n, -1);
  rhead.assign(n, -1);
  to.reserve(1 << 20); nxt.reserve(1 << 20);
  rto.reserve(1 << 20); rnxt.reserve(1 << 20);
  ing.assign(n, 0); inf_.assign(n, 0);
  for (int i = 0; i < k; ++i) { f[i] = i; g[i] = i; }
  for (int i = 0; i + 1 < k; ++i) add_edge(i, i + 1);   // 初始传送器
}

int add_teleporter(int u, int v) {
  add_edge(u, v);
  if (g[u] >= 0 && f[v] < K_ && g[u] >= f[v]) return 1;
  if (g[u] > g[v]) {
    g[v] = g[u];
    if (push_g(v)) return 1;
  }
  if (f[v] < f[u]) {
    f[u] = f[v];
    if (push_f(u)) return 1;
  }
  return 0;
}
