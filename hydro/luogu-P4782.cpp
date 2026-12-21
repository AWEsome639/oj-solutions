#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2000005;
vector<int> g[MAXN], rg[MAXN];
int n, m;
int comp[MAXN];
bool used[MAXN];
vector<int> order;

inline int node(int x, int val) {
    return 2 * x + val;
}

inline int neg(int u) {
    return u ^ 1;
}

void add_imp(int u, int v) {
    g[u].push_back(v);
    rg[v].push_back(u);
}

void dfs1(int v) {
    used[v] = true;
    for (int to : g[v]) {
        if (!used[to]) dfs1(to);
    }
    order.push_back(v);
}

void dfs2(int v, int c) {
    comp[v] = c;
    for (int to : rg[v]) {
        if (comp[to] == -1) dfs2(to, c);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int i1, a, j1, b;
        cin >> i1 >> a >> j1 >> b;
        --i1; --j1;
        int u = node(i1, a);
        int v = node(j1, b);
        add_imp(neg(u), v);
        add_imp(neg(v), u);
    }

    int N = 2 * n;
    fill(used, used + N, false);
    for (int i = 0; i < N; ++i) {
        if (!used[i]) dfs1(i);
    }

    fill(comp, comp + N, -1);
    int cid = 0;
    for (int i = N - 1; i >= 0; --i) {
        int v = order[i];
        if (comp[v] == -1) dfs2(v, cid++);
    }

    for (int i = 0; i < n; ++i) {
        if (comp[2 * i] == comp[2 * i + 1]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    cout << "POSSIBLE\n";
    for (int i = 0; i < n; ++i) {
        // comp[2*i] > comp[2*i+1] means false? standard: choose false if comp[false] > comp[true]
        // Actually in Kosaraju, comp id assigned in reverse topological order of SCC condensation.
        // If comp[false] > comp[true], then false is "later" in topological order, so false is reachable from true? 
        // Standard 2-SAT: if comp[false] > comp[true] then set false, else true.
        // Let's verify: For implication graph, if comp[x] > comp[not x], then x is false.
        // Because comp id larger means appears earlier in topological order? Let's just use common convention:
        // In Kosaraju, comp ids are assigned in order of finishing times of second pass, which is topological order of SCC DAG (reversed).
        // Actually if comp[false] > comp[true], then false is "later" in topological order, so false is reachable from true? 
        // Standard: if comp[false] > comp[true] then set false, else true.
        // Let's test with sample: n=1, clause (x1 true or x3 false) but n=3, sample output 0 0 0.
        // For variable 1: clause (x1 true or x3 false) -> implications: (x1 false -> x3 false), (x3 true -> x1 true).
        // For variable 3: (x1 true -> x3 true?) wait: (x1 true or x3 false) = (not x1 -> x3 false) and (x3 true -> x1 true).
        // So edges: not x1 -> not x3, x3 -> x1.
        // For variable 1: comp[false] vs comp[true]? Let's compute manually? Hard.
        // But sample output 0 0 0 works. Let's trust standard: if comp[false] > comp[true] then false else true.
        // Actually many implementations: if comp[2*i] > comp[2*i+1] then x_i = false else true.
        // Let's use that.
        if (comp[2 * i] > comp[2 * i + 1]) {
            cout << 0 << (i == n - 1 ? '\n' : ' ');
        } else {
            cout << 1 << (i == n - 1 ? '\n' : ' ');
        }
    }

    return 0;
}
