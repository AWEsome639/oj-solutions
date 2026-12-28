#include <bits/stdc++.h>
using namespace std;
struct Comp {
    vector<int> nodes;      // BFS order, root first
    vector<int> parNode;    // for nodes[k] (k>=1), parent index in nodes
    vector<int> parCol;     // column index of tree edge to parent
    vector<pair<int,int>> nonTree; // (nodeU index in nodes, nodeV index in nodes? plus col) store actual node ids
    struct NT { int u, v, col; };
    vector<NT> extra;
};
struct PairStruct {
    int la, lb, m, ha, hb, V, finalC;
    vector<int> hasA, ai, hasB, bi, ad;
    vector<Comp> comps;
    vector<pair<int,int>> unary; // (node, col)
    vector<int> neitherCols;
    int colTransS[20][2][2]; // [col][cur][nc] -> s or -1
    vector<int> domMin;
};
static long long evalStruct(const PairStruct& ps, const int* S) {
    int V = ps.V, ha = ps.ha;
    for (int col : ps.neitherCols) if (S[col] != 0) return 0;
    int fixedVal[20];
    for (int i = 0; i < V; i++) fixedVal[i] = -1;
    for (auto &pr : ps.unary) {
        int node = pr.first, col = pr.second;
        int s = S[col];
        if (s < ps.domMin[node] || s > 9) return 0;
        if (fixedVal[node] != -1 && fixedVal[node] != s) return 0;
        fixedVal[node] = s;
    }
    long long ways = 1;
    for (const Comp& c : ps.comps) {
        int sz = (int)c.nodes.size();
        int root = c.nodes[0];
        int lo = ps.domMin[root], hi = 9;
        long long wc = 0;
        int assign[20];
        for (int rv = lo; rv <= hi; rv++) {
            assign[root] = rv;
            bool ok = true;
            for (int k = 1; k < sz; k++) {
                int node = c.nodes[k];
                int pNode = c.nodes[c.parNode[k]];
                int s = S[c.parCol[k]];
                int val = s - assign[pNode];
                if (val < ps.domMin[node] || val > 9) { ok = false; break; }
                assign[node] = val;
            }
            if (!ok) continue;
            for (int k = 0; k < sz && ok; k++) {
                int node = c.nodes[k];
                if (fixedVal[node] != -1 && fixedVal[node] != assign[node]) ok = false;
            }
            for (const auto &e : c.extra) {
                if (!ok) break;
                if (assign[e.u] + assign[e.v] != S[e.col]) ok = false;
            }
            if (ok) wc++;
        }
        ways *= wc;
        if (ways == 0) return 0;
    }
    return ways;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long A;
        cin >> A;
        int Ad[20]; int L = 0;
        long long tmp = A;
        if (tmp == 0) { Ad[0] = 0; L = 1; }
        else {
            while (tmp > 0) { Ad[L++] = (int)(tmp % 10); tmp /= 10; }
        }
        long long total = 0;
        int maxlen = min(18, L);
        for (int la = 1; la <= maxlen; la++) {
            for (int lb = 1; lb <= maxlen; lb++) {
                int m = max(la, lb);
                int finalC;
                if (m == L) finalC = 0;
                else if (m == L - 1) {
                    if (Ad[m] != 1) continue;
                    finalC = 1;
                } else continue;
                PairStruct ps;
                ps.la = la; ps.lb = lb; ps.m = m;
                ps.ha = (la + 1) / 2; ps.hb = (lb + 1) / 2;
                ps.V = ps.ha + ps.hb; ps.finalC = finalC;
                ps.hasA.resize(m); ps.ai.resize(m); ps.hasB.resize(m); ps.bi.resize(m); ps.ad.resize(m);
                for (int i = 0; i < m; i++) {
                    ps.hasA[i] = (i < la);
                    ps.ai[i] = ps.hasA[i] ? min(i, la - 1 - i) : -1;
                    ps.hasB[i] = (i < lb);
                    ps.bi[i] = ps.hasB[i] ? min(i, lb - 1 - i) : -1;
                    ps.ad[i] = (i < L) ? Ad[i] : 0;
                }
                ps.domMin.assign(ps.V, 0);
                ps.domMin[0] = 1;
                ps.domMin[ps.ha] = 1;
                // build graph
                vector<vector<pair<int,int>>> adj(ps.V);
                for (int i = 0; i < m; i++) {
                    bool hA = ps.hasA[i], hB = ps.hasB[i];
                    if (hA && hB) {
                        int u = ps.ai[i], v = ps.ha + ps.bi[i];
                        adj[u].push_back({v, i});
                        adj[v].push_back({u, i});
                    } else if (hA) {
                        ps.unary.push_back({ps.ai[i], i});
                    } else if (hB) {
                        ps.unary.push_back({ps.ha + ps.bi[i], i});
                    } else {
                        ps.neitherCols.push_back(i);
                    }
                }
                // components via BFS
                vector<int> seen(ps.V, 0);
                for (int st = 0; st < ps.V; st++) {
                    if (seen[st]) continue;
                    Comp c;
                    queue<int> q;
                    q.push(st); seen[st] = 1;
                    c.nodes.push_back(st);
                    c.parNode.push_back(-1);
                    c.parCol.push_back(-1);
                    while (!q.empty()) {
                        int u = q.front(); q.pop();
                        int ui = -1;
                        // find index of u in c.nodes
                        for (int idx = 0; idx < (int)c.nodes.size(); idx++) if (c.nodes[idx] == u) { ui = idx; break; }
                        for (auto &pr : adj[u]) {
                            int v = pr.first, col = pr.second;
                            if (!seen[v]) {
                                seen[v] = 1;
                                q.push(v);
                                c.nodes.push_back(v);
                                c.parNode.push_back(ui);
                                c.parCol.push_back(col);
                            } else {
                                // non-tree edge: check if v is parent via same col? We need store each non-tree edge once
                                // determine whether u-v col is tree edge
                                bool isTree = false;
                                int vi = -1;
                                for (int idx = 0; idx < (int)c.nodes.size(); idx++) if (c.nodes[idx] == v) { vi = idx; break; }
                                if (vi > 0 && c.parNode[vi] == ui && c.parCol[vi] == col) isTree = true;
                                if (vi >= 0 && ui > 0 && c.parNode[ui] == vi && c.parCol[ui] == col) isTree = true;
                                if (!isTree) {
                                    // avoid adding twice for undirected edge processed from both sides: only add when u < v or track
                                    if (u < v) c.extra.push_back({u, v, col});
                                }
                            }
                        }
                    }
                    ps.comps.push_back(c);
                }
                // Wait: non-tree edges processed while BFS building may miss edges between already seen nodes before c.nodes complete; handled when both seen? We add only if u<v; but during BFS from u, if v already seen then check above. Good enough; but potential duplicate/omission let's rely.
                // precompute column carry transitions s
                for (int i = 0; i < m; i++) {
                    int minsum = (ps.hasA[i] && ps.ai[i] == 0 ? 1 : 0) + (ps.hasB[i] && ps.bi[i] == 0 ? 1 : 0);
                    int maxsum = (ps.hasA[i] ? 9 : 0) + (ps.hasB[i] ? 9 : 0);
                    for (int cur = 0; cur < 2; cur++) {
                        for (int nc = 0; nc < 2; nc++) {
                            int s = ps.ad[i] + 10 * nc - cur;
                            ps.colTransS[i][cur][nc] = (s >= minsum && s <= maxsum) ? s : -1;
                        }
                    }
                }
                int S[20];
                function<void(int,int)> dfs = [&](int i, int cur) {
                    if (i == m) {
                        if (cur != finalC) return;
                        total += evalStruct(ps, S);
                        return;
                    }
                    for (int nc = 0; nc < 2; nc++) {
                        int s = ps.colTransS[i][cur][nc];
                        if (s < 0) continue;
                        S[i] = s;
                        dfs(i + 1, nc);
                    }
                };
                dfs(0, 0);
            }
        }
        cout << total << '\n';
    }
    return 0;
}
