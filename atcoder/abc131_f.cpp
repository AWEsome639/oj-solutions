#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) { for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    const int LIM = 100000;
    DSU d(2 * LIM + 2);
    vector<pair<int,int>> pts(N);
    for (int i = 0; i < N; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        pts[i] = {x, y};
        d.unite(x, LIM + y);
    }
    vector<long long> nx(2 * LIM + 2, 0), ny(2 * LIM + 2, 0), ne(2 * LIM + 2, 0);
    for (int x = 1; x <= LIM; x++) {
        int r = d.find(x);
        nx[r]++;
    }
    for (int y = 1; y <= LIM; y++) {
        int r = d.find(LIM + y);
        ny[r]++;
    }
    for (auto& pr : pts) ne[d.find(pr.first)]++;
    long long ans = 0;
    for (int i = 0; i < (int)nx.size(); i++) {
        if (nx[i] > 0 || ny[i] > 0) ans += nx[i] * ny[i] - ne[i];
    }
    printf("%lld\n", ans);
    return 0;
}
