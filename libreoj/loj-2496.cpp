#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 998244353;
const int LOG = 18;

int n, m;
vector<int> adj[100005];
vector<int> children[100005];
int par[100005], tin[100005], tout[100005], timer = 0;
int up[LOG][100005];
bool isKey[100005];
vector<pair<int,int>> extra;

ll dp0[100005], dp1[100005];

bool anc(int u, int v) { return tin[u] <= tin[v] && tout[u] >= tout[v]; }

int lca(int u, int v) {
    if (anc(u, v)) return u;
    if (anc(v, u)) return v;
    for (int l = LOG-1; l >= 0; l--)
        if (!anc(up[l][u], v)) u = up[l][u];
    return up[0][u];
}

// rebuild tree rooted at r from current parent tree
void reroot(int r) {
    vector<vector<int>> tr(n+1);
    for (int u = 1; u <= n; u++)
        for (int v : children[u]) { tr[u].push_back(v); tr[v].push_back(u); }
    for (int i = 1; i <= n; i++) children[i].clear();
    vector<int> stk;
    stk.push_back(r); par[r] = 0;
    vector<bool> vis(n+1, false); vis[r] = true;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        for (int v : tr[u]) if (!vis[v]) {
            vis[v] = true; par[v] = u;
            children[u].push_back(v); stk.push_back(v);
        }
    }
    // tin/tout and up
    vector<int> order;
    stk.push_back(r);
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int v : children[u]) stk.push_back(v);
    }
    timer = 0;
    for (int i = 0; i < (int)order.size(); i++) tin[order[i]] = ++timer;
    for (int i = (int)order.size()-1; i >= 0; i--) {
        int u = order[i]; tout[u] = tin[u];
        for (int v : children[u]) tout[u] = max(tout[u], tout[v]);
    }
    for (int i = 1; i <= n; i++) up[0][i] = par[i] == 0 ? i : par[i];
    for (int l = 1; l < LOG; l++)
        for (int i = 1; i <= n; i++)
            up[l][i] = up[l-1][up[l-1][i]];
}

