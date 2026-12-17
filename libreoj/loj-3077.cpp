#include <bits/stdc++.h>
using namespace std;

// ---------- fast input ----------
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (!ilen) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c <= ' ' && c != -1) c = gc();
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int n, m;
vector<vector<int>> g;
vector<char> seenLen;
bool found = false;

// ---------- Johnson's elementary-circuit enumeration on one block ----------
struct Johnson {
    int V;
    vector<vector<int>> adj;
    vector<char> blocked;
    vector<vector<int>> B;
    vector<int> path;
    vector<int> usedB;
    vector<int> blockedList;

    void unblock(int u) {
        blocked[u] = 0;
        for (size_t i = 0; i < B[u].size(); ++i) {
            int w = B[u][i];
            if (blocked[w]) unblock(w);
        }
        B[u].clear();
    }

    // returns true iff some elementary circuit through v (back to s) exists
    bool circuit(int v, int s) {
        bool f = false;
        blocked[v] = 1;
        blockedList.push_back(v);
        path.push_back(v);
        const vector<int>& a = adj[v];
        for (size_t idx = 0; idx < a.size(); ++idx) {
            int w = a[idx];
            if (w < s) continue;
            if (w == s) {
                int sz = (int)path.size();
                if (sz >= 3) {
                    // An undirected cycle is generated in both orientations;
                    // keep only the orientation whose first vertex < last vertex.
                    int first = path[1], last = path[sz - 1];
                    if (first < last) {
                        if (seenLen[sz]) { found = true; return false; }
                        seenLen[sz] = 1;
                    }
                }
                f = true;
            } else if (!blocked[w]) {
                bool sub = circuit(w, s);
                if (found) return false;
                if (sub) f = true;
            }
        }
        if (f) {
            unblock(v);
        } else {
            for (size_t idx = 0; idx < a.size(); ++idx) {
                int w = a[idx];
                if (w >= s) {
                    if (B[w].empty()) usedB.push_back(w);
                    B[w].push_back(v);
                }
            }
        }
        path.pop_back();
        return f;
    }

    void run() {
        blocked.assign(V, 0);
        B.assign(V, vector<int>());
        path.reserve(V);
        usedB.reserve(V);
        blockedList.reserve(V);
        for (int s = 0; s < V && !found; ++s) {
            circuit(s, s);
            for (size_t i = 0; i < usedB.size(); ++i) B[usedB[i]].clear();
            usedB.clear();
            for (size_t i = 0; i < blockedList.size(); ++i) blocked[blockedList[i]] = 0;
            blockedList.clear();
            path.clear();
        }
    }
};

// ---------- Tarjan vertex-biconnected decomposition ----------
vector<int> dfn, low;
int timer_ = 0;
vector<pair<int, int>> estack;
vector<int> localId;

void processBlock(const vector<pair<int, int>>& block) {
    int E = (int)block.size();
    if (E == 1) return;
    vector<int> verts;
    for (size_t i = 0; i < block.size(); ++i) {
        int u = block[i].first, v = block[i].second;
        if (localId[u] == -1) { localId[u] = (int)verts.size(); verts.push_back(u); }
        if (localId[v] == -1) { localId[v] = (int)verts.size(); verts.push_back(v); }
    }
    int V = (int)verts.size();
    if (E == V) {
        // A 2-connected simple graph with E == V is a single chordless cycle.
        if (seenLen[V]) found = true;
        else seenLen[V] = 1;
    } else {
        int rank = E - V + 1;
        if (rank > V - 2) {
            // rank distinct fundamental cycles all have lengths in [3, V]:
            // pigeonhole gives two equal lengths.
            found = true;
        } else {
            Johnson J;
            J.V = V;
            J.adj.assign(V, vector<int>());
            for (size_t i = 0; i < block.size(); ++i) {
                int a = localId[block[i].first], b = localId[block[i].second];
                J.adj[a].push_back(b);
                J.adj[b].push_back(a);
            }
            J.run();
        }
    }
    for (size_t i = 0; i < verts.size(); ++i) localId[verts[i]] = -1;
}

void tarjan(int u, int parent) {
    dfn[u] = low[u] = ++timer_;
    for (size_t i = 0; i < g[u].size(); ++i) {
        int v = g[u][i];
        if (v == parent) continue; // simple graph: only one edge to parent
        if (!dfn[v]) {
            estack.push_back(make_pair(u, v));
            tarjan(v, u);
            if (found) return;
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                vector<pair<int, int>> block;
                while (true) {
                    pair<int, int> e = estack.back();
                    estack.pop_back();
                    block.push_back(e);
                    if (e.first == u && e.second == v) break;
                }
                processBlock(block);
                if (found) return;
            }
        } else if (dfn[v] < dfn[u]) {
            estack.push_back(make_pair(u, v));
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    n = readInt();
    m = readInt();
    if (n <= 0) return 0;
    vector<int> deg(n + 1, 0);
    vector<pair<int, int>> edges;
    edges.reserve(m > 0 ? m : 0);
    for (int i = 0; i < m; ++i) {
        int u = readInt(), v = readInt();
        edges.push_back(make_pair(u, v));
        ++deg[u]; ++deg[v];
    }
    g.assign(n + 1, vector<int>());
    for (int i = 1; i <= n; ++i) g[i].reserve(deg[i]);
    for (int i = 0; i < m; ++i) {
        int u = edges[i].first, v = edges[i].second;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<pair<int, int>>().swap(edges);

    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);
    localId.assign(n + 1, -1);
    seenLen.assign(n + 1, 0);
    estack.reserve(m > 0 ? m : 0);

    for (int i = 1; i <= n && !found; ++i) {
        if (!dfn[i]) {
            tarjan(i, 0);
            estack.clear();
        }
    }

    printf("%s\n", found ? "Yes" : "No");
    return 0;
}
// Time: O(n + m) for decomposition + output-sensitive Johnson O((V+E)(C+1)),
// where C <= n-1 cycles are examined before a duplicate length is forced.
// Memory: O(n + m).
