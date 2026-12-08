// UOJ #409 【IOI2018】高速公路收费 (highway) — 函数式提交，无 main
// 模型（从题面独立重推）：
//   ask(w) = min over S-T paths of ( A*len + (B-A)*busy ) >= A*D，
//   其中 D = 无权最短路长度，等号当且仅当「存在一条 D 条边的 S-T 路且全部边 w=0」。
//   故 ask(w)==A*D 是一个精确的「是否存在 D-路完全躲开 w 中所有 1 边」的判定器。
// 做法：anchor(某条最短路上的点) -> Mx=max(d(S,a),d(T,a)) -> 两个端点按 BFS 层二分定位。
#include "highway.h"
#include <vector>
#include <deque>
#include <utility>
#include <cstdlib>

namespace {

int N, M, A, B;
std::vector<int> EU, EV;
std::vector<std::vector<std::pair<int, int> > > g;
long long D0;   // = A*D
int D;          // 无权最短路长度
int qcnt;       // 本文件发出的 ask 次数（硬闸，绝不超过 100）

// ③ 满规模/异常时不允许静默：超限直接 abort()
const int ASK_HARD_CAP = 99;

long long ASK(const std::vector<int> &w) {
  if (++qcnt > ASK_HARD_CAP) std::abort();
  return ask(w);
}

bool same_as_zero_all(long long v) { return v == D0; }

std::vector<int> bfs(int src) {
  std::vector<int> d(N, -1);
  std::deque<int> q;
  d[src] = 0;
  q.push_back(src);
  while (!q.empty()) {
    int v = q.front();
    q.pop_front();
    for (size_t k = 0; k < g[v].size(); ++k) {
      int to = g[v][k].first;
      if (d[to] < 0) { d[to] = d[v] + 1; q.push_back(to); }
    }
  }
  return d;
}

// 判定器 1：是否存在一条 D-路，其全部顶点都在 suffix(k) = {x : x >= k} 内
//   busy = 至少一个端点 < k 的边  =>  全 0 边 = 两端都 >= k
bool has_path_in_suffix(int k, std::vector<int> &w) {
  for (int i = 0; i < M; ++i) w[i] = (EU[i] < k || EV[i] < k) ? 1 : 0;
  return same_as_zero_all(ASK(w));
}

// 判定器 2：是否存在一条 D-路，其全部顶点都在 ball(r) = {x : da[x] <= r} 内
//   busy = 至少一个端点 da > r 的边
bool has_path_in_ball(const std::vector<int> &da, int r, std::vector<int> &w) {
  for (int i = 0; i < M; ++i)
    w[i] = (da[EU[i]] > r || da[EV[i]] > r) ? 1 : 0;
  return same_as_zero_all(ASK(w));
}

// 判定器 3：是否存在一条 D-路，其在层 d 上的顶点全部落在集合 Y 内
//   forbid = {x : d[x] == d && x > limit}（exceptV 可豁免一个顶点）
//   busy = 至少一个端点在 forbid 里的边
bool has_path_with_layer_subset(const std::vector<int> &dist, int d, int limit,
                                int exceptV, std::vector<int> &w) {
  for (int i = 0; i < M; ++i) {
    int x = EU[i], y = EV[i];
    bool bad = false;
    if (dist[x] == d && x > limit && x != exceptV) bad = true;
    if (dist[y] == d && y > limit && y != exceptV) bad = true;
    w[i] = bad ? 1 : 0;
  }
  return same_as_zero_all(ASK(w));
}

// 在按编号升序的层列表里二分：找最小下标 idx 使判定器为真
int bsearch_layer(const std::vector<int> &dist, std::vector<int> &layer, int d,
                  int exceptV, std::vector<int> &w) {
  int lo = 0, hi = (int)layer.size() - 1;
  while (lo < hi) {
    int mid = (lo + hi) / 2;
    if (has_path_with_layer_subset(dist, d, layer[mid], exceptV, w)) hi = mid;
    else lo = mid + 1;
  }
  return layer[lo];
}

}  // namespace

void find_pair(int n, std::vector<int> u, std::vector<int> v, int a, int b) {
  N = n; M = (int)u.size(); A = a; B = b; EU = u; EV = v;
  g.assign(N, std::vector<std::pair<int, int> >());
  for (int i = 0; i < M; ++i) {
    g[EU[i]].push_back(std::make_pair(EV[i], i));
    g[EV[i]].push_back(std::make_pair(EU[i], i));
  }
  qcnt = 0;
  std::vector<int> w(M, 0);

  // ---- 第 1 步：D ----
  D0 = ASK(w);
  D = (int)(D0 / A);

  // ---- 第 2 步：找最短路上的一个顶点 anchor ----
  // suffix(k) 内是否存在 D-路 对 k 单调不增；令 k0 = 最小使之为假的 k，
  // 则落在 suffix(k0-1) 里的那条 D-路必定用到顶点 k0-1 => anchor = k0-1。
  {
    int lo = 0, hi = N - 1;   // 对 k 二分，pred = !has_path_in_suffix(k)
    while (lo < hi) {
      int mid = (lo + hi) / 2;
      if (!has_path_in_suffix(mid + 1, w)) hi = mid;
      else lo = mid + 1;
    }
    int anchor = lo;          // = k0 - 1
    if (anchor < 0) anchor = 0;
    if (anchor > N - 1) anchor = N - 1;

    std::vector<int> da = bfs(anchor);

    // ---- 第 3 步：Mx = max(d(S,anchor), d(T,anchor)) ----
    // anchor 在某条 D-路上 => d(S,a)+d(T,a) = D，且 ball(r) 内存在 D-路 <=> Mx <= r。
    int lo2 = 0, hi2 = D;
    while (lo2 < hi2) {
      int mid = (lo2 + hi2) / 2;
      if (has_path_in_ball(da, mid, w)) hi2 = mid;
      else lo2 = mid + 1;
    }
    int Mx = lo2;             // 较大的那个距离
    int other = D - Mx;       // 较小的那个距离

    std::vector<int> layer1;
    for (int x = 0; x < N; ++x)
      if (da[x] == Mx) layer1.push_back(x);

    if (Mx == other) {
      // 两个端点都在层 Mx 上：判定器 = 「{S,T} 被 Y 包含」
      // 先求较大者 max(S,T)，再求较小者 min(S,T)
      int big = bsearch_layer(da, layer1, Mx, -1, w);
      std::vector<int> below;
      for (size_t k = 0; k < layer1.size(); ++k)
        if (layer1[k] < big) below.push_back(layer1[k]);
      if (below.empty()) std::abort();   // 不会发生：两个端点互异
      int small = bsearch_layer(da, below, Mx, big, w);
      answer(small, big);
      return;
    }

    // 非等层：层 Mx 上恰有一个端点 E1（每条 D-路在该层只有一个顶点）
    int E1 = bsearch_layer(da, layer1, Mx, -1, w);

    // ---- 第 4 步：以 E1 为根重跑 BFS，另一端点 E2 必在层 D 上，且该层只有一个顶点 ----
    std::vector<int> d1 = bfs(E1);
    std::vector<int> layerD;
    for (int x = 0; x < N; ++x)
      if (d1[x] == D && x != E1) layerD.push_back(x);
    if (layerD.empty()) std::abort();    // 不会发生：E1 是端点，dist(E1,E2)=D
    int E2 = bsearch_layer(d1, layerD, D, -1, w);
    answer(E1, E2);
  }
}
