// LOJ #10099 「一本通 3.6 例 2」矿场搭建 (HNOI 2012)
// 点双连通分量 + 块割树计数：O(V+E) 每组
// 结论：有割点的连通分量 -> 答案 = 叶块数，方案 = ∏(|B|-1)
//       无割点的分量(>=2 点) -> 答案 2，方案 C(n,2)
//       孤立点 -> 答案 1，方案 1
#include <bits/stdc++.h>
using namespace std;

static int V;
static vector<vector<pair<int, int>>> adj;  // (to, edgeId)
static vector<int> eu, ev;                  // 去重后的边
static vector<int> dfn, low, isCut;
static vector<int> estk;                    // 边栈
static vector<vector<int>> blocks;
static int timer_;

static void dfs(int u, int p) {
  dfn[u] = low[u] = ++timer_;
  int child = 0;
  for (size_t k = 0; k < adj[u].size(); ++k) {
    int v = adj[u][k].first, id = adj[u][k].second;
    if (v == p) continue;  // 边已去重，故不会误杀重边
    if (!dfn[v]) {
      estk.push_back(id);
      ++child;
      dfs(v, u);
      low[u] = min(low[u], low[v]);
      if (low[v] >= dfn[u]) {
        if (p != -1 || child > 1) isCut[u] = 1;
        vector<int> b;
        while (true) {
          int e = estk.back();
          estk.pop_back();
          b.push_back(eu[e]);
          b.push_back(ev[e]);
          if (e == id) break;
        }
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        blocks.push_back(b);
      }
    } else if (dfn[v] < dfn[u]) {  // 回边指向祖先
      estk.push_back(id);
      low[u] = min(low[u], dfn[v]);
    }
  }
}

int main() {
  int N, cas = 0;
  while (scanf("%d", &N) == 1 && N != 0) {
    vector<int> A(N), B(N), lab;
    lab.reserve(2 * N);
    for (int i = 0; i < N; ++i) {
      scanf("%d %d", &A[i], &B[i]);
      lab.push_back(A[i]);
      lab.push_back(B[i]);
    }
    sort(lab.begin(), lab.end());
    lab.erase(unique(lab.begin(), lab.end()), lab.end());
    V = (int)lab.size();

    // 去重 + 忽略自环（自环不改变可达性）
    vector<pair<int, int>> pairs;
    pairs.reserve(N);
    for (int i = 0; i < N; ++i) {
      int a = (int)(lower_bound(lab.begin(), lab.end(), A[i]) - lab.begin());
      int b = (int)(lower_bound(lab.begin(), lab.end(), B[i]) - lab.begin());
      if (a == b) continue;
      if (a > b) swap(a, b);
      pairs.push_back(make_pair(a, b));
    }
    sort(pairs.begin(), pairs.end());
    pairs.erase(unique(pairs.begin(), pairs.end()), pairs.end());

    adj.assign(V, vector<pair<int, int>>());
    eu.assign(pairs.size(), 0);
    ev.assign(pairs.size(), 0);
    for (size_t i = 0; i < pairs.size(); ++i) {
      eu[i] = pairs[i].first;
      ev[i] = pairs[i].second;
      adj[eu[i]].push_back(make_pair(ev[i], (int)i));
      adj[ev[i]].push_back(make_pair(eu[i], (int)i));
    }

    dfn.assign(V, 0);
    low.assign(V, 0);
    isCut.assign(V, 0);
    estk.clear();
    blocks.clear();
    timer_ = 0;

    for (int v = 0; v < V; ++v)
      if (!dfn[v] && !adj[v].empty()) dfs(v, -1);  // 孤立点不跑 Tarjan

    long long ans1 = 0;
    unsigned long long ways = 1;
    for (size_t bi = 0; bi < blocks.size(); ++bi) {
      const vector<int>& b = blocks[bi];
      int cnt = 0;
      for (size_t j = 0; j < b.size(); ++j)
        if (isCut[b[j]]) ++cnt;
      if (cnt == 0) {  // 整个连通分量就是一个无割点的块，|b| >= 2
        ans1 += 2;
        ways *= (unsigned long long)b.size() * (b.size() - 1) / 2;
      } else if (cnt == 1) {  // 叶块：出口必须落在 B\{c} 内，|b|-1 种选法
        ans1 += 1;
        ways *= (unsigned long long)(b.size() - 1);
      }
      // cnt >= 2：内部块，不需要出口（见题解推导）
    }
    for (int v = 0; v < V; ++v)
      if (adj[v].empty()) {  // 孤立点（只可能来自自环；题面数据不会出现）
        ans1 += 1;         // 约定：输出要求正整数，孤点记 1 个出口、1 种方案
      }

    printf("Case %d: %lld %llu\n", ++cas, ans1, ways);
  }
  return 0;
}
