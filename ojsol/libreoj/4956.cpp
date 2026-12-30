#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;

    vector<int> forced(N, -1);
    vector<int> fa(N);
    iota(fa.begin(), fa.end(), 0);
    function<int(int)> find = [&](int x){
        while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; }
        return x;
    };
    auto unite = [&](int a, int b){
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        fa[rb] = ra; return true;
    };

    bool ok = true;
    vector<pair<int,int>> fe;
    for (int i = 0; i < M; i++) {
        int a, b; cin >> a >> b;
        fe.push_back({a, b});
        if (forced[a] != -1) ok = false;
        forced[a] = b;
        if (find(a) == find(b)) ok = false;
        else unite(a, b);
    }
    vector<pair<int,int>> bad;
    for (int i = 0; i < K; i++) {
        int c, d; cin >> c >> d;
        bad.push_back({c, d});
    }

    if (!ok) { cout << "NO\n"; return 0; }

    vector<int> comp(N);
    map<int,int> cid;
    vector<vector<int>> V;
    for (int i = 0; i < N; i++) {
        int r = find(i);
        if (!cid.count(r)) { cid[r] = V.size(); V.push_back({}); }
        comp[i] = cid[r];
        V[cid[r]].push_back(i);
    }
    int tot = (int)V.size();

    vector<int> rt(tot, -1);
    for (int c = 0; c < tot; c++)
        for (int u : V[c])
            if (forced[u] == -1) { rt[c] = u; break; }

    // relevant forbidden edges: start must be the block root of its component
    vector<vector<int>> br(tot);
    for (size_t i = 0; i < bad.size(); i++) {
        int c = bad[i].first, d = bad[i].second;
        int X = comp[c];
        if (rt[X] == c) br[X].push_back(d);
    }

    // G[Y] = list of X such that X cannot point to Y (auxiliary edge Y -> X)
    vector<vector<int>> G(tot);
    for (int X = 0; X < tot; X++) {
        map<int,int> cnt;
        for (int d : br[X]) cnt[comp[d]]++;
        for (auto it = cnt.begin(); it != cnt.end(); ++it) {
            int Y = it->first, c = it->second;
            if (Y != X && c == (int)V[Y].size()) G[Y].push_back(X);
        }
    }
    for (int y = 0; y < tot; y++) sort(G[y].begin(), G[y].end());

    vector<int> nxt(tot + 1);
    vector<bool> vis(tot, false);
    vector<int> par(tot, -1);

    auto get = [&](int u) {
        while (nxt[u] != u) { nxt[u] = nxt[nxt[u]]; u = nxt[u]; }
        return u;
    };

    auto walk = [&](int root, bool save) {
        vis[root] = true;
        nxt[root] = get(root + 1);
        vector<int> stk; stk.push_back(root);
        while (!stk.empty()) {
            int u = stk.back(); stk.pop_back();
            int v = get(0);
            while (v < tot) {
                if (binary_search(G[u].begin(), G[u].end(), v)) {
                    v = get(v + 1); continue;
                }
                vis[v] = true;
                nxt[v] = get(v + 1);
                if (save) par[v] = u;
                stk.push_back(v);
                v = get(v + 1);
            }
        }
    };

    iota(nxt.begin(), nxt.end(), 0);
    int last = -1;
    for (int i = 0; i < tot; i++) {
        if (!vis[i]) { last = i; walk(i, false); }
    }

    vis.assign(tot, false);
    iota(nxt.begin(), nxt.end(), 0);
    walk(last, true);

    for (int i = 0; i < tot; i++) if (!vis[i]) { cout << "NO\n"; return 0; }

    vector<pair<int,int>> edges = fe;
    int rootc = last;
    for (int X = 0; X < tot; X++) {
        if (X == rootc) continue;
        int p = par[X];
        int x = rt[X];
        sort(br[X].begin(), br[X].end());
        int chosen = -1;
        for (int y : V[p]) {
            if (!binary_search(br[X].begin(), br[X].end(), y)) { chosen = y; break; }
        }
        if (chosen < 0) { cout << "NO\n"; return 0; }
        edges.push_back({x, chosen});
    }

    for (size_t i = 0; i < edges.size(); i++)
        cout << edges[i].first << ' ' << edges[i].second << '\n';
    return 0;
}
