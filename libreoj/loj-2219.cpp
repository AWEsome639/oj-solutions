#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n;
vector<vector<int>> adj;
vector<int> dfn, depth, par;
vector<vector<int>> up;
int dfnClock = 0;
int LOG;
vector<int> mark, nodeId;
int stamp = 0, nstamp = 0;
vector<int> nodeStamp;

void dfsRoot(int root) {
    dfn.assign(n+1, 0);
    depth.assign(n+1, 0);
    par.assign(n+1, 0);
    vector<int> st;
    st.push_back(root);
    par[root] = 0;
    depth[root] = 0;
    vector<int> idx(n+1, 0);
    dfn[root] = ++dfnClock;
    while (!st.empty()) {
        int u = st.back();
        if (idx[u] < (int)adj[u].size()) {
            int v = adj[u][idx[u]++];
            if (v == par[u]) continue;
            par[v] = u;
            depth[v] = depth[u] + 1;
            dfn[v] = ++dfnClock;
            st.push_back(v);
        } else {
            st.pop_back();
        }
    }
}

void buildLCA() {
    LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    up.assign(LOG, vector<int>(n+1, 0));
    for (int i = 1; i <= n; i++) up[0][i] = par[i];
    for (int k = 1; k < LOG; k++)
        for (int i = 1; i <= n; i++)
            up[k][i] = up[k-1][up[k-1][i]];
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int k = 0; k < LOG; k++) if (diff >> k & 1) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG-1; k >= 0; k--)
        if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
}

int dist(int u, int v) { return depth[u] + depth[v] - 2*depth[lca(u,v)]; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    adj.assign(n+1, {});
    for (int i = 0; i < n-1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfsRoot(1);
    buildLCA();
    mark.assign(n+1, 0);
    nodeId.assign(n+1, 0);
    nodeStamp.assign(n+1, 0);

    int q;
    cin >> q;
    while (q--) {
        int k; cin >> k;
        vector<int> sel(k);
        for (int i = 0; i < k; i++) cin >> sel[i];
        if (k == 1) {
            cout << "0 0 0\n";
            continue;
        }
        vector<int> nodes = sel;
        sort(sel.begin(), sel.end(), [&](int a, int b) { return dfn[a] < dfn[b]; });
        for (int i = 0; i+1 < k; i++) nodes.push_back(lca(sel[i], sel[i+1]));
        sort(nodes.begin(), nodes.end(), [&](int a, int b) { return dfn[a] < dfn[b]; });
        nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());

        vector<vector<pair<int,int>>> vt(nodes.size());
        nstamp++;
        for (int i = 0; i < (int)nodes.size(); i++) {
            nodeId[nodes[i]] = i;
            nodeStamp[nodes[i]] = nstamp;
        }

        vector<int> stk;
        stk.push_back(0);
        for (int i = 1; i < (int)nodes.size(); i++) {
            int u = nodes[i];
            int l = lca(nodes[stk.back()], u);
            while (stk.size() >= 2 && depth[nodes[stk[stk.size()-2]]] >= depth[l]) {
                int a = stk[stk.size()-2], b = stk.back();
                vt[a].push_back({b, dist(nodes[a], nodes[b])});
                stk.pop_back();
            }
            if (depth[nodes[stk.back()]] > depth[l]) {
                int b = stk.back(); stk.pop_back();
                int lid = nodeId[l];
                vt[lid].push_back({b, dist(l, nodes[b])});
                if (stk.empty() || nodes[stk.back()] != l) stk.push_back(lid);
            }
            stk.push_back(i);
        }
        while (stk.size() >= 2) {
            int a = stk[stk.size()-2], b = stk.back();
            vt[a].push_back({b, dist(nodes[a], nodes[b])});
            stk.pop_back();
        }

        int N = nodes.size();
        stamp++;
        for (int x : sel) mark[x] = stamp;
        vector<int> cnt(N, 0);
        vector<ll> near(N, LLONG_MAX/4), down(N, -LLONG_MAX/4);
        vector<bool> isSel(N, false);
        for (int i = 0; i < N; i++) isSel[i] = (mark[nodes[i]] == stamp);

        ll sumDist = 0, minPair = LLONG_MAX, diam = 0;
        vector<int> order;
        vector<int> st;
        st.push_back(0);
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            order.push_back(u);
            for (auto &e : vt[u]) st.push_back(e.first);
        }
        reverse(order.begin(), order.end());

        for (int u : order) {
            cnt[u] = isSel[u] ? 1 : 0;
            near[u] = isSel[u] ? 0 : LLONG_MAX/4;
            down[u] = isSel[u] ? 0 : -LLONG_MAX/4;
            ll bestHeight = isSel[u] ? 0 : -LLONG_MAX/4;
            for (auto &e : vt[u]) {
                int v = e.first; ll w = e.second;
                cnt[u] += cnt[v];
                sumDist += (ll)w * cnt[v] * (k - cnt[v]);
                if (near[u] < LLONG_MAX/4 && near[v] < LLONG_MAX/4)
                    minPair = min(minPair, near[u] + w + near[v]);
                near[u] = min(near[u], w + near[v]);
                if (bestHeight > -LLONG_MAX/4 && down[v] > -LLONG_MAX/4)
                    diam = max(diam, bestHeight + w + down[v]);
                if (down[v] > -LLONG_MAX/4)
                    bestHeight = max(bestHeight, w + down[v]);
                if (down[v] > -LLONG_MAX/4)
                    down[u] = max(down[u], w + down[v]);
            }
        }
        cout << sumDist << " " << minPair << " " << diam << "\n";
    }
    return 0;
}
// Time: O((n + sum k log n) log n), Memory: O(n log n)
