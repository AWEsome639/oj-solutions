#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, E;
    if (scanf("%d %d", &N, &E) != 2) return 0;
    vector<int> U(E + 1), V(E + 1);
    vector<vector<pair<int,int> > > adj(N + 1);
    vector<int> deg(N + 1, 0);
    for (int i = 1; i <= E; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        U[i] = u; V[i] = v;
        adj[u].push_back(make_pair(v, i));
        adj[v].push_back(make_pair(u, i));
        if (u == v) deg[u] += 2;
        else { deg[u]++; deg[v]++; }
    }
    vector<int> color(E + 1, 0);
    vector<unsigned char> vis(N + 1, 0);
    vector<int> curColor(N + 1, 0);
    vector<int> it(N + 1, 0);
    vector<int> st;

    // Iterative DFS parity painting.
    // Tree edge parent->child gets curColor[parent]; child flips colour.
    // A back edge from x to an already visited ancestor gets curColor[x].
    auto paint = [&](int start, int rootCur) {
        st.clear();
        vis[start] = 1;
        curColor[start] = rootCur;
        it[start] = 0;
        st.push_back(start);
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)adj[u].size()) {
                int v = adj[u][it[u]].first;
                int eid = adj[u][it[u]].second;
                it[u]++;
                if (color[eid] != 0) continue;
                if (!vis[v]) {
                    color[eid] = curColor[u];
                    vis[v] = 1;
                    curColor[v] = 3 - curColor[u];
                    it[v] = 0;
                    st.push_back(v);
                } else {
                    color[eid] = curColor[u];
                }
            } else {
                st.pop_back();
            }
        }
    };

    for (int u = 1; u <= N; u++) {
        if (vis[u]) continue;
        if (deg[u] == 1) {
            paint(u, 1);
        } else if (deg[u] > 2) {
            // Pin one incident edge to colour 1; paint the rest from its other endpoint.
            int eid = -1, v = -1;
            for (size_t k = 0; k < adj[u].size(); k++) {
                if (adj[u][k].first != u) { eid = adj[u][k].second; v = adj[u][k].first; break; }
            }
            if (eid == -1) { // only self-loops (not expected for valid simple input)
                if (!adj[u].empty()) { eid = adj[u][0].second; v = adj[u][0].first; }
            }
            if (eid == -1) continue;
            color[eid] = 1;
            paint(v, 2);
            if (!vis[u]) paint(u, 2);
        }
    }

    for (int u = 1; u <= N; u++) {
        if (vis[u] || deg[u] != 2) continue;
        int start = u, cur = u, lastEdge = -1, c = 1, len = 0;
        while (true) {
            vis[cur] = 1;
            int nxt = -1, eid = -1;
            for (size_t k = 0; k < adj[cur].size(); k++) {
                if (adj[cur][k].second != lastEdge) {
                    nxt = adj[cur][k].first;
                    eid = adj[cur][k].second;
                    break;
                }
            }
            if (eid == -1) break;
            color[eid] = c;
            c = 3 - c;
            len++;
            lastEdge = eid;
            cur = nxt;
            if (cur == start) break;
            if (len > E + 2) break;
        }
        if (len % 2 == 1) {
            printf("0\n");
            return 0;
        }
    }

    string out;
    out.reserve((size_t)E * 2 + 4);
    for (int i = 1; i <= E; i++) {
        char ch = (char)('0' + (color[i] ? color[i] : 1));
        out.push_back(ch);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
