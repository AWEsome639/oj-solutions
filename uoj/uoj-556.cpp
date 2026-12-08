// UOJ #556 【APIO2020】交换城市 (Swapping Cities)
// 函数式题：本文件只实现 swap.h 声明的 init / getMinimumFuelCapacity，不含 main。
//
// 结论（多篇题解一致，本地已用配置空间 BFS 穷举验证）：
//   X,Y 可互换 ⟺ X,Y 连通，且它们所在连通块"不是一条链"。
//   连通块是链 ⟺ 无环 且 最大度 ≤ 2。
//   有环 ⇒ 沿环走一圈即可交换；有 ≥3 度的点 ⇒ 借第三分支避让后交换；
//   链上两个 token 的顺序不可逆，必然 -1。
// 判定单调，故答案 = max(a,b)：
//   a = X,Y 的最小瓶颈路（只保留 w ≤ C 的边时能连通的最小 C）
//   b = X 所在连通块第一次"不是链"的 C
// 做法：Kruskal 重构树上二分（倍增 LCA）。
//   - 合并两连通块：新建节点，点权 = w，两个儿子 = 两块当前的重构树顶；
//     非链标记 = 两侧非链 or 合并后出现度 ≥ 3 的点。
//   - 两端已连通（成环）：若该块当前仍是链，则在块顶之上插入一个点（权 w，标记非链）；
//     否则忽略（已经非链，答案更小）。
//   - 单个原图顶点视为链。
// 查询：L = LCA_krt(X,Y)，答案为 L 向上最近的"非链"节点的点权（含自身），没有则 -1。
//   LCA 的点权就是 a；最近非链祖先的权 ≥ a，所以取它正好是 max(a,b)。
// 复杂度 O(M log M + (N+M) + (N+Q) log(N+M))，单线程、无 pthread。

#include "swap.h"

#include <algorithm>
#include <vector>

namespace {

const int MAXV = 300005;  // 节点数 ≤ N + M ≤ 3e5
const int LOG = 20;       // 2^19 = 524288 > 3e5

int cnt;             // 当前重构树节点数；1..N 为原图顶点
int wt[MAXV];        // 重构树点权
int par_[MAXV];      // 重构树父亲，0 = 无父亲
bool notlink[MAXV];  // 该节点所代表连通块"不是链"
int up_[LOG][MAXV];  // 倍增表
int dep_[MAXV];      // 重构树深度
int ans_[MAXV];      // 向上最近的"非链"祖先（含自己）的点权，无则 -1

int dsu[MAXV], dsz[MAXV];  // 并查集（挂在连通块根上）
int top_[MAXV];            // 连通块对应的重构树顶节点
int deg_[MAXV];            // 原图顶点在 G_C 中的度数
int bad3[MAXV];            // 连通块内度数 ≥ 3 的原图顶点个数

struct Edge {
  int u, v, w;
  bool operator<(const Edge& o) const { return w < o.w; }
};
std::vector<Edge> edges;

int find_(int x) {
  while (dsu[x] != x) {
    dsu[x] = dsu[dsu[x]];
    x = dsu[x];
  }
  return x;
}

int newNode(int w) {
  ++cnt;
  wt[cnt] = w;
  par_[cnt] = 0;
  notlink[cnt] = false;
  dsu[cnt] = cnt;
  dsz[cnt] = 0;
  top_[cnt] = cnt;
  bad3[cnt] = 0;
  return cnt;
}

}  // namespace

void init(int N, int M, std::vector<int> U, std::vector<int> V,
          std::vector<int> W) {
  cnt = N;
  for (int i = 0; i <= N; ++i) {
    dsu[i] = i;
    dsz[i] = 1;
    top_[i] = i;
    deg_[i] = 0;
    bad3[i] = 0;
    wt[i] = 0;
    par_[i] = 0;
    notlink[i] = false;
  }

  edges.resize(M);
  for (int i = 0; i < M; ++i) {
    edges[i].u = U[i];
    edges[i].v = V[i];
    edges[i].w = W[i];
  }
  std::sort(edges.begin(), edges.end());

  for (int i = 0; i < M; ++i) {
    int u = edges[i].u + 1, v = edges[i].v + 1, w = edges[i].w;  // 转 1-based
    int ru = find_(u), rv = find_(v);
    ++deg_[u];
    ++deg_[v];
    if (ru != rv) {
      int nd = newNode(w);
      par_[top_[ru]] = nd;
      par_[top_[rv]] = nd;
      int b3 = bad3[ru] + bad3[rv] + (deg_[u] == 3 ? 1 : 0) +
               (deg_[v] == 3 ? 1 : 0);
      notlink[nd] = notlink[top_[ru]] || notlink[top_[rv]] || (b3 > 0);
      int root = (dsz[ru] >= dsz[rv]) ? ru : rv;
      int oth = (root == ru) ? rv : ru;
      dsu[oth] = root;
      dsz[root] += dsz[oth];
      top_[root] = nd;
      bad3[root] = b3;
    } else {
      // 两端已连通 ⇒ 成环；只有原本是链时才需要在块顶插点
      if (!notlink[top_[ru]]) {
        int nd = newNode(w);
        par_[top_[ru]] = nd;
        notlink[nd] = true;
        top_[ru] = nd;
      }
    }
  }

  // par_[v] > v 恒成立（父亲总是后建），故按序号从大到小一遍即可自顶向下
  for (int v = cnt; v >= 1; --v) {
    up_[0][v] = par_[v];
    if (par_[v] == 0) {
      dep_[v] = 0;
      ans_[v] = notlink[v] ? wt[v] : -1;
    } else {
      dep_[v] = dep_[par_[v]] + 1;
      ans_[v] = notlink[v] ? wt[v] : ans_[par_[v]];
    }
    for (int k = 1; k < LOG; ++k) {
      up_[k][v] = up_[k - 1][up_[k - 1][v]];
    }
  }
  up_[0][0] = 0;
  for (int k = 0; k < LOG; ++k) up_[k][0] = 0;
}

int getMinimumFuelCapacity(int X, int Y) {
  int a = X + 1, b = Y + 1;  // 输入 0-based，内部 1-based
  if (dep_[a] < dep_[b]) {
    int t = a;
    a = b;
    b = t;
  }
  int diff = dep_[a] - dep_[b];
  for (int k = 0; k < LOG; ++k) {
    if ((diff >> k) & 1) a = up_[k][a];
  }
  if (a != b) {
    for (int k = LOG - 1; k >= 0; --k) {
      if (up_[k][a] != up_[k][b]) {
        a = up_[k][a];
        b = up_[k][b];
      }
    }
    a = up_[0][a];
  }
  return ans_[a];
}