int main() {
    scanf("%d %d", &n, &m);
    vector<pair<int,int>> edges;
    for (int i = 0; i < m; i++) {
        int u, v; scanf("%d %d", &u, &v);
        adj[u].push_back(v); adj[v].push_back(u);
        edges.push_back({u, v});
    }
    // spanning tree from 1
    {
        vector<int> stk; stk.push_back(1); par[1] = 0;
        vector<bool> vis(n+1, false); vis[1] = true;
        while (!stk.empty()) {
            int u = stk.back(); stk.pop_back();
            for (int v : adj[u]) if (!vis[v]) {
                vis[v] = true; par[v] = u; children[u].push_back(v); stk.push_back(v);
            }
        }
        vector<int> order; vector<int> st2; st2.push_back(1);
        while (!st2.empty()) { int u=st2.back();st2.pop_back();order.push_back(u);for(int v:children[u])st2.push_back(v);}
        timer=0;
        for (int i=0;i<(int)order.size();i++) tin[order[i]]=++timer;
        for (int i=(int)order.size()-1;i>=0;i--){int u=order[i];tout[u]=tin[u];for(int v:children[u])tout[u]=max(tout[u],tout[v]);}
        for (int i=1;i<=n;i++) up[0][i]=par[i]==0?i:par[i];
        for (int l=1;l<LOG;l++) for(int i=1;i<=n;i++) up[l][i]=up[l-1][up[l-1][i]];
    }
    set<int> keySet;
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        if (!(par[v] == u || par[u] == v)) {
            extra.push_back(e);
            keySet.insert(u); keySet.insert(v);
        }
    }
    vector<int> keys(keySet.begin(), keySet.end());
    int k = keys.size();
    map<int,int> kid;
    for (int i = 0; i < k; i++) { kid[keys[i]] = i; isKey[keys[i]] = true; }

    if (k == 0) {
        reroot(1);
        vector<int> order; vector<int> stk; stk.push_back(1);
        while (!stk.empty()) { int u=stk.back();stk.pop_back();order.push_back(u);for(int v:children[u])stk.push_back(v);}
        for (int idx=(int)order.size()-1;idx>=0;idx--){int u=order[idx];ll f0=1,f1=1;
            for(int v:children[u]){f0=f0*((dp0[v]+dp1[v])%MOD)%MOD;f1=f1*dp0[v]%MOD;}dp0[u]=f0;dp1[u]=f1;}
        printf("%lld\n", (dp0[1] + dp1[1]) % MOD);
        return 0;
    }

    // root = LCA of keys, reroot tree there
    int r = keys[0];
    for (int x : keys) r = lca(r, x);
    reroot(r);

    // ordinary off-key subtree DP
    vector<int> order; vector<int> stk; stk.push_back(r);
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int v : children[u]) stk.push_back(v);
    }
    for (int idx = (int)order.size()-1; idx >= 0; idx--) {
        int u = order[idx];
        ll f0 = 1, f1 = 1;
        for (int v : children[u]) {
            if (isKey[v]) continue;
            f0 = f0 * ((dp0[v] + dp1[v]) % MOD) % MOD;
            f1 = f1 * dp0[v] % MOD;
        }
        dp0[u] = f0; dp1[u] = f1;
    }

    vector<int> vn = keys;
    sort(vn.begin(), vn.end(), [](int a, int b){ return tin[a] < tin[b]; });
    int sz = vn.size();
    for (int i = 0; i+1 < sz; i++) vn.push_back(lca(vn[i], vn[i+1]));
    sort(vn.begin(), vn.end(), [](int a, int b){ return tin[a] < tin[b]; });
    vn.erase(unique(vn.begin(), vn.end()), vn.end());
    int V = vn.size();

    vector<vector<int>> vch(V);
    vector<int> vst;
    for (int i = 0; i < V; i++) {
        while (!vst.empty() && !anc(vn[vst.back()], vn[i])) vst.pop_back();
        if (!vst.empty()) vch[vst.back()].push_back(i);
        vst.push_back(i);
    }
    int root = 0;

    struct Edge { int a, b; vector<int> chain; ll T[2][2]; };
    vector<Edge> ve;
    for (int i = 0; i < V; i++) {
        for (int j : vch[i]) {
            int a = vn[i], b = vn[j];
            vector<int> chain;
            int cur = b;
            while (cur != a) { chain.push_back(cur); cur = par[cur]; }
            reverse(chain.begin(), chain.end());
            chain.pop_back();
            ll T[2][2] = {{0,0},{0,0}};
            for (int sb = 0; sb <= 1; sb++) {
                if (chain.empty()) {
                    T[0][sb] = 1; T[1][sb] = (sb == 0 ? 1 : 0);
                    continue;
                }
                auto local = [&](int x, int exc, ll &lf0, ll &lf1) {
                    lf0 = 1; lf1 = 1;
                    for (int v : children[x]) {
                        if (v == exc) continue;
                        lf0 = lf0 * ((dp0[v] + dp1[v]) % MOD) % MOD;
                        lf1 = lf1 * dp0[v] % MOD;
                    }
                };
                ll f0b, f1b;
                local(chain.back(), b, f0b, f1b);
                ll h0 = f0b, h1 = f1b;
                if (sb == 1) h1 = 0;
                for (int qi = (int)chain.size()-2; qi >= 0; qi--) {
                    int x = chain[qi];
                    ll lf0, lf1;
                    local(x, chain[qi+1], lf0, lf1);
                    ll n0 = lf0 * ((h0 + h1) % MOD) % MOD;
                    ll n1 = lf1 * h0 % MOD;
                    h0 = n0; h1 = n1;
                }
                T[0][sb] = (h0 + h1) % MOD;
                T[1][sb] = h0;
            }
            Edge e; e.a = i; e.b = j; e.chain = chain;
            memcpy(e.T, T, sizeof(T));
            ve.push_back(e);
        }
    }

    vector<ll> g0(V), g1(V);
    for (int i = 0; i < V; i++) {
        int x = vn[i];
        set<int> exc;
        for (int j : vch[i]) exc.insert(vn[j]);
        for (auto &e : ve) if (e.a == i && !e.chain.empty()) exc.insert(e.chain[0]);
        ll f0 = 1, f1 = 1;
        for (int v : children[x]) {
            if (exc.count(v)) continue;
            f0 = f0 * ((dp0[v] + dp1[v]) % MOD) % MOD;
            f1 = f1 * dp0[v] % MOD;
        }
        g0[i] = f0; g1[i] = f1;
    }

    ll ans = 0;
    int full = 1 << k;
    vector<ll> d0(V), d1(V);
    for (int mask = 0; mask < full; mask++) {
        bool ok = true;
        for (auto &e : extra) {
            int u = kid[e.first], v = kid[e.second];
            if (((mask >> u) & 1) && ((mask >> v) & 1)) { ok = false; break; }
        }
        if (!ok) continue;
        for (int idx = V-1; idx >= 0; idx--) {
            ll f0 = g0[idx], f1 = g1[idx];
            for (int j : vch[idx]) {
                ll c0 = d0[j], c1 = d1[j];
                ll t00 = 1, t01 = 0, t10 = 0, t11 = 0;
                for (auto &e : ve) if (e.a == idx && e.b == j) {
                    t00 = e.T[0][0]; t01 = e.T[0][1];
                    t10 = e.T[1][0]; t11 = e.T[1][1];
                }
                ll cont0 = (t00 * c0 + t01 * c1) % MOD;
                ll cont1 = (t10 * c0 + t11 * c1) % MOD;
                f0 = f0 * cont0 % MOD;
                f1 = f1 * cont1 % MOD;
            }
            if (isKey[vn[idx]]) {
                int s = (mask >> kid[vn[idx]]) & 1;
                d0[idx] = s ? 0 : f0;
                d1[idx] = s ? f1 : 0;
            } else {
                d0[idx] = f0; d1[idx] = f1;
            }
        }
        ans = (ans + d0[root] + d1[root]) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(2^k * (k + m) + n), Memory: O(n)
