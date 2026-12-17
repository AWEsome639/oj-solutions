#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int BMAX = 405;

/* Maximum-weight matching in a general graph, O(n^3).
   Adapted from the standard weighted blossom implementation (uoj #81 template). */
struct Blossom {
  const ll inf;
  struct edge { int u, v; ll w; };
  edge g[BMAX * 2][BMAX * 2];
  int n, n_x, match[BMAX * 2], slack[BMAX * 2], st[BMAX * 2], pa[BMAX * 2];
  int flower_from[BMAX * 2][BMAX * 2], S[BMAX * 2], vis[BMAX * 2];
  ll lab[BMAX * 2];
  vector<int> flower[BMAX * 2];
  deque<int> q;
  Blossom() : inf((ll)4e18) {}
  inline ll dist(const edge &e) const {
    return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2;
  }
  void init(int _n) {
    n = _n;
    q.clear();
    n_x = n;
    for (int u = 1; u <= n * 2; ++u) {
      match[u] = slack[u] = st[u] = pa[u] = S[u] = vis[u] = 0;
      lab[u] = 0;
      for (int v = 1; v <= n * 2; ++v) {
        g[u][v] = edge{u, v, 0};
        flower_from[u][v] = 0;
      }
      flower[u].clear();
    }
  }
  void add_edge(int u, int v, ll w) {
    if (w > g[u][v].w) {
      g[u][v].w = w;
      g[v][u].w = w;
    }
  }
  inline void update_slack(int u, int x) {
    if (!slack[x] || dist(g[u][x]) < dist(g[slack[x]][x])) slack[x] = u;
  }
  inline void set_slack(int x) {
    slack[x] = 0;
    for (int u = 1; u <= n; ++u) {
      if (g[u][x].w > 0 && st[u] != x && S[st[u]] == 0) update_slack(u, x);
    }
  }
  inline void q_push(int x) {
    if (x <= n) return q.push_back(x);
    for (int i = 0; i < (int)flower[x].size(); i++) q_push(flower[x][i]);
  }
  inline void set_st(int x, int b) {
    st[x] = b;
    if (x <= n) return;
    for (int i = 0; i < (int)flower[x].size(); ++i) set_st(flower[x][i], b);
  }
  inline int get_pr(int b, int xr) {
    int pr = (int)(find(flower[b].begin(), flower[b].end(), xr) - flower[b].begin());
    if (pr % 2 == 1) {
      reverse(flower[b].begin() + 1, flower[b].end());
      return (int)flower[b].size() - pr;
    } else return pr;
  }
  inline void set_match(int u, int v) {
    match[u] = g[u][v].v;
    if (u <= n) return;
    edge e = g[u][v];
    int xr = flower_from[u][e.u], pr = get_pr(u, xr);
    for (int i = 0; i < pr; ++i) set_match(flower[u][i], flower[u][i ^ 1]);
    set_match(xr, v);
    rotate(flower[u].begin(), flower[u].begin() + pr, flower[u].end());
  }
  inline void augment(int u, int v) {
    int xnv = st[match[u]];
    set_match(u, v);
    if (!xnv) return;
    set_match(xnv, st[pa[xnv]]);
    augment(st[pa[xnv]], xnv);
  }
  inline int get_lca(int u, int v) {
    static int t = 0;
    for (++t; u || v; swap(u, v)) {
      if (u == 0) continue;
      if (vis[u] == t) return u;
      vis[u] = t;
      u = st[match[u]];
      if (u) u = st[pa[u]];
    }
    return 0;
  }
  inline void add_blossom(int u, int lca, int v) {
    int b = n + 1;
    while (b <= n_x && st[b]) ++b;
    if (b > n_x) ++n_x;
    lab[b] = 0, S[b] = 0;
    match[b] = match[lca];
    flower[b].clear();
    flower[b].push_back(lca);
    for (int x = u, y; x != lca; x = st[pa[y]]) {
      flower[b].push_back(x), flower[b].push_back(y = st[match[x]]), q_push(y);
    }
    reverse(flower[b].begin() + 1, flower[b].end());
    for (int x = v, y; x != lca; x = st[pa[y]]) {
      flower[b].push_back(x), flower[b].push_back(y = st[match[x]]), q_push(y);
    }
    set_st(b, b);
    for (int x = 1; x <= n_x; ++x) g[b][x].w = g[x][b].w = 0;
    for (int x = 1; x <= n; ++x) flower_from[b][x] = 0;
    for (int i = 0; i < (int)flower[b].size(); ++i) {
      int xs = flower[b][i];
      for (int x = 1; x <= n_x; ++x) {
        if (g[b][x].w == 0 || dist(g[xs][x]) < dist(g[b][x]))
          g[b][x] = g[xs][x], g[x][b] = g[x][xs];
      }
      for (int x = 1; x <= n; ++x) {
        if (flower_from[xs][x]) flower_from[b][x] = xs;
      }
    }
    set_slack(b);
  }
  inline void expand_blossom(int b) {
    for (int i = 0; i < (int)flower[b].size(); ++i) set_st(flower[b][i], flower[b][i]);
    int xr = flower_from[b][g[b][pa[b]].u], pr = get_pr(b, xr);
    for (int i = 0; i < pr; i += 2) {
      int xs = flower[b][i], xns = flower[b][i + 1];
      pa[xs] = g[xns][xs].u;
      S[xs] = 1, S[xns] = 0;
      slack[xs] = 0, set_slack(xns);
      q_push(xns);
    }
    S[xr] = 1, pa[xr] = pa[b];
    for (int i = pr + 1; i < (int)flower[b].size(); ++i) {
      int xs = flower[b][i];
      S[xs] = -1, set_slack(xs);
    }
    st[b] = 0;
  }
  inline bool on_found_edge(const edge &e) {
    int u = st[e.u], v = st[e.v];
    if (S[v] == -1) {
      pa[v] = e.u, S[v] = 1;
      int nu = st[match[v]];
      slack[v] = slack[nu] = 0;
      S[nu] = 0, q_push(nu);
    } else if (S[v] == 0) {
      int lca = get_lca(u, v);
      if (!lca) { augment(u, v); augment(v, u); return true; }
      else add_blossom(u, lca, v);
    }
    return false;
  }
  inline bool matching() {
    for (int i = 0; i <= n_x; i++) S[i] = -1, slack[i] = 0;
    q.clear();
    for (int x = 1; x <= n_x; ++x) {
      if (st[x] == x && !match[x]) pa[x] = 0, S[x] = 0, q_push(x);
    }
    if (q.empty()) return false;
    for (;;) {
      while ((int)q.size()) {
        int u = q.front();
        q.pop_front();
        if (S[st[u]] == 1) continue;
        for (int v = 1; v <= n; ++v) {
          if (g[u][v].w > 0 && st[u] != st[v]) {
            if (dist(g[u][v]) == 0) {
              if (on_found_edge(g[u][v])) return true;
            } else update_slack(u, st[v]);
          }
        }
      }
      ll d = inf;
      for (int b = n + 1; b <= n_x; ++b) {
        if (st[b] == b && S[b] == 1) d = min(d, lab[b] / 2);
      }
      for (int x = 1; x <= n_x; ++x) {
        if (st[x] == x && slack[x]) {
          if (S[x] == -1) d = min(d, dist(g[slack[x]][x]));
          else if (S[x] == 0) d = min(d, dist(g[slack[x]][x]) / 2);
        }
      }
      for (int u = 1; u <= n; ++u) {
        if (S[st[u]] == 0) {
          if (lab[u] <= d) return false;
          lab[u] -= d;
        } else if (S[st[u]] == 1) lab[u] += d;
      }
      for (int b = n + 1; b <= n_x; ++b) {
        if (st[b] == b) {
          if (S[st[b]] == 0) lab[b] += d * 2;
          else if (S[st[b]] == 1) lab[b] -= d * 2;
        }
      }
      q.clear();
      for (int x = 1; x <= n_x; ++x) {
        if (st[x] == x && slack[x] && st[slack[x]] != x && dist(g[slack[x]][x]) == 0)
          if (on_found_edge(g[slack[x]][x])) return true;
      }
      for (int b = n + 1; b <= n_x; ++b) {
        if (st[b] == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);
      }
    }
  }
  ll solve(int &cnt) {
    for (int i = 0; i <= n; i++) match[i] = 0;
    n_x = n;
    cnt = 0;
    for (int u = 0; u <= n; ++u) st[u] = u, flower[u].clear();
    ll w_max = 0;
    for (int u = 1; u <= n; ++u) {
      for (int v = 1; v <= n; ++v) {
        flower_from[u][v] = (u == v ? u : 0);
        w_max = max(w_max, g[u][v].w);
      }
    }
    for (int u = 1; u <= n; ++u) lab[u] = w_max;
    while (matching()) ++cnt;
    ll ans = 0;
    for (int u = 1; u <= n; ++u) {
      if (match[u] && match[u] < u) ans += g[u][match[u]].w;
    }
    return ans;
  }
};

