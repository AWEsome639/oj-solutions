// UOJ #407 【IOI2018】狼人  —— 函数式（无 main）
//
// 模型：
//   人形段只能经过编号 >= L 的城市，狼形段只能经过编号 <= R 的城市，
//   变身点 v 必须同时属于「S 在 >=L 子图里的连通块」与「E 在 <=R 子图里的连通块」。
//
// 做法：
//   1) 人形态：按编号从大到小加城市，与已加入的邻居合并，用 Kruskal 重构树记录
//      每个连通块；节点值 = 该块内最小城市编号。从 S 向根爬，取最高的 val>=L 的祖先 a1，
//      a1 子树的叶子集合 = S 在「只走 >=L 城市」下的连通块。
//   2) 狼形态：按编号从小到大同样建树，节点值 = 块内最大编号；从 E 爬到最高的 val<=R 的祖先 a2。
//   3) 两棵树各自 DFS 序，把原图每个城市 v 变成点 (lo1[v], lo2[v])。
//      查询等价于：矩形 [lo1[a1],hi1[a1]] x [lo2[a2],hi2[a2]] 内是否存在点。离线按 x 扫描 + 树状数组。

#include <vector>
#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <numeric>
#include <utility>
#include "werewolf.h"

namespace {

struct DSU {
  std::vector<int> p, sz, rt;
  void init(int n) {
    p.resize(n);
    sz.assign(n, 1);
    rt.resize(n);
    for (int i = 0; i < n; ++i) { p[i] = i; rt[i] = i; }
  }
  int find(int x) {
    while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
    return x;
  }
};

struct KTree {
  int n = 0, tot = 0, LOG = 1, root = 0;
  std::vector<int> val;      // 每个重构树节点的阈值
  std::vector<int> lc, rc;   // 儿子（叶子为 -1）
  std::vector<int> par;
  std::vector<int> lo, hi;   // 子树内叶子的 DFS 序区间
  std::vector<int> up;       // 倍增表，up[k*tot + v]

};

// 邻接表（CSR），无向图
struct Adj {
  std::vector<int> start, adjv;
};

inline void csrInit(Adj& A, int n, int m, const std::vector<int>& X, const std::vector<int>& Y) {
  A.start.assign(n + 1, 0);
  for (int j = 0; j < m; ++j) { ++A.start[X[j] + 1]; ++A.start[Y[j] + 1]; }
  for (int i = 0; i < n; ++i) A.start[i + 1] += A.start[i];
  A.adjv.assign(2 * m, 0);
  std::vector<int> cur(A.start.begin(), A.start.begin() + n);
  for (int j = 0; j < m; ++j) {
    int a = X[j], b = Y[j];
    A.adjv[cur[a]++] = b;
    A.adjv[cur[b]++] = a;
  }
}

// human=true：按编号降序加，节点值=块内最小；human=false：升序加，节点值=块内最大
void buildTree(KTree& T, const Adj& A, bool human) {
  int n = T.n;
  T.up.clear();
  int cap = 2 * n - 1;
  T.val.assign(cap, 0);
  T.lc.assign(cap, -1);
  T.rc.assign(cap, -1);
  T.par.assign(cap, -1);
  for (int v = 0; v < n; ++v) T.val[v] = v;

  DSU d;
  d.init(n);
  std::vector<char> added(n, 0);
  int tot = n;
  if (human) {
    for (int i = n - 1; i >= 0; --i) {
      added[i] = 1;
      int a = d.find(i);
      for (int e = A.start[i]; e < A.start[i + 1]; ++e) {
        int j = A.adjv[e];
        if (!added[j]) continue;             // j > i 已被加入
        if (d.find(j) == a) continue;
        int b = d.find(j);
        int id = tot++;
        T.val[id] = i;                       // 新块最小编号 = i
        T.lc[id] = d.rt[a];
        T.rc[id] = d.rt[b];
        T.par[d.rt[a]] = id;
        T.par[d.rt[b]] = id;
        if (d.sz[a] < d.sz[b]) std::swap(a, b);
        d.p[b] = a;
        d.sz[a] += d.sz[b];
        d.rt[a] = id;
        a = d.find(i);
      }
    }
  } else {
    for (int i = 0; i < n; ++i) {
      added[i] = 1;
      int a = d.find(i);
      for (int e = A.start[i]; e < A.start[i + 1]; ++e) {
        int j = A.adjv[e];
        if (!added[j]) continue;             // j < i 已加入
        if (d.find(j) == a) continue;
        int b = d.find(j);
        int id = tot++;
        T.val[id] = i;                       // 新块最大编号 = i
        T.lc[id] = d.rt[a];
        T.rc[id] = d.rt[b];
        T.par[d.rt[a]] = id;
        T.par[d.rt[b]] = id;
        if (d.sz[a] < d.sz[b]) std::swap(a, b);
        d.p[b] = a;
        d.sz[a] += d.sz[b];
        d.rt[a] = id;
        a = d.find(i);
      }
    }
  }
  T.tot = tot;
  T.root = d.rt[d.find(0)];

  // 迭代 DFS 求叶子顺序（防 N=2e5 链退化成 4e5 深递归）
  T.lo.assign(cap, 0);
  T.hi.assign(cap, 0);
  std::vector<int> stk;
  stk.reserve(cap);
  stk.push_back(T.root);
  int cnt = 0;
  while (!stk.empty()) {
    int v = stk.back();
    stk.pop_back();
    if (v < n) {
      T.lo[v] = T.hi[v] = cnt++;
    } else {
      stk.push_back(T.rc[v]);
      stk.push_back(T.lc[v]);
    }
  }
  // 儿子编号一定小于父亲 ⇒ 升序即自底向上
  for (int v = n; v < T.tot; ++v) {
    int a = T.lc[v], b = T.rc[v];
    T.lo[v] = std::min(T.lo[a], T.lo[b]);
    T.hi[v] = std::max(T.hi[a], T.hi[b]);
  }

  // 倍增
  int LOG = 1;
  while ((1 << LOG) < T.tot) ++LOG;
  LOG += 1;
  T.up.assign((std::size_t)LOG * T.tot, 0);
  T.LOG = LOG;
  T.par[T.root] = T.root;
  for (int v = 0; v < T.tot; ++v) T.up[v] = T.par[v];
  for (int k = 1; k < LOG; ++k) {
    const int* prev = &T.up[(std::size_t)(k - 1) * T.tot];
    int* cur = &T.up[(std::size_t)k * T.tot];
    for (int v = 0; v < T.tot; ++v) cur[v] = prev[prev[v]];
  }
}

struct Event {
  int x, y, q, sgn;
  bool operator<(const Event& o) const { return x < o.x; }
};

}  // namespace

