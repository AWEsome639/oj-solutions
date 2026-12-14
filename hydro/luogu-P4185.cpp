#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

struct Query {
    int k, v, id;
};

struct DSU {
    vector<int> parent;
    vector<int> sz;

    explicit DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        for (int i = 1; i <= n; ++i) {
            parent[i] = i;
        }
    }

    int find(int x) {
        int root = x;
        while (parent[root] != root) {
            root = parent[root];
        }
        while (parent[x] != x) {
            int next = parent[x];
            parent[x] = root;
            x = next;
        }
        return root;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }

    int componentSize(int x) {
        return sz[find(x)];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<Edge> edges(n - 1);
    for (int i = 0; i < n - 1; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    vector<Query> queries(q);
    for (int i = 0; i < q; ++i) {
        cin >> queries[i].k >> queries[i].v;
        queries[i].id = i;
    }

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.w > b.w;
    });

    sort(queries.begin(), queries.end(), [](const Query &a, const Query &b) {
        return a.k > b.k;
    });

    DSU dsu(n);
    vector<int> answer(q);
    int edgeIndex = 0;

    for (const Query &query : queries) {
        while (edgeIndex < n - 1 && edges[edgeIndex].w >= query.k) {
            dsu.unite(edges[edgeIndex].u, edges[edgeIndex].v);
            ++edgeIndex;
        }
        answer[query.id] = dsu.componentSize(query.v) - 1;
    }

    for (int i = 0; i < q; ++i) {
        cout << answer[i] << '\n';
    }

    return 0;
}
