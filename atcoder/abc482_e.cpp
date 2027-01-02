#include <bits/stdc++.h>
using namespace std;
int N;
vector<vector<int>> adj;
vector<int> C;
void bfs(int s, vector<int>& dist, vector<int>& par) {
  dist.assign(N + 1, -1);
  par.assign(N + 1, 0);
  queue<int> q;
  q.push(s);
  dist[s] = 0;
  while (!q.empty()) {
    int x = q.front();
    q.pop();
    for (int y : adj[x]) {
      if (dist[y] < 0) {
        dist[y] = dist[x] + 1;
        par[y] = x;
        q.push(y);
      }
    }
  }
}
int main() {
  scanf("%d", &N);
  adj.assign(N + 1, {});
  for (int i = 0; i < N - 1; i++) {
    int u, v;
    scanf("%d %d", &u, &v);
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  C.assign(N + 1, 0);
  for (int i = 1; i <= N; i++) scanf("%d", &C[i]);
  vector<int> d, p, dA, parA;
  bfs(1, d, p);
  int A = 1;
  for (int i = 1; i <= N; i++)
    if (d[i] > d[A]) A = i;
  bfs(A, dA, parA);
  int B = A;
  for (int i = 1; i <= N; i++)
    if (dA[i] > dA[B]) B = i;
  int D = dA[B];
  vector<int> path;
  int cur = B;
  while (true) {
    path.push_back(cur);
    if (cur == A) break;
    cur = parA[cur];
  }
  reverse(path.begin(), path.end());
  long long ans = 0;
  if (D % 2 == 0) {
    int c = path[D / 2];
    int h = D / 2;
    vector<int> dist(N + 1, -1), br(N + 1, -1);
    queue<int> q;
    q.push(c);
    dist[c] = 0;
    while (!q.empty()) {
      int x = q.front();
      q.pop();
      for (int y : adj[x]) {
        if (dist[y] < 0) {
          dist[y] = dist[x] + 1;
          br[y] = (x == c ? y : br[x]);
          q.push(y);
        }
      }
    }
    map<int, long long> tc;
    map<pair<int, int>, long long> bc;
    for (int v = 1; v <= N; v++)
      if (dist[v] == h) {
        tc[C[v]]++;
        bc[make_pair(br[v], C[v])]++;
      }
    for (auto& kv : tc) ans += kv.second * (kv.second - 1) / 2;
    for (auto& kv : bc) ans -= kv.second * (kv.second - 1) / 2;
  } else {
    int c1 = path[(D - 1) / 2], c2 = path[(D + 1) / 2];
    int h = (D - 1) / 2;
    auto collect = [&](int s, int banned) {
      map<int, long long> cnt;
      vector<int> dist(N + 1, -1);
      queue<int> q;
      q.push(s);
      dist[s] = 0;
      while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int y : adj[x]) {
          if (y == banned) continue;
          if (dist[y] < 0) {
            dist[y] = dist[x] + 1;
            q.push(y);
          }
        }
      }
      for (int v = 1; v <= N; v++)
        if (dist[v] == h) cnt[C[v]]++;
      return cnt;
    };
    map<int, long long> L = collect(c1, c2), R = collect(c2, c1);
    for (auto& kv : L) {
      auto it = R.find(kv.first);
      if (it != R.end()) ans += kv.second * it->second;
    }
  }
  printf("%lld\n", ans);
  return 0;
}
