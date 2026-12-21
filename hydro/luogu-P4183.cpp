#include <bits/stdc++.h>
using namespace std;

struct PathEntry {
    int c;
    int sub;
    int dist;
};

int n;
vector<vector<int>> g;
vector<int> f;

vector<int> parentRoot, depthNode, tin, tout, orderRoot;
vector<vector<int>> byDepth;
vector<vector<int>> depthDiff;
int maxDepth;

vector<int> removedNode, parTmp, subSize;
vector<vector<PathEntry>> cdPath;
vector<vector<int>> cntAt;
vector<vector<int>> subVecs;

void computeNearestLeaf() {
    f.assign(n + 1, -1);
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if ((int)g[i].size() == 1) {
            f[i] = 0;
            q.push(i);
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) {
            if (f[v] == -1) {
                f[v] = f[u] + 1;
                q.push(v);
            }
        }
    }
}

void buildRootedTree() {
    parentRoot.assign(n + 1, 0);
    depthNode.assign(n + 1, 0);
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    orderRoot.clear();
    orderRoot.reserve(n);

    vector<int> st;
    st.push_back(1);
    parentRoot[1] = 0;
    depthNode[1] = 0;
    maxDepth = 0;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        tin[u] = (int)orderRoot.size();
        orderRoot.push_back(u);
        if (depthNode[u] > maxDepth) maxDepth = depthNode[u];
        for (int v : g[u]) {
            if (v == parentRoot[u]) continue;
            parentRoot[v] = u;
            depthNode[v] = depthNode[u] + 1;
            st.push_back(v);
        }
    }

    vector<int> szRoot(n + 1, 1);
    for (int i = (int)orderRoot.size() - 1; i >= 0; --i) {
        int u = orderRoot[i];
        for (int v : g[u]) {
            if (parentRoot[v] == u) szRoot[u] += szRoot[v];
        }
        tout[u] = tin[u] + szRoot[u] - 1;
    }

    byDepth.assign(maxDepth + 1, vector<int>());
    for (int u : orderRoot) byDepth[depthNode[u]].push_back(u);

    depthDiff.assign(maxDepth + 1, vector<int>());
    for (int d = 0; d <= maxDepth; ++d) {
        depthDiff[d].assign(byDepth[d].size() + 1, 0);
    }
}

void addSubtreeDepth(int c, int targetDepth, int delta) {
    if (targetDepth < 0 || targetDepth > maxDepth) return;
    if (targetDepth < depthNode[c]) return;

    vector<int>& vec = byDepth[targetDepth];
    int l = (int)(lower_bound(vec.begin(), vec.end(), tin[c],
        [&](int node, int val) { return tin[node] < val; }) - vec.begin());
    int r = (int)(upper_bound(vec.begin(), vec.end(), tout[c],
        [&](int val, int node) { return val < tin[node]; }) - vec.begin()) - 1;

    if (l <= r) {
        depthDiff[targetDepth][l] += delta;
        depthDiff[targetDepth][r + 1] -= delta;
    }
}

