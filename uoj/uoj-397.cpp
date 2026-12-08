// UOJ #397 情报中心  —  brute-force reference (O(m^2 * path length))
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 50005, LOG = 17;

namespace io {
  static const int BUF = 1 << 20;
  char buf[BUF]; int len = 0, pos = 0;
  inline int gc() {
    if (pos == len) { len = (int)fread(buf, 1, BUF, stdin); pos = 0; if (len <= 0) return -1; }
    return buf[pos++];
  }
  inline bool readInt(ll &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    if (neg) x = -x;
    return true;
  }
}

int n, m;
vector<int> head, nxt, eto, eid2;
int par[LOG][MAXN], dep[MAXN], eidUp[MAXN];
ll pw[MAXN], ec[MAXN];
int qx[MAXN], qy[MAXN]; ll qv[MAXN];

inline void addEdge(int u, int v, int id) {
  eto.push_back(v); eid2.push_back(id); nxt.push_back(head[u]); head[u] = (int)eto.size() - 1;
}

// collect edge ids on path a-b into out
void collect(int a, int b, vector<int> &out) {
  while (dep[a] > dep[b]) { out.push_back(eidUp[a]); a = par[0][a]; }
  while (dep[b] > dep[a]) { out.push_back(eidUp[b]); b = par[0][b]; }
  while (a != b) {
    out.push_back(eidUp[a]); out.push_back(eidUp[b]);
    a = par[0][a]; b = par[0][b];
  }
}

int main() {
  ll T;
  if (!io::readInt(T)) return 0;
  while (T--) {
    ll t;
    io::readInt(t); n = (int)t;
    head.assign(n + 1, -1); nxt.clear(); eto.clear(); eid2.clear();
    for (int i = 0; i < n - 1; i++) {
      ll a, b, c; io::readInt(a); io::readInt(b); io::readInt(c);
      ec[i] = c;
      addEdge((int)a, (int)b, i); addEdge((int)b, (int)a, i);
    }
    // iterative BFS/DFS from 1
    {
      vector<int> st; st.push_back(1);
      for (int i = 1; i <= n; i++) { dep[i] = 0; eidUp[i] = -1; par[0][i] = 0; }
      vector<char> vis(n + 1, 0); vis[1] = 1; par[0][1] = 1;
      while (!st.empty()) {
        int u = st.back(); st.pop_back();
        for (int e = head[u]; e != -1; e = nxt[e]) {
          int v = eto[e];
          if (vis[v]) continue;
          vis[v] = 1; dep[v] = dep[u] + 1; par[0][v] = u; eidUp[v] = eid2[e]; pw[v] = ec[eid2[e]];
          st.push_back(v);
        }
      }
    }
    for (int k = 1; k < LOG; k++)
      for (int v = 1; v <= n; v++) par[k][v] = par[k-1][par[k-1][v]];

    ll mm; io::readInt(mm); m = (int)mm;
    vector<ll> key(m); vector<vector<int>> pe(m);
    long long total = 0;
    for (int i = 0; i < m; i++) {
      ll x, y, v; io::readInt(x); io::readInt(y); io::readInt(v);
      qx[i] = (int)x; qy[i] = (int)y; qv[i] = v;
      pe[i].reserve(min(n, 64));
      collect((int)x, (int)y, pe[i]);
      total += (long long)pe[i].size();
      ll s = 0; for (int e : pe[i]) s += ec[e];
      key[i] = s - v;
    }
    if (total > 20000000LL) { // huge: per-pair walk would be needed; still correct but slow
      // fall back: compute per pair without stored lists
      ll best = LLONG_MIN; bool found = false;
      vector<int> A, B;
      for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) {
        A.clear(); B.clear();
        collect(qx[i], qy[i], A); collect(qx[j], qy[j], B);
        ll common = 0; bool any = false;
        // O(|A|*|B|) too slow; sort-based
        sort(A.begin(), A.end()); sort(B.begin(), B.end());
        size_t p = 0, q = 0;
        while (p < A.size() && q < B.size()) {
          if (A[p] == B[q]) { common += ec[A[p]]; any = true; p++; q++; }
          else if (A[p] < B[q]) p++; else q++;
        }
        if (!any) continue;
        ll val = key[i] + key[j] - common;
        if (!found || val > best) { best = val; found = true; }
      }
      if (!found) printf("F\n"); else printf("%lld\n", best);
      continue;
    }
    vector<int> mark(n, -1);
    ll best = LLONG_MIN; bool found = false;
    for (int i = 0; i < m; i++) {
      for (int e : pe[i]) mark[e] = i;
      for (int j = i + 1; j < m; j++) {
        ll common = 0; bool any = false;
        for (int e : pe[j]) if (mark[e] == i) { common += ec[e]; any = true; }
        if (!any) continue;
        ll val = key[i] + key[j] - common;
        if (!found || val > best) { best = val; found = true; }
      }
    }
    if (!found) printf("F\n"); else printf("%lld\n", best);
  }
  return 0;
}
