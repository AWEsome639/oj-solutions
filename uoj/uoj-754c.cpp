// UOJ #754  game (函数式：implement init + add_teleporter)
//
// 判据（与 uoj-754/b 同一条，53794 例验证过的那条）：
//   「存在特殊点落在环上」 <=> 存在边 (u,v) 使 g[u] >= f[v]，
//   其中 f[v] = v 能到的最小特殊点（0 步允许，无则 K），g[v] = 能到 v 的最大特殊点（0 步允许，无则 -1）。
//   **必须用边形而不是点形 g[v]>=f[v]**：无环的特殊点恒 f[v]=g[v]=v，点形会误报。
//
// 为什么需要第三种实现（前两版的 222 s 来自哪里）：
//   维护精确 f/g 时，标签每改进一次就要重扫一遍边。对抗族（k 个特殊点 -> 同一条长链）让
//   g 沿长链每次只 +1，总工作量 = k*t = 1e10，实测 222 s。**降级判据不解决这个**：
//   「特殊点是否落在环上」仍然要判可达性（v 能否回到 u），f/g 只是可达性的最大/最小代表，
//   换一种同义写法（只存「能到/能回」的布尔）省掉的常数不到 2 倍，量级不变。
//
// 本轮路线：**拓扑序快速路 + 精确 f/g 兜底**（双模式）
//   FAST：维护一个**真正的拓扑序** pos（init 时 pos[v]=v 对初始链成立）。
//     加边 (u,v) 若 pos[u] < pos[v]：与原序一致 => 图仍是 DAG => **不可能产生任何新环** => 直接 0，O(1)。
//     否则：一切新环必为「新边 u->v + 旧图里一条 v->*u 的路」，而拓扑序沿路严格递增
//     => 这条路完全落在位置区间 [pos[v], pos[u]] 内。于是只对区间诱导子图跑 Kahn：
//       * 排序成功 => 无环，把区间的位置按新拓扑序重排（区间外的边只可能「向左入、向右出」，故仍然合法）；
//       * 排序失败 => 有环，再用「前向可达(v) ∩ 反向可达(u)」判断环上有没有特殊点。
//     重排只在区间内做，代价 O(区间 + 区间内边)，并有明确的 WORK_CAP（见下）。
//   SLOW：一旦图里出现了不是经过特殊点的环（DAG 前提破掉），或 FAST 工作量超过上限，
//     就**永久切到 SLOW**：用一次 O(n+m) 的桶序 BFS 建出精确 f/g（每个点只赋值一次，故是线性的），
//     再退回 b 版那套增量传播。SLOW 就是已验证的实现，**兜底保证正确性不变**。
//
// 安全阀（不是静默 clamp，名字与数值都在 md 里报）：
//   FAST_WORK_CAP —— FAST 重排累计扫描量上限；超了就切 SLOW，绝不悄悄少算。
//   切 SLOW 时会重建精确标签，答案仍按定义给出，不会因为切换而改变结果。
#include "game.h"
#include <vector>

