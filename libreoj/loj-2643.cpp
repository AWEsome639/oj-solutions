#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<pair<int, long long>>> g;
vector<int> par;
vector<long long> pw;
vector<int> tin, tout;
int timer = 0;

void dfsRoot(int u, int p) {
    tin[u] = timer++;
    for (auto &e : g[u]) {
        if (e.first == p) continue;
        par[e.first] = u;
        pw[e.first] = e.second;
        dfsRoot(e.first, u);
    }
    tout[u] = timer - 1;
}

bool inSub(int v, int u) { return tin[v] >= tin[u] && tout[v] <= tout[u]; }

int banA, banB;

void farthest(int u, int p, long long d, long long &best, int &far,
              vector<long long> &dist, vector<int> &pf) {
    dist[u] = d;
    if (d > best) { best = d; far = u; }
    for (auto &e : g[u]) {
        if (e.first == p) continue;
        if ((u == banA && e.first == banB) || (u == banB && e.first == banA)) continue;
        pf[e.first] = u;
        farthest(e.first, u, d + e.second, best, far, dist, pf);
    }
}

struct Comp { long long diam; long long radius; };

Comp analyze(int s) {
    vector<long long> dist(n + 1, 0);
    vector<int> pf(n + 1, 0);
    long long best = -1; int far = s;
    farthest(s, 0, 0, best, far, dist, pf);
    int A = far;
    best = -1; far = A;
    vector<long long> dist2(n + 1, 0);
    vector<int> pf2(n + 1, 0);
    farthest(A, 0, 0, best, far, dist2, pf2);
    int B = far;
    long long D = best;
    vector<int> chain;
    int cur = B;
    while (true) {
        chain.push_back(cur);
        if (cur == A) break;
        cur = pf2[cur];
    }
    long long radius = D;
    for (int x : chain) {
        long long da = dist2[x];
        long long db = D - dist2[x];
        radius = min(radius, max(da, db));
    }
    return {D, radius};
}

int main() {
    scanf("%d", &n);
    g.assign(n + 1, {});
    par.assign(n + 1, 0);
    pw.assign(n + 1, 0);
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    for (int i = 1; i < n; ++i) {
        int u, v; long long d;
        scanf("%d %d %lld", &u, &v, &d);
        g[u].push_back({v, d});
        g[v].push_back({u, d});
    }
    dfsRoot(1, 0);

    long long ans = LLONG_MAX;

    for (int v = 2; v <= n; ++v) {
        int u = par[v];
        long long w = pw[v];
        banA = u; banB = v;
        Comp c1 = analyze(v);
        Comp c2 = analyze(u);
        long long cand = max(c1.diam, max(c2.diam, c1.radius + c2.radius + w));
        ans = min(ans, cand);
    }

    printf("%lld\n", ans);
    return 0;
}
// Time: O(n^2), Memory: O(n)