static Blossom M;
static vector<vector<pair<int, ll> > > adj;
static vector<ll> val;

static void dfs(int u, int p, ll x) {
  val[u] = x;
  for (size_t i = 0; i < adj[u].size(); i++) {
    int v = adj[u][i].first;
    if (v == p) continue;
    dfs(v, u, x ^ adj[u][i].second);
  }
}

int main() {
  int n;
  if (!(cin >> n)) return 0;
  adj.assign(n + 1, vector<pair<int, ll> >());
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    ll w;
    cin >> u >> v >> w;
    adj[u].push_back(make_pair(v, w));
    adj[v].push_back(make_pair(u, w));
  }
  val.assign(n + 1, 0);
  dfs(1, 0, 0);
  const ll BASE = (1LL << 25);
  M.init(n);
  for (int u = 1; u <= n; u++) {
    for (int v = u + 1; v <= n; v++) {
      ll cost = val[u] ^ val[v];
      M.add_edge(u, v, BASE - cost);
    }
  }
  int cnt = 0;
  M.solve(cnt);
  vector<pair<int, int> > pairs;
  ll total = 0;
  vector<int> used(n + 1, 0);
  for (int u = 1; u <= n; u++) {
    int v = M.match[u];
    if (v < u) continue;
    pairs.push_back(make_pair(u, v));
    total += (val[u] ^ val[v]);
    used[u] = used[v] = 1;
  }
  if (cnt != n / 2 || (int)pairs.size() != n / 2) {
    /* Fallback should never trigger; keep output valid if it did. */
    pairs.clear();
    total = 0;
    for (int u = 1; u <= n; u++) used[u] = 0;
    for (int u = 1; u <= n; u++) {
      if (used[u]) continue;
      for (int v = u + 1; v <= n; v++) {
        if (!used[v]) {
          used[u] = used[v] = 1;
          pairs.push_back(make_pair(u, v));
          total += val[u] ^ val[v];
          break;
        }
      }
    }
  }
  cout << total << "\n";
  for (size_t i = 0; i < pairs.size(); i++)
    cout << pairs[i].first << " " << pairs[i].second << "\n";
  return 0;
}