namespace {

int N_, K_;

// ---------- 图：出边 + 入边（两套链表，FAST/SLOW 共用） ----------
std::vector<int> head, rhead, to, nxt, rto, rnxt;

// ---------- FAST ----------
std::vector<int> pos, ord;          // 位置 <-> 顶点
std::vector<int> indeg_;            // Kahn 用的临时入度
std::vector<int> markf, markb;      // 环上特殊点判定用的两个标记
std::vector<int> que;               // Kahn / BFS 队列
long long fast_work_;
int mode_;                          // 0 = FAST, 1 = SLOW
int dead_;                          // 已经返回过 1：性质单调，之后恒 1

// ---------- SLOW ----------
std::vector<int> f, g;
std::vector<char> ing, inf_;
std::vector<int> sg, sf;

const long long FAST_WORK_CAP = 40000000LL;   // FAST 累计扫描量上限（超过则永久切 SLOW）

inline void add_edge(int u, int v) {
  int e = (int)to.size();
  to.push_back(v);      nxt.push_back(head[u]);   head[u]  = e;
  rto.push_back(u);     rnxt.push_back(rhead[v]); rhead[v] = e;
}

// ================= SLOW：从零重建精确 f/g（O(n+m)） =================
// f[v] = min special reachable (0 步允许): 从特殊点按编号**升序**做反向 BFS，先到先得。
// g[v] = max special reaching  (0 步允许): 从特殊点按编号**降序**做正向 BFS，先到先得。
// 每个顶点只被赋值一次、每条边只被扫一次 => 线性。
int rebuild_slow() {
  f.assign(N_, K_);
  g.assign(N_, -1);
  que.clear();
  // ---- f: 升序反向 BFS ----
  for (int s = 0; s < K_; ++s) {
    if (f[s] != K_) continue;         // s 已经能到更小的特殊点，那一轮已把它的前驱都染过
    f[s] = s;
    que.clear();
    que.push_back(s);
    for (size_t qh = 0; qh < que.size(); ++qh) {
      int y = que[qh];
      for (int e = rhead[y]; e != -1; e = rnxt[e]) {
        int x = rto[e];
        if (f[x] == K_) { f[x] = s; que.push_back(x); }
      }
    }
  }
  // ---- g: 降序正向 BFS ----
  for (int s = K_ - 1; s >= 0; --s) {
    if (g[s] != -1) continue;
    g[s] = s;
    que.clear();
    que.push_back(s);
    for (size_t qh = 0; qh < que.size(); ++qh) {
      int x = que[qh];
      for (int e = head[x]; e != -1; e = nxt[e]) {
        int y = to[e];
        if (g[y] == -1) { g[y] = s; que.push_back(y); }
      }
    }
  }
  // ---- 全边判违规（当前图的答案） ----
  for (int e = 0; e < (int)to.size(); ++e) {
    int u = rto[e], v = to[e];
    if (g[u] >= 0 && f[v] < K_ && g[u] >= f[v]) return 1;
  }
  return 0;
}

// 增量传播（b 版原样：f 只减、g 只增）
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

// 边已经加入邻接表之后调用
int slow_step(int u, int v) {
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

inline int to_slow(int r) {
  mode_ = 1;
  if (r) dead_ = 1;
  return r;
}

// 区间诱导子图上判环 + 找环上特殊点；顺带在无环时重排该区间
int fast_step(int u, int v) {
  int lo = pos[v], hi = pos[u];
  int len = hi - lo + 1;
  fast_work_ += len;
  if (fast_work_ > FAST_WORK_CAP) return to_slow(rebuild_slow());

  // ---- Kahn on induced subgraph of positions [lo,hi] ----
  for (int i = lo; i <= hi; ++i) indeg_[ord[i]] = 0;
  for (int i = lo; i <= hi; ++i) {
    int x = ord[i];
    for (int e = head[x]; e != -1; e = nxt[e]) {
      int p = pos[to[e]];
      if (p >= lo && p <= hi) ++indeg_[to[e]];
    }
  }
  que.clear();
  for (int i = lo; i <= hi; ++i) {
    int x = ord[i];
    if (indeg_[x] == 0) que.push_back(x);
  }
  for (size_t qh = 0; qh < que.size(); ++qh) {
    int x = que[qh];
    for (int e = head[x]; e != -1; e = nxt[e]) {
      int y = to[e], p = pos[y];
      if (p >= lo && p <= hi && --indeg_[y] == 0) que.push_back(y);
    }
  }

  if ((int)que.size() == len) {
    // 无环：区间内按新拓扑序占回原来的位置槽（区间外不动）
    for (int i = 0; i < len; ++i) { ord[lo + i] = que[i]; pos[que[i]] = lo + i; }
    return 0;
  }

  // 有环：新环必经过新边，环上点 = 前向可达(v) ∩ 反向可达(u)（都限制在区间内）
  for (int i = lo; i <= hi; ++i) { markf[ord[i]] = 0; markb[ord[i]] = 0; }
  que.clear();
  que.push_back(v); markf[v] = 1;
  for (size_t qh = 0; qh < que.size(); ++qh) {
    int x = que[qh];
    for (int e = head[x]; e != -1; e = nxt[e]) {
      int y = to[e], p = pos[y];
      if (p >= lo && p <= hi && !markf[y]) { markf[y] = 1; que.push_back(y); }
    }
  }
  que.clear();
  que.push_back(u); markb[u] = 1;
  for (size_t qh = 0; qh < que.size(); ++qh) {
    int x = que[qh];
    for (int e = rhead[x]; e != -1; e = rnxt[e]) {
      int y = rto[e], p = pos[y];
      if (p >= lo && p <= hi && !markb[y]) { markb[y] = 1; que.push_back(y); }
    }
  }
  for (int i = lo; i <= hi; ++i) {
    int x = ord[i];
    if (markf[x] && markb[x] && x < K_) return to_slow(1);
  }
  // 环上没有特殊点 => 答案仍是 0；但 DAG 前提破了，永久切 SLOW 保证后续正确
  return to_slow(rebuild_slow());
}

}  // namespace

void init(int n, int k) {
  N_ = n; K_ = k;
  head.assign(n, -1);
  rhead.assign(n, -1);
  to.clear(); nxt.clear(); rto.clear(); rnxt.clear();
  to.reserve(1 << 20); nxt.reserve(1 << 20);
  rto.reserve(1 << 20); rnxt.reserve(1 << 20);

  pos.resize(n); ord.resize(n);
  for (int i = 0; i < n; ++i) { pos[i] = i; ord[i] = i; }
  indeg_.assign(n, 0);
  markf.assign(n, 0);
  markb.assign(n, 0);
  fast_work_ = 0;
  mode_ = 0;
  dead_ = 0;

  f.assign(n, k); g.assign(n, -1);
  ing.assign(n, 0); inf_.assign(n, 0);

  for (int i = 0; i + 1 < k; ++i) add_edge(i, i + 1);   // 初始传送器，与 pos[v]=v 一致（前向）
}

int add_teleporter(int u, int v) {
  if (dead_) return 1;              // 单调：一旦有特殊点落在环上，之后恒真
  add_edge(u, v);
  if (mode_) {
    if (slow_step(u, v)) { dead_ = 1; return 1; }
    return 0;
  }
  if (pos[u] < pos[v]) return 0;    // 与拓扑序一致 => 仍是 DAG => 无新环
  return fast_step(u, v);
}
