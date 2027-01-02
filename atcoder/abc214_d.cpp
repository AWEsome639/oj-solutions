#include <bits/stdc++.h>
using namespace std;

static vector<int> par, sz;

int findr(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    int N;
    if (scanf("%d", &N) != 2 - 1) return 0;
    vector<array<int, 3>> e(N - 1);
    for (int i = 0; i < N - 1; i++) scanf("%d %d %d", &e[i][0], &e[i][1], &e[i][2]);
    sort(e.begin(), e.end(), [](const array<int, 3> &x, const array<int, 3> &y) {
        return x[2] < y[2];
    });
    par.resize(N + 1); sz.assign(N + 1, 1);
    for (int i = 1; i <= N; i++) par[i] = i;
    long long ans = 0;
    for (int i = 0; i < N - 1; i++) {
        int u = findr(e[i][0]), v = findr(e[i][1]), w = e[i][2];
        ans += (long long)w * sz[u] * sz[v];
        if (sz[u] < sz[v]) swap(u, v);
        par[v] = u; sz[u] += sz[v];
    }
    printf("%lld\n", ans);
    return 0;
}
