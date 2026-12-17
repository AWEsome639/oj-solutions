#include <bits/stdc++.h>
using namespace std;

struct VecHash {
    size_t operator()(const vector<int>& v) const {
        size_t h = 1469598103934665603ULL;
        for (size_t i = 0; i < v.size(); i++) {
            h ^= (unsigned int)v[i] + 0x9e3779b9U + (h << 6) + (h >> 2);
        }
        return h;
    }
};

int N, M;
vector<vector<int> > adj;
vector<int> degv;

bool verify(const vector<char>& L, int x0) {
    if (degv[x0] != 2) return false;
    int p = adj[x0][0], q = adj[x0][1];
    if (L[p] || L[q] || p == q) return false;
    for (int x = 1; x <= N; x++) if (L[x]) {
        if (degv[x] != 2) return false;
        for (size_t j = 0; j < adj[x].size(); j++)
            if (L[adj[x][j]]) return false;
    }
    // BFS components of G - L from p and q
    vector<int> comp(N + 1, -1), par(N + 1, 0);
    vector<int> ordA, ordB;
    {
        queue<int> qu; qu.push(p); comp[p] = 0;
        while (!qu.empty()) {
            int u = qu.front(); qu.pop();
            ordA.push_back(u);
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j];
                if (L[v]) continue;
                if (comp[v] == -1) { comp[v] = 0; par[v] = u; qu.push(v); }
            }
        }
    }
    if (comp[q] == 0) return false;
    {
        queue<int> qu; qu.push(q); comp[q] = 1;
        while (!qu.empty()) {
            int u = qu.front(); qu.pop();
            ordB.push_back(u);
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j];
                if (L[v]) continue;
                if (comp[v] == -1) { comp[v] = 1; par[v] = u; qu.push(v); }
                else if (comp[v] == 0) return false;
            }
        }
    }
    for (int v = 1; v <= N; v++) if (!L[v] && comp[v] == -1) return false;
    // every leaf candidate connects one vertex in each component
    for (int x = 1; x <= N; x++) if (L[x]) {
        int a = adj[x][0], b = adj[x][1];
        if (L[a] || L[b]) return false;
        if (comp[a] == comp[b]) return false;
    }
    // both components must be trees
    for (int c = 0; c < 2; c++) {
        long long vc = 0, ec2 = 0;
        for (int v = 1; v <= N; v++) if (comp[v] == c) {
            vc++;
            for (size_t j = 0; j < adj[v].size(); j++)
                if (comp[adj[v][j]] == c) ec2++;
        }
        if (vc == 0 || ec2 / 2 != vc - 1) return false;
    }
    // exact canonical ids of rooted trees, with unique tags for attached leaves
    unordered_map<vector<int>, int, VecHash> mp;
    mp.reserve((size_t)(ordA.size() + ordB.size()) * 2 + 10);
    int nextId = 1;
    vector<int> id(N + 1, 0);
    // process A
    for (int idx = (int)ordA.size() - 1; idx >= 0; idx--) {
        int u = ordA[idx];
        vector<int> tags;
        tags.reserve(adj[u].size());
        for (size_t j = 0; j < adj[u].size(); j++) {
            int v = adj[u][j];
            if (L[v]) tags.push_back(-v);
            else if (v != par[u]) tags.push_back(id[v]);
        }
        sort(tags.begin(), tags.end());
        auto it = mp.find(tags);
        if (it == mp.end()) { mp[tags] = nextId; id[u] = nextId++; }
        else id[u] = it->second;
    }
    int idA = id[p];
    for (int idx = (int)ordB.size() - 1; idx >= 0; idx--) {
        int u = ordB[idx];
        vector<int> tags;
        tags.reserve(adj[u].size());
        for (size_t j = 0; j < adj[u].size(); j++) {
            int v = adj[u][j];
            if (L[v]) tags.push_back(-v);
            else if (v != par[u]) tags.push_back(id[v]);
        }
        sort(tags.begin(), tags.end());
        auto it = mp.find(tags);
        if (it == mp.end()) { mp[tags] = nextId; id[u] = nextId++; }
        else id[u] = it->second;
    }
    int idB = id[q];
    return idA == idB;
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    adj.assign(N + 1, vector<int>());
    degv.assign(N + 1, 0);
    for (int i = 0; i < M; i++) {
        int u, v; scanf("%d %d", &u, &v);
        adj[u].push_back(v); adj[v].push_back(u);
        degv[u]++; degv[v]++;
    }
    // connectivity
    {
        vector<char> vis(N + 1, 0);
        queue<int> qu; qu.push(1); vis[1] = 1; int cnt = 1;
        while (!qu.empty()) {
            int u = qu.front(); qu.pop();
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j];
                if (!vis[v]) { vis[v] = 1; cnt++; qu.push(v); }
            }
        }
        if (cnt != N) { printf("NO\n"); return 0; }
    }
    int tc = 0, r1 = -1, r2 = -1;
    bool allDeg2 = true;
    for (int i = 1; i <= N; i++) {
        if (degv[i] != 2) allDeg2 = false;
        if (degv[i] == 1) { tc++; if (r1 == -1) r1 = i; else r2 = i; }
    }
    if (allDeg2) {
        printf((M == N && N % 2 == 0) ? "YES\n" : "NO\n");
        return 0;
    }
    if (tc != 0 && tc != 2) { printf("NO\n"); return 0; }

    if (tc == 2) {
        vector<int> d1(N + 1, -1), d2(N + 1, -1);
        for (int s = 0; s < 2; s++) {
            vector<int>& d = (s == 0 ? d1 : d2);
            int src = (s == 0 ? r1 : r2);
            queue<int> qu; qu.push(src); d[src] = 0;
            while (!qu.empty()) {
                int u = qu.front(); qu.pop();
                for (size_t j = 0; j < adj[u].size(); j++) {
                    int v = adj[u][j];
                    if (d[v] == -1) { d[v] = d[u] + 1; qu.push(v); }
                }
            }
        }
        vector<char> L(N + 1, 0);
        int x0 = -1;
        for (int v = 1; v <= N; v++) if (d1[v] == d2[v]) { L[v] = 1; if (x0 == -1) x0 = v; }
        if (x0 == -1) { printf("NO\n"); return 0; }
        printf(verify(L, x0) ? "YES\n" : "NO\n");
        return 0;
    }

    // tc == 0: find a merged leaf as middle of an odd degree-2 chain
    // whose endpoints pair repeats.
    vector<char> vis2(N + 1, 0);
    map<pair<int,int>, int> seen;
    int cand = -1;
    for (int b = 1; b <= N && cand == -1; b++) {
        if (degv[b] == 2) continue;
        for (size_t j = 0; j < adj[b].size() && cand == -1; j++) {
            int v = adj[b][j];
            if (degv[v] != 2 || vis2[v]) continue;
            vector<int> internal;
            int prev = b, cur = v;
            while (degv[cur] == 2) {
                vis2[cur] = 1;
                internal.push_back(cur);
                int nxt = (adj[cur][0] == prev ? adj[cur][1] : adj[cur][0]);
                prev = cur; cur = nxt;
            }
            int e = cur;
            int k = (int)internal.size();
            if (k % 2 == 1) {
                pair<int,int> key = min(b, e) < max(b, e) ? make_pair(min(b,e), max(b,e)) : make_pair(max(b,e), min(b,e));
                if (seen.count(key)) {
                    cand = internal[k / 2];
                } else seen[key] = internal[k / 2];
            }
        }
    }
    if (cand == -1) { printf("NO\n"); return 0; }
    // BFS from cand, merged leaves are vertices with >=2 neighbours one level closer
    vector<int> dist(N + 1, -1);
    {
        queue<int> qu; qu.push(cand); dist[cand] = 0;
        while (!qu.empty()) {
            int u = qu.front(); qu.pop();
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j];
                if (dist[v] == -1) { dist[v] = dist[u] + 1; qu.push(v); }
            }
        }
    }
    vector<char> L(N + 1, 0);
    L[cand] = 1;
    for (int v = 1; v <= N; v++) if (v != cand) {
        int cnt2 = 0;
        for (size_t j = 0; j < adj[v].size(); j++) {
            int u = adj[v][j];
            if (dist[u] == dist[v] - 1) cnt2++;
        }
        if (cnt2 >= 2) L[v] = 1;
    }
    printf(verify(L, cand) ? "YES\n" : "NO\n");
    return 0;
}
