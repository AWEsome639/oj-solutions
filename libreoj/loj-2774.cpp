#include <bits/stdc++.h>
using namespace std;
const int NEG = -1e9;

int N;
vector<int> nxt;
vector<vector<pair<int,int>>> adj;
vector<char> inCycle;
vector<int> f0, f1;

void dfs(int u, int parent) {
    int base = 0;
    vector<pair<int,int>> ch;
    for (auto e : adj[u]) {
        int v = e.first, w = e.second;
        if (v == parent) continue;
        if (inCycle[u] && inCycle[v]) continue;
        dfs(v, u);
        ch.push_back({v, w});
        base += max(f0[v], f1[v]);
    }
    f0[u] = base;
    int best = NEG;
    for (auto e : ch) {
        int v = e.first, w = e.second;
        int cand = w + f0[v] + (base - max(f0[v], f1[v]));
        best = max(best, cand);
    }
    f1[u] = best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    unordered_map<string,int> id;
    vector<string> A(N+1), B(N+1);
    nxt.assign(N+1, 0);
    auto getId = [&](const string& s) {
        if (id.count(s)) return id[s];
        int z = (int)id.size() + 1;
        id[s] = z;
        return z;
    };
    for (int i = 1; i <= N; ++i) {
        cin >> A[i] >> B[i];
        int u = getId(A[i]), v = getId(B[i]);
        nxt[u] = v;
    }
    if (N % 2 == 1) { cout << -1 << "\n"; return 0; }

    vector<int> indeg(N+1, 0);
    for (int u = 1; u <= N; ++u) indeg[nxt[u]]++;
    queue<int> q;
    for (int u = 1; u <= N; ++u) if (indeg[u] == 0) q.push(u);
    inCycle.assign(N+1, 1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        inCycle[u] = 0;
        if (--indeg[nxt[u]] == 0) q.push(nxt[u]);
    }

    adj.assign(N+1, {});
    for (int u = 1; u <= N; ++u) {
        int v = nxt[u];
        if (v == u) continue;
        int w = (nxt[u] == v) + (nxt[v] == u);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    f0.assign(N+1, 0);
    f1.assign(N+1, 0);
    vector<char> vis(N+1, 0);
    long long kept = 0;

    for (int c = 1; c <= N; ++c) {
        if (!inCycle[c] || vis[c]) continue;
        vector<int> cyc;
        int u = c;
        while (!vis[u]) {
            vis[u] = 1;
            cyc.push_back(u);
            u = nxt[u];
        }
        int L = cyc.size();
        for (int x : cyc) dfs(x, -1);

        vector<int> w(L);
        for (int i = 0; i < L; ++i) {
            int x = cyc[i], y = cyc[(i+1)%L];
            w[i] = (nxt[x]==y) + (nxt[y]==x);
        }

        auto lin = [&](int lo, int hi) -> int {
            int A = 0, B = NEG;
            for (int i = lo; i <= hi; ++i) {
                int cur = max(f0[cyc[i]], f1[cyc[i]]) + A;
                int mL = NEG;
                if (i > lo) mL = B + w[i-1] + f0[cyc[i]];
                int nA = max(cur, mL);
                int nB = f0[cyc[i]] + A;
                A = nA; B = nB;
            }
            return A;
        };

        int best;
        if (L == 1) {
            best = max(f0[cyc[0]], f1[cyc[0]]);
        } else {
            best = lin(0, L-1);
            int val = w[L-1] + f0[cyc[0]] + f0[cyc[L-1]];
            if (L == 2) {
                best = max(best, val);
            } else {
                best = max(best, val + lin(1, L-2));
            }
        }
        kept += best;
    }
    cout << N - kept << "\n";
    return 0;
}
// Time: O(N), Memory: O(N)
