#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) {
        for (int i = 0; i <= n; i++) p[i] = i;
    }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};

int n, m;
vector<int> ea, eb, el, ep;

bool feasible(int W, bool build = false, vector<int>* orient = nullptr) {
    DSU flex(n), all(n);
    vector<int> bal(n + 1, 0);
    vector<int> kind(m); // 0 flexible, 1 forced a->b, 2 forced b->a
    for (int i = 0; i < m; i++) {
        bool ab = el[i] <= W;
        bool ba = ep[i] <= W;
        if (!ab && !ba) return false;
        all.unite(ea[i], eb[i]);
        if (ab && ba) {
            flex.unite(ea[i], eb[i]);
            kind[i] = 0;
        } else if (ab) {
            bal[ea[i]]++; bal[eb[i]]--;
            kind[i] = 1;
        } else {
            bal[eb[i]]++; bal[ea[i]]--;
            kind[i] = 2;
        }
    }
    // connectivity over all active vertices
    int root = -1;
    for (int i = 1; i <= n; i++) {
        // active check: vertex appears in some edge
    }
    for (int i = 0; i < m; i++) {
        if (root == -1) root = all.find(ea[i]);
        else if (all.find(ea[i]) != root) return false;
    }
    if (root != -1 && all.find(1) != root) return false;
    // per flexible component sum bal == 0
    vector<long long> sum(n + 1, 0);
    for (int i = 1; i <= n; i++) sum[flex.find(i)] += bal[i];
    for (int i = 1; i <= n; i++)
        if (flex.find(i) == i && sum[i] != 0) return false;

    if (!build) return true;

    // orient flexible edges: build spanning forest, leaf elimination
    vector<vector<pair<int,int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        if (kind[i] == 0) {
            adj[ea[i]].push_back({eb[i], i});
            adj[eb[i]].push_back({ea[i], i});
        }
    }
    vector<int> vis(n + 1, 0);
    vector<int> par(n + 1, -1), parEdge(n + 1, -1);
    function<void(int,int)> dfs = [&](int u, int pe) {
        vis[u] = 1; parEdge[u] = pe;
        for (auto& e : adj[u]) {
            int v = e.first, id = e.second;
            if (!vis[v]) { par[v] = u; dfs(v, id); }
        }
    };
    for (int i = 1; i <= n; i++) if (!vis[i]) dfs(i, -1);

    // orient flexible tree edges bottom-up to balance bal
    vector<int> order;
    for (int i = 1; i <= n; i++) {
        int u = i;
        while (par[u] != -1) { order.push_back(u); u = par[u]; }
    }
    // process leaves first: use DFS order reversed
    vector<int> deg(n + 1, 0);
    for (int i = 1; i <= n; i++) if (par[i] != -1) deg[par[i]]++;
    queue<int> q;
    for (int i = 1; i <= n; i++) if (deg[i] == 0) q.push(i);
    // orient: edge between u and par[u]
    orient->assign(m, 0);
    for (int i = 0; i < m; i++) {
        if (kind[i] == 1) (*orient)[i] = 1; // a->b
        else if (kind[i] == 2) (*orient)[i] = 2; // b->a
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (par[u] == -1) continue;
        int p = par[u];
        int eid = parEdge[u];
        if (bal[u] > 0) {
            // excess out: need incoming: p -> u
            (*orient)[eid] = 1;
            bal[p]++; bal[u]--;
        } else if (bal[u] < 0) {
            // excess in: outgoing: u -> p
            (*orient)[eid] = 2;
            bal[p]--; bal[u]++;
        } else {
            (*orient)[eid] = 1;
        }
        if (--deg[p] == 0) q.push(p);
    }
    return true;
}

int main() {
    scanf("%d %d", &n, &m);
    ea.resize(m); eb.resize(m); el.resize(m); ep.resize(m);
    vector<int> vals;
    for (int i = 0; i < m; i++) {
        scanf("%d %d %d %d", &ea[i], &eb[i], &el[i], &ep[i]);
        vals.push_back(el[i]); vals.push_back(ep[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    int lo = 0, hi = (int)vals.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (feasible(vals[mid])) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    if (ans == -1) { printf("NIE\n"); return 0; }

    vector<int> orient;
    feasible(vals[ans], true, &orient);

    // directed adjacency for Hierholzer
    vector<vector<pair<int,int>>> gadj(n + 1);
    for (int i = 0; i < m; i++) {
        if (orient[i] == 1) gadj[ea[i]].push_back({eb[i], i});
        else gadj[eb[i]].push_back({ea[i], i});
    }
    vector<int> edgePtr(n + 1, 0);
    vector<int> st, circuit;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        while (edgePtr[u] < (int)gadj[u].size()) {
            auto e = gadj[u][edgePtr[u]++];
            st.push_back(e.first);
            u = e.first;
        }
        circuit.push_back(st.back());
        st.pop_back();
    }
    // circuit vertices reversed; recover edge sequence
    vector<int> edges;
    for (int i = (int)circuit.size() - 1; i > 0; i--) {
        int u = circuit[i], v = circuit[i - 1];
        // find edge id from u to v
        for (auto& e : gadj[u]) if (e.first == v) { edges.push_back(e.second + 1); break; }
    }
    printf("%d\n", vals[ans]);
    for (int i = 0; i < (int)edges.size(); i++)
        printf("%d%c", edges[i], i + 1 == (int)edges.size() ? '\n' : ' ');
    return 0;
}
// Time: O((n+m) log V + m), Memory: O(n+m)
