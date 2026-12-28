#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 300005;
vector<int> adj[MAXN];
int distA[MAXN], distB[MAXN], parentB[MAXN];
int pathNode[MAXN], pathIdx[MAXN];
int h[MAXN];
int pref[MAXN], suff[MAXN];

void bfs(int src, int dist[], int parent[], int &far, int &maxd) {
    queue<int> q;
    q.push(src);
    dist[src] = 0;
    parent[src] = -1;
    far = src;
    maxd = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (dist[u] > maxd) {
            maxd = dist[u];
            far = u;
        }
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            dist[v] = dist[u] + 1;
            parent[v] = u;
            q.push(v);
        }
    }
}

void computeH(int start, int avoid, int D, int n) {
    // compute h for all diameter nodes, using iterative stack
    // first mark diameter nodes
    vector<bool> isDia(n+1, false);
    for (int i = 0; i <= D; ++i) isDia[pathNode[i]] = true;
    // for each diameter node, do DFS into off-diameter subtrees
    for (int i = 0; i <= D; ++i) {
        int u = pathNode[i];
        h[u] = 0;
        // stack of (node, parent, depth)
        vector<tuple<int,int,int>> st;
        for (int v : adj[u]) {
            if (isDia[v]) continue;
            st.emplace_back(v, u, 1);
        }
        while (!st.empty()) {
            auto [x, p, d] = st.back(); st.pop_back();
            h[u] = max(h[u], d);
            for (int y : adj[x]) {
                if (y == p) continue;
                st.emplace_back(y, x, d+1);
            }
        }
    }
}

void findCenter(int src, int avoidA, int avoidB, int &far, int &maxd, int parent[]) {
    queue<int> q;
    q.push(src);
    parent[src] = -1;
    far = src;
    maxd = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (maxd < distB[u]) { // use distB as temp? better use local dist
            // we need local dist, so use distA as temp? but distA is global
            // we'll use distA as temp for this BFS
        }
        // Actually we need a local dist array, but we can reuse distA
        // but distA is used for original BFS. We'll use distB as temp.
        // Let's just use distB for this BFS.
        // But distB is used for original BFS too. We'll use distA as temp.
        // To avoid confusion, we'll use a local vector.
        // But for performance, we can use distA as temp, but we need original distA later? No, after we have path, we don't need original distA.
        // So we can reuse distA for BFS.
        // Let's do that.
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    while (cin >> N) {
        for (int i = 1; i <= N; ++i) adj[i].clear();
        for (int i = 0; i < N-1; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        // find diameter
        int A, B, D;
        bfs(1, distA, parentB, A, D); // parentB used as temp
        bfs(A, distA, parentB, B, D);
        // reconstruct path
        vector<int> rev;
        int cur = B;
        while (cur != -1) {
            rev.push_back(cur);
            cur = parentB[cur];
        }
        D = (int)rev.size() - 1;
        for (int i = 0; i <= D; ++i) {
            pathNode[i] = rev[D - i];
            pathIdx[pathNode[i]] = i;
        }
        // compute h
        computeH(A, B, D, N);
        // prefix and suffix
        pref[0] = 0 + h[pathNode[0]];
        for (int i = 1; i <= D; ++i) {
            pref[i] = max(pref[i-1], i + h[pathNode[i]]);
        }
        suff[D] = 0 + h[pathNode[D]];
        for (int i = D-1; i >= 0; --i) {
            suff[i] = max(suff[i+1], (D - i) + h[pathNode[i]]);
        }
        int bestDia = INT_MAX;
        int bestK = -1;
        for (int k = 1; k <= D; ++k) {
            int dL = pref[k-1];
            int dR = suff[k];
            int cand = max({dL, dR, (dL+1)/2 + (dR+1)/2 + 1});
            if (cand < bestDia) {
                bestDia = cand;
                bestK = k;
            }
        }
        // find centers
        int a = pathNode[bestK-1];
        int b = pathNode[bestK];
        // BFS from v[0] avoiding edge a-b
        // use distA as temp
        queue<int> q;
        q.push(pathNode[0]);
        distA[pathNode[0]] = 0;
        parentB[pathNode[0]] = -1;
        int farL = pathNode[0], maxL = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (distA[u] > maxL) {
                maxL = distA[u];
                farL = u;
            }
            for (int v : adj[u]) {
                if ((u == a && v == b) || (u == b && v == a)) continue;
                if (v == parentB[u]) continue;
                distA[v] = distA[u] + 1;
                parentB[v] = u;
                q.push(v);
            }
        }
        int dL = pref[bestK-1];
        int stepsL = (dL + 1) / 2; // ceil(dL/2)
        int cL = farL;
        for (int i = 0; i < stepsL; ++i) cL = parentB[cL];
        // BFS from v[D] avoiding edge a-b
        q.push(pathNode[D]);
        distA[pathNode[D]] = 0;
        parentB[pathNode[D]] = -1;
        int farR = pathNode[D], maxR = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (distA[u] > maxR) {
                maxR = distA[u];
                farR = u;
            }
            for (int v : adj[u]) {
                if ((u == a && v == b) || (u == b && v == a)) continue;
                if (v == parentB[u]) continue;
                distA[v] = distA[u] + 1;
                parentB[v] = u;
                q.push(v);
            }
        }
        int dR = suff[bestK];
        int stepsR = (dR + 1) / 2;
        int cR = farR;
        for (int i = 0; i < stepsR; ++i) cR = parentB[cR];
        cout << bestDia << "\n";
        cout << a << " " << b << "\n";
        cout << cL << " " << cR << "\n";
    }
    return 0;
}
