#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int nxt;
    unsigned long long w;
};

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    vector<int> head(n + 1, -1);
    vector<Edge> edges;
    edges.reserve(2 * m);

    for (int i = 0; i < m; ++i) {
        int u, v;
        unsigned long long w;
        scanf("%d %d %llu", &u, &v, &w);

        edges.push_back({v, head[u], w});
        head[u] = (int)edges.size() - 1;

        edges.push_back({u, head[v], w});
        head[v] = (int)edges.size() - 1;
    }

    vector<unsigned long long> dist(n + 1, 0);
    vector<char> visited(n + 1, 0);
    unsigned long long basis[64] = {};

    vector<int> st;
    st.reserve(n);
    visited[1] = 1;
    st.push_back(1);

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        for (int e = head[u]; e != -1; e = edges[e].nxt) {
            int v = edges[e].to;
            unsigned long long w = edges[e].w;

            if (!visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] ^ w;
                st.push_back(v);
            } else {
                unsigned long long x = dist[u] ^ dist[v] ^ w;
                for (int b = 63; b >= 0 && x; --b) {
                    if (((x >> b) & 1ULL) == 0) continue;
                    if (basis[b] == 0) {
                        basis[b] = x;
                        break;
                    }
                    x ^= basis[b];
                }
            }
        }
    }

    unsigned long long ans = dist[n];
    for (int b = 63; b >= 0; --b) {
        if (basis[b] != 0 && (ans ^ basis[b]) > ans) {
            ans ^= basis[b];
        }
    }

    printf("%llu\n", ans);
    return 0;
}
