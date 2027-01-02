#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
typedef long long ll;

struct Tree {
  int n;
  vector<vector<int>> adj;
  vector<int> dist;
  Tree(int n): n(n), adj(n + 1), dist(n + 1, -1) {}
  void add(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  int bfs(int s) {
    fill(dist.begin(), dist.end(), -1);
    queue<int> q;
    dist[s] = 0;
    q.push(s);
    int far = s, farD = 0;
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (int v : adj[u]) {
        if (dist[v] < 0) {
          dist[v] = dist[u] + 1;
          q.push(v);
          if (dist[v] > farD) { farD = dist[v]; far = v; }
        }
      }
    }
    return far;
  }
  ll eccSum() {
    int A = bfs(1);
    int B = bfs(A);
    vector<int> da = dist;
    bfs(B);
    ll s = 0;
    for (int u = 1; u <= n; ++u)
      s += max(da[u], dist[u]);
    return s;
  }
};

int main() {
  int T;
  scanf("%d", &T);
  for (int cas = 1; cas <= T; ++cas) {
    int n, m;
    scanf("%d %d", &n, &m);
    Tree t1(n), t2(m);
    for (int i = 0; i < n - 1; ++i) {
      int u, v;
      scanf("%d %d", &u, &v);
      t1.add(u, v);
    }
    for (int i = 0; i < m - 1; ++i) {
      int u, v;
      scanf("%d %d", &u, &v);
      t2.add(u, v);
    }
    ll S1 = t1.eccSum();
    ll S2 = t2.eccSum();
    ll ans = (ll)m * S1 + (ll)n * S2 + (ll)n * m;
    printf("Case %d: %lld\n", cas, ans);
  }
  return 0;
}
