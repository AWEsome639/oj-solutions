#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v, c; };
struct DEdge { int to, col, id; };

int n, m;
vector<Edge> edges;          // 1..m
vector<vector<pair<int,int> > > adjL; // (right vertex, edge id)
vector<int> matchL, matchR, distL;

bool hk_bfs() {
    queue<int> q;
    bool found = false;
    for (int u = 1; u <= n; u++) {
        if (matchL[u] == 0) { distL[u] = 0; q.push(u); }
        else distL[u] = -1;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (size_t k = 0; k < adjL[u].size(); k++) {
            int v = adjL[u][k].first;
            int w = matchR[v];
            if (w == 0) found = true;
            else if (distL[w] == -1) { distL[w] = distL[u] + 1; q.push(w); }
        }
    }
    return found;
}

bool hk_dfs(int u) {
    for (size_t k = 0; k < adjL[u].size(); k++) {
        int v = adjL[u][k].first;
        int w = matchR[v];
        if (w == 0 || (distL[w] == distL[u] + 1 && hk_dfs(w))) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
        }
    }
    distL[u] = -1;
    return false;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%d %d", &n, &m);
        edges.assign(m + 1, Edge());
        adjL.assign(n + 1, vector<pair<int,int> >());
        for (int i = 1; i <= m; i++) {
            int u, v, c;
            scanf("%d %d %d", &u, &v, &c);
            edges[i].u = u; edges[i].v = v - n; edges[i].c = c;
            adjL[u].push_back(make_pair(v - n, i));
        }
        matchL.assign(n + 1, 0);
        matchR.assign(n + 1, 0);
        distL.assign(n + 1, 0);
        int matched = 0;
        // Hopcroft-Karp
        while (true) {
            // BFS building layers; use a fresh queue-free implementation
            queue<int> q;
            bool found = false;
            for (int u = 1; u <= n; u++) {
                if (matchL[u] == 0) { distL[u] = 0; q.push(u); }
                else distL[u] = -1;
            }
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (size_t k = 0; k < adjL[u].size(); k++) {
                    int v = adjL[u][k].first;
                    int w = matchR[v];
                    if (w == 0) found = true;
                    else if (distL[w] == -1) { distL[w] = distL[u] + 1; q.push(w); }
                }
            }
            if (!found) break;
            int aug = 0;
            for (int u = 1; u <= n; u++) {
                if (matchL[u] == 0 && hk_dfs(u)) aug++;
            }
            if (aug == 0) break;
            matched += aug;
        }
        if (matched < n) { printf("-1\n"); continue; }

        vector<int> matchEdge(n + 1, 0);
        int blackParity = 0;
        for (int l = 1; l <= n; l++) {
            for (size_t k = 0; k < adjL[l].size(); k++) {
                if (adjL[l][k].first == matchL[l]) {
                    matchEdge[l] = adjL[l][k].second;
                    blackParity ^= edges[matchEdge[l]].c;
                    break;
                }
            }
        }
        if (blackParity % 2 == 0) {
            for (int l = 1; l <= n; l++) printf("%d%c", matchEdge[l], l == n ? '\n' : ' ');
            continue;
        }
        // Need an alternating cycle whose color xor is 1.
        // Build directed graph on 2n vertices: unmatched L->R, matched R->L.
        int V = 2 * n;
        vector<vector<DEdge> > D(V + 1), RD(V + 1);
        for (int i = 1; i <= m; i++) {
            int u = edges[i].u, v = edges[i].v + n, c = edges[i].c;
            int a, b;
            if (matchL[u] == edges[i].v) { a = v; b = u; } // matched: R -> L
            else { a = u; b = v; }                          // unmatched: L -> R
            D[a].push_back(DEdge{b, c, i});
            RD[b].push_back(DEdge{a, c, i});
        }
        // Kosaraju (iterative to be safe)
        vector<char> vis(V + 1, 0);
        vector<int> order;
        order.reserve(V);
        for (int s = 1; s <= V; s++) {
            if (vis[s]) continue;
            vector<pair<int,int> > st;
            st.push_back(make_pair(s, 0));
            vis[s] = 1;
            while (!st.empty()) {
                int u = st.back().first;
                int &idx = st.back().second;
                if (idx < (int)D[u].size()) {
                    int v = D[u][idx++].to;
                    if (!vis[v]) { vis[v] = 1; st.push_back(make_pair(v, 0)); }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }
        vector<int> comp(V + 1, -1);
        int cc = 0;
        for (int i = V - 1; i >= 0; i--) {
            int s = order[i];
            if (comp[s] != -1) continue;
            vector<int> st; st.push_back(s); comp[s] = cc;
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                for (size_t k = 0; k < RD[u].size(); k++) {
                    int v = RD[u][k].to;
                    if (comp[v] == -1) { comp[v] = cc; st.push_back(v); }
                }
            }
            cc++;
        }
        vector<vector<int> > members(cc);
        for (int v = 1; v <= V; v++) members[comp[v]].push_back(v);

        vector<char> inMatch(m + 1, 0);
        for (int l = 1; l <= n; l++) inMatch[matchEdge[l]] = 1;

        bool done = false;
        // product graph states: (node, parity), id = node*2 + parity
        int S = 2 * (V + 1);
        vector<int> par(S, -1), pedge(S, -1);
        vector<int> qstates;
        for (int cid = 0; cid < cc && !done; cid++) {
            if (members[cid].size() <= 1) continue;
            int r = members[cid][0];
            fill(par.begin(), par.end(), -1);
            qstates.clear();
            int start = r * 2 + 0;
            par[start] = start; // mark visited
            qstates.push_back(start);
            int target = -1;
            for (size_t qi = 0; qi < qstates.size() && target == -1; qi++) {
                int st = qstates[qi];
                int u = st >> 1, p = st & 1;
                for (size_t k = 0; k < D[u].size(); k++) {
                    int v = D[u][k].to;
                    if (comp[v] != cid) continue;
                    int np = p ^ D[u][k].col;
                    int ns = v * 2 + np;
                    if (par[ns] != -1) continue;
                    par[ns] = st;
                    pedge[ns] = D[u][k].id;
                    if (ns == r * 2 + 1) { target = ns; break; }
                    qstates.push_back(ns);
                }
            }
            if (target == -1) continue;
            // reconstruct closed walk
            vector<int> statePath, edgePath;
            int cur = target;
            while (cur != start) {
                statePath.push_back(cur);
                edgePath.push_back(pedge[cur]);
                cur = par[cur];
            }
            statePath.push_back(start);
            reverse(statePath.begin(), statePath.end());
            reverse(edgePath.begin(), edgePath.end());
            vector<int> vert; // vert[0..k]
            for (size_t i = 0; i < statePath.size(); i++) vert.push_back(statePath[i] >> 1);
            // reduce odd closed walk to a simple odd cycle
            while (true) {
                int len = (int)edgePath.size();
                vector<int> pref(len + 1, 0);
                for (int i = 0; i < len; i++) pref[i + 1] = pref[i] ^ edges[edgePath[i]].c;
                vector<int> last(V + 1, -1);
                int fi = -1, fj = -1;
                for (int i = 0; i <= len; i++) {
                    if (last[vert[i]] != -1) { fi = last[vert[i]]; fj = i; break; }
                    last[vert[i]] = i;
                }
                if (fi == -1 || (fi == 0 && fj == len)) break;
                if ((pref[fj] ^ pref[fi]) == 1) {
                    vector<int> nv, ne;
                    for (int i = fi; i <= fj; i++) nv.push_back(vert[i]);
                    for (int i = fi; i < fj; i++) ne.push_back(edgePath[i]);
                    vert.swap(nv); edgePath.swap(ne);
                } else {
                    vector<int> nv, ne;
                    for (int i = 0; i <= fi; i++) nv.push_back(vert[i]);
                    for (int i = fj + 1; i <= len; i++) nv.push_back(vert[i]);
                    for (int i = 0; i < fi; i++) ne.push_back(edgePath[i]);
                    for (int i = fj; i < len; i++) ne.push_back(edgePath[i]);
                    vert.swap(nv); edgePath.swap(ne);
                }
            }
            for (size_t i = 0; i < edgePath.size(); i++) inMatch[edgePath[i]] ^= 1;
            done = true;
        }
        if (!done) { printf("-1\n"); continue; }
        // gather new matching edges
        for (int l = 1; l <= n; l++) {
            int e = 0;
            for (size_t k = 0; k < adjL[l].size(); k++) {
                if (inMatch[adjL[l][k].second]) { e = adjL[l][k].second; break; }
            }
            matchEdge[l] = e;
        }
        for (int l = 1; l <= n; l++) printf("%d%c", matchEdge[l], l == n ? '\n' : ' ');
    }
    return 0;
}
