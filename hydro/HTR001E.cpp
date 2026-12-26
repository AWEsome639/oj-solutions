#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = 10000000000000LL; // 1e13

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int W = n + 1;
    vector<ll> a((size_t)W * W, INF);
    for (int i = 0; i < m; i++) {
        int u, v; ll h;
        scanf("%d %d %lld", &u, &v, &h);
        if (u == v) continue;
        if (u >= 1 && u <= n && v >= 1 && v <= n) {
            ll& cell = a[(size_t)u * W + v];
            if (h < cell) cell = h;
        }
    }
    vector<ll> u(n + 1, 0), vv(n + 1, 0), minv(n + 1);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    vector<char> used(n + 1, 0);
    bool possible = true;
    for (int i = 1; i <= n && possible; i++) {
        p[0] = i;
        int j0 = 0;
        for (int j = 1; j <= n; j++) { minv[j] = INF; used[j] = 0; }
        used[0] = 0;
        do {
            used[j0] = 1;
            int i0 = p[j0];
            ll delta = INF;
            int j1 = 0;
            const ll* row = &a[(size_t)i0 * W];
            for (int j = 1; j <= n; j++) {
                if (!used[j]) {
                    ll cur = row[j] - u[i0] - vv[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
            }
            if (delta >= 5000000000000LL) { possible = false; break; }
            for (int j = 0; j <= n; j++) {
                if (used[j]) { u[p[j]] += delta; vv[j] -= delta; }
                else if (j > 0) minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        if (!possible) break;
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }
    if (!possible) { printf("Impossible!\n"); return 0; }
    vector<int> match(n + 1, 0);
    ll total = 0;
    for (int j = 1; j <= n; j++) {
        int i = p[j];
        if (i == 0 || a[(size_t)i * W + j] >= INF / 2) { possible = false; break; }
        match[i] = j;
        total += a[(size_t)i * W + j];
    }
    if (!possible) { printf("Impossible!\n"); return 0; }
    printf("%lld\n", total);
    vector<char> vis(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (vis[i]) continue;
        int cur = i;
        string line;
        do {
            vis[cur] = 1;
            if (!line.empty()) line.push_back(' ');
            line += to_string(cur);
            cur = match[cur];
        } while (cur != i && !vis[cur]);
        if (cur != i) { // safety, should not happen
            printf("Impossible!\n"); return 0;
        }
        fputs(line.c_str(), stdout);
        fputc('\n', stdout);
    }
    return 0;
}
