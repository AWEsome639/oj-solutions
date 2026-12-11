// BZOJ 4337 [BJOI2015] Tree Isomorphism  (Hydro pid bzoj-P4337)
// Task: M trees are given by parent arrays (parent 0 = the encoding root).
//       The trees are compared as UNROOTED trees (see sample: the path encoded
//       as 0 1 2 3 is isomorphic to the path encoded as 0 1 1 2).
//       For every tree print the smallest 1-based index of an isomorphic tree.
//
// Idea (AHU canonical form + tree center):
//   * The center of a tree (one vertex, or one edge / two vertices) is an
//     isomorphism invariant; take the center by peeling leaves level by level.
//   * Root the tree at each center vertex and build the AHU string
//         form(u) = "(" + concat(sorted(form(children of u))) + ")"
//     which is a complete invariant of a ROOTED tree.
//   * 1 center  -> key = "1#" + form(center).
//     2 centers -> key = "2#" + sorted pair of the two rooted forms; a tree
//     with two centers has no distinguished root, so the pair is the invariant.
//   * Equal keys <=> isomorphic unrooted trees; keep the first index per key.
//
// Complexity: O(N^2 log N) worst case per tree (string building / sorting),
//   with N,M <= 50 this is tiny.

#include <cstdio>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

static vector<int> treeCenters(int n, const vector<vector<int> > &adj) {
    vector<int> deg(n + 1, 0);
    vector<int> leaves;
    for (int i = 1; i <= n; ++i) {
        deg[i] = (int)adj[i].size();
        if (deg[i] <= 1) leaves.push_back(i);
    }
    int rem = n;
    while (rem > 2) {
        rem -= (int)leaves.size();
        vector<int> nxt;
        for (size_t k = 0; k < leaves.size(); ++k) {
            int u = leaves[k];
            deg[u] = 0;                       // u is removed
            for (size_t j = 0; j < adj[u].size(); ++j) {
                int v = adj[u][j];
                if (deg[v] > 0 && --deg[v] == 1) nxt.push_back(v);
            }
        }
        leaves.swap(nxt);
    }
    return leaves;                            // one or two center vertices
}

static string rootedForm(int n, const vector<vector<int> > &adj, int r) {
    vector<int> par(n + 1, -1);
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(r);
    par[r] = 0;
    while (!st.empty()) {                     // iterative DFS, no recursion
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (v != par[u]) {
                par[v] = u;
                st.push_back(v);
            }
        }
    }
    vector<string> form(n + 1);
    for (int idx = n - 1; idx >= 0; --idx) {  // reverse preorder = children first
        int u = order[idx];
        vector<string> parts;
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (par[v] == u) parts.push_back(form[v]);
        }
        sort(parts.begin(), parts.end());     // children are interchangeable
        string s;
        s.push_back('(');
        for (size_t k = 0; k < parts.size(); ++k) s += parts[k];
        s.push_back(')');
        form[u] = s;
    }
    return form[r];
}

int main() {
    int M;
    if (scanf("%d", &M) != 1) return 0;

    vector<string> key(M);
    for (int t = 0; t < M; ++t) {
        int n;
        scanf("%d", &n);
        vector<int> par(n + 1, 0);
        vector<vector<int> > adj(n + 1);
        for (int i = 1; i <= n; ++i) scanf("%d", &par[i]);
        for (int i = 1; i <= n; ++i) {
            if (par[i] != 0) {                // parent array -> undirected edges
                adj[i].push_back(par[i]);
                adj[par[i]].push_back(i);
            }
        }
        vector<int> c = treeCenters(n, adj);
        string k;
        if (c.size() == 1) {
            k = "1#";
            k += rootedForm(n, adj, c[0]);
        } else {
            string a = rootedForm(n, adj, c[0]);
            string b = rootedForm(n, adj, c[1]);
            if (b < a) swap(a, b);
            k = "2#";
            k += a;
            k += "|";
            k += b;
        }
        key[t] = k;
    }

    map<string, int> first;
    for (int i = 0; i < M; ++i) {
        map<string, int>::iterator it = first.find(key[i]);
        if (it == first.end()) {
            first[key[i]] = i + 1;
            printf("%d\n", i + 1);
        } else {
            printf("%d\n", it->second);
        }
    }
    return 0;
}