std::vector<int> check_validity(int N, std::vector<int> X, std::vector<int> Y,
                                std::vector<int> S, std::vector<int> E,
                                std::vector<int> L, std::vector<int> R) {
  int M = (int)X.size();
  int Q = (int)S.size();
  std::vector<int> A(Q, 0);
  if (Q == 0) return A;

  Adj A1;
  csrInit(A1, N, M, X, Y);

  KTree TH, TW;
  TH.n = N; TW.n = N;
  buildTree(TH, A1, true);
  buildTree(TW, A1, false);

  // 每个查询爬到 a1 / a2
  std::vector<int> a1(Q), a2(Q);
  for (int i = 0; i < Q; ++i) {
    int cur = S[i];
    for (int k = TH.LOG - 1; k >= 0; --k) {
      int nx = TH.up[(std::size_t)k * TH.tot + cur];
      if (TH.val[nx] >= L[i]) cur = nx;
    }
    a1[i] = cur;
    cur = E[i];
    for (int k = TW.LOG - 1; k >= 0; --k) {
      int nx = TW.up[(std::size_t)k * TW.tot + cur];
      if (TW.val[nx] <= R[i]) cur = nx;
    }
    a2[i] = cur;
  }

  // 点：(TH.lo[v], TW.lo[v])
  std::vector<int> pts(N);
  for (int v = 0; v < N; ++v) pts[v] = v;
  std::sort(pts.begin(), pts.end(), [&](int p, int q) {
    return TH.lo[p] < TH.lo[q];
  });

  std::vector<Event> ev;
  ev.reserve((std::size_t)4 * Q);
  for (int i = 0; i < Q; ++i) {
    int x1 = TH.lo[a1[i]], x2 = TH.hi[a1[i]];
    int y1 = TW.lo[a2[i]], y2 = TW.hi[a2[i]];
    // P(x2,y2) - P(x1-1,y2) - P(x2,y1-1) + P(x1-1,y1-1)
    ev.push_back({x2, y2, i, +1});
    ev.push_back({x1 - 1, y2, i, -1});
    ev.push_back({x2, y1 - 1, i, -1});
    ev.push_back({x1 - 1, y1 - 1, i, +1});
  }
  std::sort(ev.begin(), ev.end());

  std::vector<int> bit(N + 1, 0);
  auto bitAdd = [&](int y) {
    for (int i = y + 1; i <= N; i += i & (-i)) ++bit[i];
  };
  auto bitSum = [&](int y) {   // [0..y]
    if (y < 0) return 0;
    int s = 0;
    for (int i = y + 1; i > 0; i -= i & (-i)) s += bit[i];
    return s;
  };

  std::vector<int> cnt(Q, 0);
  int p = 0;
  for (size_t t = 0; t < ev.size(); ++t) {
    while (p < N && TH.lo[pts[p]] <= ev[t].x) {
      bitAdd(TW.lo[pts[p]]);
      ++p;
    }
    cnt[ev[t].q] += ev[t].sgn * bitSum(ev[t].y);
  }
  for (int i = 0; i < Q; ++i) A[i] = cnt[i] > 0 ? 1 : 0;
  return A;
}
