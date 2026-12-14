#include <bits/stdc++.h>
using namespace std;

int n, m;
int LOG;
vector<int> par;
vector<int> sz;
vector<vector<pair<int,int>>> joined;

int idx(int k, int x) { return k * n + x; }

int find(int k, int x) {
    int i = idx(k, x);
    while (par[i] != i) { par[i] = par[par[i]]; i = par[i]; }
    return i;
}

bool unite(int k, int x, int y) {
    int rx = find(k, x), ry = find(k, y);
    if (rx == ry) return false;
    if (sz[rx] < sz[ry]) swap(rx, ry);
    par[ry] = rx;
    sz[rx] += sz[ry];
    joined[k].push_back({x, y});
    return true;
}

int main() {
    scanf("%d %d", &n, &m);
    LOG = 0;
    while ((1 << LOG) <= n) LOG++;
    LOG++;
    par.resize((LOG + 1) * n + 5);
    sz.resize((LOG + 1) * n + 5, 1);
    joined.resize(LOG + 1);
    for (int k = 0; k <= LOG; k++)
        for (int i = 1; i <= n; i++) par[idx(k, i)] = idx(k, i);
    for (int q = 0; q < m; q++) {
        int a, b, l; scanf("%d %d %d", &a, &b, &l);
        int k = 0;
        while ((1 << (k + 1)) <= l) k++;
        unite(k, a, b);
        unite(k, a + l - (1 << k), b + l - (1 << k));
    }
    for (int k = LOG; k >= 1; k--) {
        int h = 1 << (k - 1);
        for (auto pr : joined[k]) {
            int x = pr.first, y = pr.second;
            unite(k - 1, x, y);
            unite(k - 1, x + h, y + h);
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; i++)
        if (find(0, i) == idx(0, i)) ans++;
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log n alpha(n)), Memory: O(n log n)
