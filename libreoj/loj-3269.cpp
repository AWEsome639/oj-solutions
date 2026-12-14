#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<string> g(N + 1);
    for (int r = 1; r <= N; ++r) {
        string s;
        cin >> s;
        g[r] = " " + s;
    }

    vector<vector<int>> hid(N + 1, vector<int>(M + 1, -1));
    vector<vector<int>> vid(N + 1, vector<int>(M + 1, -1));
    vector<pair<int,int>> hStart, vStart;

    for (int r = 1; r <= N; ++r) {
        int c = 1;
        while (c <= M) {
            if (g[r][c] == '0') {
                int id = (int)hStart.size();
                hStart.push_back({r, c - 1});
                int j = c;
                while (j <= M && g[r][j] == '0') { hid[r][j] = id; ++j; }
                c = j;
            } else ++c;
        }
    }
    for (int c = 1; c <= M; ++c) {
        int r = 1;
        while (r <= N) {
            if (g[r][c] == '0') {
                int id = (int)vStart.size();
                vStart.push_back({r - 1, c});
                int j = r;
                while (j <= N && g[j][c] == '0') { vid[j][c] = id; ++j; }
                r = j;
            } else ++r;
        }
    }

    int H = (int)hStart.size(), V = (int)vStart.size();
    vector<vector<int>> adj(H);
    for (int r = 1; r <= N; ++r)
        for (int c = 1; c <= M; ++c)
            if (g[r][c] == '0')
                adj[hid[r][c]].push_back(vid[r][c]);
    for (int i = 0; i < H; ++i) {
        sort(adj[i].begin(), adj[i].end());
        adj[i].erase(unique(adj[i].begin(), adj[i].end()), adj[i].end());
    }

    vector<int> matchL(H, -1), matchR(V, -1), dist(H);
    auto bfs = [&]() -> bool {
        queue<int> q;
        for (int i = 0; i < H; ++i) {
            if (matchL[i] == -1) { dist[i] = 0; q.push(i); }
            else dist[i] = -1;
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                int mu = matchR[v];
                if (mu == -1) found = true;
                else if (dist[mu] == -1) { dist[mu] = dist[u] + 1; q.push(mu); }
            }
        }
        return found;
    };
    function<bool(int)> dfs = [&](int u) -> bool {
        for (int v : adj[u]) {
            int mu = matchR[v];
            if (mu == -1 || (dist[mu] == dist[u] + 1 && dfs(mu))) {
                matchL[u] = v; matchR[v] = u; return true;
            }
        }
        dist[u] = -1;
        return false;
    };
    while (bfs()) {
        for (int i = 0; i < H; ++i)
            if (matchL[i] == -1) dfs(i);
    }

    // min vertex cover: Z reachable from unmatched left via alternating paths
    vector<bool> visL(H, false), visR(V, false);
    queue<int> q;
    for (int i = 0; i < H; ++i)
        if (matchL[i] == -1) { visL[i] = true; q.push(i); }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (matchL[u] != v && !visR[v]) {
                visR[v] = true;
                int mu = matchR[v];
                if (mu != -1 && !visL[mu]) { visL[mu] = true; q.push(mu); }
            }
        }
    }

    vector<pair<int,int>> outH, outV;
    for (int i = 0; i < H; ++i)
        if (!visL[i]) outH.push_back(hStart[i]);
    for (int v = 0; v < V; ++v)
        if (visR[v]) outV.push_back(vStart[v]);

    cout << outH.size() + outV.size() << '\n';
    for (size_t i = 0; i < outH.size(); ++i) cout << outH[i].first << ' ' << outH[i].second << " DESNO\n";
    for (size_t i = 0; i < outV.size(); ++i) cout << outV[i].first << ' ' << outV[i].second << " DOLJE\n";
    return 0;
}
// Time: O(H V sqrt(H+V)), Memory: O(H V)
