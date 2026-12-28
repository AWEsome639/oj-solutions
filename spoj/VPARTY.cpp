#include <bits/stdc++.h>
using namespace std;
struct Blossom {
    int n;
    vector<vector<int>> g;
    vector<int> match, p, base, q;
    vector<char> used, blossom;
    Blossom(int n) : n(n), g(n), match(n, -1), p(n), base(n), q(n), used(n), blossom(n) {}
    void addEdge(int u, int v) { g[u].push_back(v); g[v].push_back(u); }
    int lca(int a, int b) {
        vector<char> seen(n, 0);
        while (true) {
            a = base[a]; seen[a] = 1;
            if (match[a] == -1) break;
            a = p[match[a]];
        }
        while (true) {
            b = base[b];
            if (seen[b]) return b;
            b = p[match[b]];
        }
    }
    void markPath(int v, int b, int child) {
        while (base[v] != b) {
            blossom[base[v]] = blossom[base[match[v]]] = 1;
            p[v] = child;
            child = match[v];
            v = p[match[v]];
        }
    }
    bool findPath(int root) {
        fill(used.begin(), used.end(), 0);
        fill(p.begin(), p.end(), -1);
        for (int i = 0; i < n; i++) base[i] = i;
        int qh = 0, qt = 0;
        q[qt++] = root; used[root] = 1;
        while (qh < qt) {
            int v = q[qh++];
            for (int u : g[v]) {
                if (base[v] == base[u] || match[v] == u) continue;
                if (u == root || (match[u] != -1 && p[match[u]] != -1)) {
                    int curbase = lca(v, u);
                    fill(blossom.begin(), blossom.end(), 0);
                    markPath(v, curbase, u);
                    markPath(u, curbase, v);
                    for (int i = 0; i < n; i++) if (blossom[base[i]]) {
                        base[i] = curbase;
                        if (!used[i]) { used[i] = 1; q[qt++] = i; }
                    }
                } else if (p[u] == -1) {
                    p[u] = v;
                    if (match[u] == -1) {
                        int cur = u;
                        while (cur != -1) {
                            int pv = p[cur];
                            int nv = (pv == -1) ? -1 : match[pv];
                            match[cur] = pv;
                            if (pv != -1) match[pv] = cur;
                            cur = nv;
                        }
                        return true;
                    } else {
                        int mu = match[u];
                        used[mu] = 1; q[qt++] = mu;
                    }
                }
            }
        }
        return false;
    }
    int maxMatching() {
        for (int v = 0; v < n; v++) if (match[v] == -1) {
            for (int u : g[v]) if (match[u] == -1) { match[v] = u; match[u] = v; break; }
        }
        for (int i = 0; i < n; i++) if (match[i] == -1) findPath(i);
        int cnt = 0;
        for (int i = 0; i < n; i++) if (match[i] != -1) cnt++;
        return cnt / 2;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    Blossom bl(N);
    vector<char> touched(N, 0);
    for (int i = 0; i < M; i++) {
        int a, b; cin >> a >> b; --a; --b;
        touched[a] = touched[b] = 1;
        if (a != b) bl.addEdge(a, b);
    }
    int mm = bl.maxMatching();
    cout << N - mm << '\n';
    return 0;
}
