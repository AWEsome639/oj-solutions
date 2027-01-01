#include <bits/stdc++.h>
using namespace std;

// 2-SAT. Each supply type is a boolean variable:
//   node 2i   = variable i assigned to South (S)
//   node 2i+1 = variable i assigned to North (N)
// For a demand (v, gate) the literal "this demand is consistent" is:
//   gate S -> 2v (x_v = S),  gate N -> 2v+1 (x_v = N).
// A squad may have at most one "opposite" soldier, i.e. at most one demand
// inconsistent. Equivalent: for every pair of demands i, j, not both are
// inconsistent, so clause (consistent_i OR consistent_j) for all pairs.

struct TwoSAT {
  int n;
  vector<vector<int>> g, rg;
  vector<int> order, comp;
  vector<char> vis;
  TwoSAT(int n): n(n), g(2*n), rg(2*n), comp(2*n, -1), vis(2*n, 0) {}
  void addEdge(int a, int b) { g[a].push_back(b); rg[b].push_back(a); }
  void addClause(int a, int b) { addEdge(a^1, b); addEdge(b^1, a); }
  void dfs1(int u) {
    vis[u] = 1;
    for (int v : g[u]) if (!vis[v]) dfs1(v);
    order.push_back(u);
  }
  void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : rg[u]) if (comp[v] == -1) dfs2(v, c);
  }
  bool feasible() {
    for (int i = 0; i < 2*n; i++) if (!vis[i]) dfs1(i);
    reverse(order.begin(), order.end());
    int c = 0;
    for (int u : order) if (comp[u] == -1) dfs2(u, c++);
    for (int i = 0; i < n; i++) if (comp[2*i] == comp[2*i+1]) return false;
    return true;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int N;
  while (cin >> N && N) {
    map<long long, int> id;
    vector<vector<int>> squadLit(N);
    for (int s = 0; s < N; s++) {
      int t;
      cin >> t;
      for (int k = 0; k < t; k++) {
        string tok;
        cin >> tok;
        char gate = tok.back();
        long long v = stoll(tok.substr(0, tok.size() - 1));
        if (!id.count(v)) id[v] = (int)id.size();
        int var = id[v];
        int lit = (gate == 'S') ? 2*var : 2*var+1;
        squadLit[s].push_back(lit);
      }
    }
    TwoSAT ts((int)id.size());
    for (const auto& lits : squadLit) {
      for (int i = 0; i < (int)lits.size(); i++)
        for (int j = i+1; j < (int)lits.size(); j++)
          ts.addClause(lits[i], lits[j]);
    }
    cout << (ts.feasible() ? "March onward" : "Coordination issue") << '\n';
  }
  return 0;
}