void decompose(int start) {
    vector<int> ord;
    ord.push_back(start);
    parTmp[start] = 0;

    for (int i = 0; i < (int)ord.size(); ++i) {
        int u = ord[i];
        for (int v : g[u]) {
            if (v == parTmp[u] || removedNode[v]) continue;
            parTmp[v] = u;
            ord.push_back(v);
        }
    }

    for (int i = (int)ord.size() - 1; i >= 0; --i) {
        int u = ord[i];
        subSize[u] = 1;
        for (int v : g[u]) {
            if (!removedNode[v] && parTmp[v] == u) subSize[u] += subSize[v];
        }
    }

    int total = (int)ord.size();
    int c = ord[0];
    for (int u : ord) {
        int mx = total - subSize[u];
        for (int v : g[u]) {
            if (!removedNode[v] && parTmp[v] == u) {
                if (subSize[v] > mx) mx = subSize[v];
            }
        }
        if (mx * 2 <= total) {
            c = u;
            break;
        }
    }

    int overallMax = 0;
    for (int nb : g[c]) {
        if (removedNode[nb]) continue;

        int sid = (int)subVecs.size();
        subVecs.push_back(vector<int>());
        int maxd = 0;

        vector<int> stNode, stPar, stDist;
        stNode.push_back(nb);
        stPar.push_back(c);
        stDist.push_back(1);

        while (!stNode.empty()) {
            int u = stNode.back();
            stNode.pop_back();
            int p = stPar.back();
            stPar.pop_back();
            int d = stDist.back();
            stDist.pop_back();

            cdPath[u].push_back(PathEntry{c, sid, d});
            if (d > maxd) maxd = d;

            for (int w : g[u]) {
                if (w == p || removedNode[w]) continue;
                stNode.push_back(w);
                stPar.push_back(u);
                stDist.push_back(d + 1);
            }
        }

        subVecs[sid].assign(maxd + 1, 0);
        if (maxd > overallMax) overallMax = maxd;
    }

    cdPath[c].push_back(PathEntry{c, -1, 0});
    cntAt[c].assign(overallMax + 1, 0);

    removedNode[c] = 1;
    for (int v : g[c]) {
        if (!removedNode[v]) decompose(v);
    }
}

void buildCentroidDecomposition() {
    removedNode.assign(n + 1, 0);
    parTmp.assign(n + 1, 0);
    subSize.assign(n + 1, 0);
    cdPath.assign(n + 1, vector<PathEntry>());
    cntAt.assign(n + 1, vector<int>());
    subVecs.clear();
    subVecs.reserve(n);
    decompose(1);
}

void addGlobal(int u, int k, int delta) {
    if (k < 0) return;
    for (const PathEntry& e : cdPath[u]) {
        int rem = k - e.dist;
        if (rem < 0) continue;
        if (rem < (int)cntAt[e.c].size()) cntAt[e.c][rem] += delta;
        if (e.sub != -1 && rem < (int)subVecs[e.sub].size()) {
            subVecs[e.sub][rem] += delta;
        }
    }
}

int queryGlobal(int x) {
    int res = 0;
    for (const PathEntry& e : cdPath[x]) {
        int d = e.dist;
        if (d < (int)cntAt[e.c].size()) res += cntAt[e.c][d];
        if (e.sub != -1 && d < (int)subVecs[e.sub].size()) {
            res -= subVecs[e.sub][d];
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    g.assign(n + 1, vector<int>());
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    computeNearestLeaf();
    buildRootedTree();
    buildCentroidDecomposition();

    for (int c = 2; c <= n; ++c) {
        int p = parentRoot[c];
        if (p == 0) continue;

        // Direction parent -> child.
        if (f[c] <= f[p]) {
            int base = f[p] - 1;
            if (base >= 0) {
                addGlobal(p, base, 1);
                addSubtreeDepth(c, depthNode[p] + base, -1);
            }
            if (f[c] == f[p] - 1) {
                int k = base - 1;
                if (k >= 0) {
                    addGlobal(p, k, 1);
                    addSubtreeDepth(c, depthNode[p] + k, -1);
                }
            }
        }

        // Direction child -> parent.
        if (f[p] <= f[c]) {
            int base = f[c] - 1;
            if (base >= 0) addSubtreeDepth(c, depthNode[c] + base, 1);
            if (f[p] == f[c] - 1) {
                int k = base - 1;
                if (k >= 0) addSubtreeDepth(c, depthNode[c] + k, 1);
            }
        }
    }

    vector<int> subAdd(n + 1, 0);
    for (int d = 0; d <= maxDepth; ++d) {
        int cur = 0;
        for (int i = 0; i < (int)byDepth[d].size(); ++i) {
            cur += depthDiff[d][i];
            subAdd[byDepth[d][i]] += cur;
        }
    }

    vector<int> ans(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int leafBonus = ((int)g[i].size() == 1 ? 1 : 0);
        ans[i] = leafBonus + subAdd[i] + queryGlobal(i);
    }

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << '\n';
    }
    return 0;
}
