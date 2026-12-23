#include <bits/stdc++.h>
using namespace std;
struct Edge { int u, v, e; };
int parent_[100005], rnk[100005];
int findp(int x) { while (parent_[x] != x) { parent_[x] = parent_[parent_[x]]; x = parent_[x]; } return x; }
bool unite(int a, int b) {
    a = findp(a); b = findp(b);
    if (a == b) return false;
    if (rnk[a] < rnk[b]) swap(a, b);
    parent_[b] = a;
    if (rnk[a] == rnk[b]) ++rnk[a];
    return true;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<Edge> edges;
        edges.reserve(m);
        for (int i = 0; i < m; ++i) {
            int a, b;
            unsigned long long c;
            scanf("%d %d %llu", &a, &b, &c);
            int e = __builtin_ctzll(c);
            edges.push_back({a - 1, b - 1, e});
        }
        sort(edges.begin(), edges.end(), [](const Edge &x, const Edge &y) { return x.e < y.e; });
        for (int i = 0; i < n; ++i) { parent_[i] = i; rnk[i] = 0; }
        long long S = 0;
        int used = 0;
        for (const auto &ed : edges) {
            if (unite(ed.u, ed.v)) {
                S += ed.e;
                if (++used == n - 1) break;
            }
        }
        printf("%lld\n", S + 1);
    }
    return 0;
}
