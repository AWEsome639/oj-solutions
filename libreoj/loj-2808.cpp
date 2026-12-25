#include <bits/stdc++.h>
using namespace std;
static long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }
struct Edge { int num, den, u, v; };
struct Change { int child, root, oldSize, oldMax; };
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    int V = N * N;
    vector<int> h(V), v(V);
    for (int i = 0; i < V; i++) scanf("%d", &h[i]);
    for (int i = 0; i < V; i++) scanf("%d", &v[i]);
    vector<int> parent(V), sz(V, 1);
    for (int i = 0; i < V; i++) parent[i] = i;
    vector<Change> st;
    int curMax = 1;
    auto find = [&](int x) { while (parent[x] != x) x = parent[x]; return x; };
    auto unite = [&](int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        st.push_back({b, a, sz[a], curMax});
        parent[b] = a;
        sz[a] += sz[b];
        if (sz[a] > curMax) curMax = sz[a];
    };
    auto rollback = [&](size_t cp) {
        while (st.size() > cp) {
            Change c = st.back(); st.pop_back();
            parent[c.child] = c.child;
            sz[c.root] = c.oldSize;
            curMax = c.oldMax;
        }
    };
    vector<Edge> edges;
    edges.reserve((size_t)2 * N * (N - 1));
    auto handle = [&](int u, int w) {
        if (h[u] == h[w] && v[u] == v[w]) { unite(u, w); return; }
        long long dh = (long long)h[w] - h[u];
        long long dv = (long long)v[u] - v[w];
        if (dv == 0) return; // different constant heights, never equal
        // t = dh / dv >= 0
        long long num = dh, den = dv;
        if (den < 0) { num = -num; den = -den; }
        if (num < 0) return; // equality only in the past
        long long g = gcdll(num, den);
        num /= g; den /= g;
        edges.push_back({(int)num, (int)den, u, w});
    };
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) {
        int id = i * N + j;
        if (i + 1 < N) handle(id, (i + 1) * N + j);
        if (j + 1 < N) handle(id, i * N + j + 1);
    }
    st.clear();
    int ans = curMax;
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return (long long)a.num * b.den < (long long)b.num * a.den;
    });
    size_t i = 0;
    while (i < edges.size()) {
        size_t j = i;
        while (j < edges.size() && (long long)edges[j].num * edges[i].den == (long long)edges[i].num * edges[j].den) {
            unite(edges[j].u, edges[j].v);
            j++;
        }
        if (curMax > ans) ans = curMax;
        rollback(0);
        i = j;
    }
    printf("%d\n", ans);
    return 0;
}
