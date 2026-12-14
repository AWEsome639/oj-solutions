#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // First rooting at 1 to compute subtree sizes and locate centroid
    vector<int> parent(n + 1, 0), sz(n + 1, 0), order;
    order.reserve(n);
    vector<int> stk;
    stk.push_back(1);
    parent[1] = -1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            stk.push_back(v);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        for (int v : adj[u]) if (v != parent[u]) sz[u] += sz[v];
    }

    int lim = n / 2;
    int centroid = 1;
    int best = n + 1;
    for (int u = 1; u <= n; ++u) {
        int mx = n - sz[u];
        for (int v : adj[u]) if (v != parent[u]) mx = max(mx, sz[v]);
        if (mx < best) { best = mx; centroid = u; }
    }

    // Re-root at centroid
    vector<int> par(n + 1, 0), branch(n + 1, 0), sz2(n + 1, 0), ord2;
    ord2.reserve(n);
    queue<int> q;
    q.push(centroid);
    par[centroid] = -1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ord2.push_back(u);
        for (int v : adj[u]) {
            if (v == par[u]) continue;
            par[v] = u;
            branch[v] = (u == centroid ? v : branch[u]);
            q.push(v);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = ord2[i];
        sz2[u] = 1;
        for (int v : adj[u]) if (v != par[u]) sz2[u] += sz2[v];
    }

    // Centroid direct child subtrees, sorted descending by size
    vector<int> A;
    vector<int> branchNode;
    for (int v : adj[centroid]) {
        A.push_back(sz2[v]);
        branchNode.push_back(v);
    }
    int d = A.size();
    vector<int> idx(d);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int x, int y) { return A[x] > A[y]; });

    vector<long long> Pre(d + 1, 0);
    vector<int> sortedSize(d), posOfBranch(n + 1, -1);
    for (int k = 0; k < d; ++k) {
        int b = idx[k];
        sortedSize[k] = A[b];
        Pre[k + 1] = Pre[k] + sortedSize[k];
        posOfBranch[branchNode[b]] = k;
    }

    auto topSum = [&](int k, int excl) -> long long {
        if (k == 0) return 0;
        if (excl >= k) return Pre[k];
        return Pre[k + 1] - sortedSize[excl];
    };

    vector<int> ans(n + 1, 0);
    for (int x = 1; x <= n; ++x) {
        if (x == centroid) { ans[x] = 0; continue; }
        long long P = n - sz2[x];
        if (P <= lim) { ans[x] = 0; continue; }
        long long rem = P - lim;
        int excl = posOfBranch[branch[x]];
        int lo = 0, hi = d - 1, res = d - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (topSum(mid, excl) >= rem) { res = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        ans[x] = res;
    }

    for (int i = 1; i <= n; ++i) cout << ans[i] << '\n';
    return 0;
}
// Time: O(n log n), Memory: O(n)
