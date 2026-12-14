// luogu-P4819  [Zhongshan 2010] Kill game  (Hydro: luogu-P4819)
// Standard input, standard output, C++14, ASCII only.
//
// Model
// -----
// A query on a civilian reveals the identity of everybody that civilian knows.
// Once a person is known to be a civilian, asking him costs nothing, so knowing
// a set S of civilians resolves exactly reach(S) = the vertices reachable from S
// in the "x knows y" digraph.  A query on the killer is fatal.  While the police
// is still alive every answer is deterministic, so an optimal strategy is just a
// fixed query set S.  For such S the police survives for killer k iff
//      k is not in S, and ( k in reach(S) or V \ reach(S) == {k} ),
// because when only one person stays unresolved he must be the killer.
//
// Derivation
// ----------
// Condense SCCs.  One known civilian resolves his whole SCC, and no outside
// vertex can enter a source SCC, therefore every source SCC needs at least one
// queried member, and querying one member of every source SCC resolves all
// vertices (every SCC is reachable from some source of the DAG).  So k is at
// least #sources and #sources queries suffice.
//
// At most one query can be saved: leave a source SCC of size 1 (vertex v)
// unqueried and query all other sources.  Then, if v is still unresolved, every
// other identity is known, hence v is the killer; leaving two persons unknown
// would never identify the killer.  Saving the query is valid iff v does not
// also "guard" some vertex: formally iff every successor component C of v is
// reachable from another source too.
//
// The local test "indeg(C) >= 2" is exact.  (=>) If C has no predecessor except
// v, only v reaches C.  (<=) Suppose all successors of v have indeg >= 2 but
// some vertex is reachable only from v; take a successor C of v that is
// reachable only from v and minimal in topological order.  C has a predecessor
// D != v; D is reachable only from v (otherwise C is reachable from another
// source); the path from v to D starts at a successor C' of v with
// topo(C') < topo(D) < topo(C), contradicting the choice of C.  Hence no such
// vertex exists.  Note v itself counts in indeg(C), which is why the threshold
// is 2 and not 1.
//
// Result: k = #sources - (one removable singleton source ? 1 : 0); answer is
// (n - k) / n printed with 6 decimals.
//
// Complexity: O(n + m) aside from sorting the component edges, O(m log m).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    vector<int> eu(m), ev(m);
    vector<int> fdeg(n, 0), rdeg(n, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        --a; --b;
        eu[i] = a; ev[i] = b;
        ++fdeg[a]; ++rdeg[b];
    }

    // CSR adjacency for the graph and for its reverse.
    vector<int> fstart(n + 1, 0), rstart(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        fstart[i + 1] = fstart[i] + fdeg[i];
        rstart[i + 1] = rstart[i] + rdeg[i];
    }
    vector<int> fadj(m), radj(m);
    vector<int> fp(fstart.begin(), fstart.end() - 1);
    vector<int> rp(rstart.begin(), rstart.end() - 1);
    for (int i = 0; i < m; ++i) {
        fadj[fp[eu[i]]++] = ev[i];
        radj[rp[ev[i]]++] = eu[i];
    }

    // Kosaraju pass 1: iterative DFS finishing order (no recursion, n up to 1e5).
    vector<char> vis(n, 0);
    vector<int> it(n, 0), st, order;
    order.reserve(n);
    for (int s = 0; s < n; ++s) {
        if (vis[s]) continue;
        vis[s] = 1;
        st.push_back(s);
        while (!st.empty()) {
            int v = st.back();
            if (it[v] < fdeg[v]) {
                int u = fadj[fstart[v] + it[v]++];
                if (!vis[u]) { vis[u] = 1; st.push_back(u); }
            } else {
                order.push_back(v);
                st.pop_back();
            }
        }
    }

    // Kosaraju pass 2 on the reverse graph: component ids in topological order.
    vector<int> comp(n, -1), csize;
    int cc = 0;
    vector<int> st2;
    for (int idx = n - 1; idx >= 0; --idx) {
        int s = order[idx];
        if (comp[s] >= 0) continue;
        int cnt = 0;
        comp[s] = cc;
        st2.push_back(s);
        while (!st2.empty()) {
            int v = st2.back();
            st2.pop_back();
            ++cnt;
            for (int j = rstart[v]; j < rstart[v + 1]; ++j) {
                int u = radj[j];
                if (comp[u] < 0) { comp[u] = cc; st2.push_back(u); }
            }
        }
        csize.push_back(cnt);
        ++cc;
    }

    // Distinct component-level edges.
    vector<long long> pairs;
    pairs.reserve(m);
    for (int i = 0; i < m; ++i) {
        int a = comp[eu[i]], b = comp[ev[i]];
        if (a != b) pairs.push_back((long long)a * cc + b);
    }
    sort(pairs.begin(), pairs.end());
    pairs.erase(unique(pairs.begin(), pairs.end()), pairs.end());

    vector<int> indeg(cc, 0), odeg(cc, 0);
    for (size_t i = 0; i < pairs.size(); ++i) {
        int a = (int)(pairs[i] / cc), b = (int)(pairs[i] % cc);
        ++odeg[a]; ++indeg[b];
    }
    vector<int> ostart(cc + 1, 0);
    for (int c = 0; c < cc; ++c) ostart[c + 1] = ostart[c] + odeg[c];
    vector<int> oadj(pairs.size());
    vector<int> op(ostart.begin(), ostart.end() - 1);
    for (size_t i = 0; i < pairs.size(); ++i) {
        int a = (int)(pairs[i] / cc), b = (int)(pairs[i] % cc);
        oadj[op[a]++] = b;
    }

    int sources = 0;
    vector<char> isSrc(cc, 0);
    for (int c = 0; c < cc; ++c) {
        if (indeg[c] == 0) { ++sources; isSrc[c] = 1; }
    }

    // Can one singleton source be left unqueried?
    bool save = false;
    for (int c = 0; c < cc && !save; ++c) {
        if (!isSrc[c] || csize[c] != 1) continue;
        bool ok = true;
        for (int j = ostart[c]; j < ostart[c + 1]; ++j) {
            if (indeg[oadj[j]] < 2) { ok = false; break; }
        }
        if (ok) save = true;
    }

    int k = sources - (save ? 1 : 0);
    printf("%.6f\n", (double)(n - k) / (double)n);
    return 0;
}
