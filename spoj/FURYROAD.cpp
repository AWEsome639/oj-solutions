#include <bits/stdc++.h>
using namespace std;

struct DSU {
  vector<int> p, r;
  DSU(int n): p(n), r(n, 0) { iota(p.begin(), p.end(), 0); }
  int find(int x) {
    while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
    return x;
  }
  void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (r[a] < r[b]) swap(a, b);
    p[b] = a;
    if (r[a] == r[b]) r[a]++;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  const int B = 1001;
  const int dirs[8][2] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1},           {0, 1},
    {1, -1},  {1, 0},  {1, 1}
  };
  for (int tc = 1; tc <= T; tc++) {
    int N;
    cin >> N;
    vector<int> x(N), y(N);
    unordered_map<long long, int> pos;
    pos.reserve(N * 2);
    DSU dsu(N);
    for (int i = 0; i < N; i++) {
      cin >> x[i] >> y[i];
      long long key = (long long)x[i] * B + y[i];
      auto it = pos.find(key);
      if (it != pos.end()) dsu.unite(i, it->second);
      else pos[key] = i;
    }
    for (int i = 0; i < N; i++) {
      for (const auto& d : dirs) {
        int nx = x[i] + d[0];
        int ny = y[i] + d[1];
        if (nx < 0 || nx > 1000 || ny < 0 || ny > 1000) continue;
        auto it = pos.find((long long)nx * B + ny);
        if (it != pos.end()) dsu.unite(i, it->second);
      }
    }
    int comps = 0;
    for (int i = 0; i < N; i++) if (dsu.find(i) == i) comps++;
    cout << "Case " << tc << ": " << comps << "\n";
  }
  return 0;
}
