#include <bits/stdc++.h>
using namespace std;

int popcountInt(int x) {
    int c = 0;
    while (x) {
        x &= x - 1;
        ++c;
    }
    return c;
}

int lowbitIndex(int x) {
    int i = 0;
    while ((x & 1) == 0) {
        x >>= 1;
        ++i;
    }
    return i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> adj(n, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        adj[a] |= 1 << b;
        adj[b] |= 1 << a;
    }

    if (n <= 1) {
        printf("0.000000\n");
        return 0;
    }

    int full = 1 << n;
    vector<int> pc(full, 0), low(full, 0), edgeCnt(full, 0);

    for (int mask = 1; mask < full; ++mask) {
        int lb = mask & -mask;
        low[mask] = lowbitIndex(lb);
        pc[mask] = pc[mask ^ lb] + 1;
    }

    for (int mask = 1; mask < full; ++mask) {
        int v = low[mask];
        int rest = mask ^ (1 << v);
        edgeCnt[mask] = edgeCnt[rest] + popcountInt(adj[v] & rest);
    }

    vector<vector<int>> bySize(n + 1);
    for (int mask = 1; mask < full; ++mask) {
        bySize[pc[mask]].push_back(mask);
    }

    vector<long double> c(full, 0.0L);
    vector<long double> pw(m + 1, 0.0L);

    auto connectedProb = [&](long double t) -> long double {
        long double q = 1.0L - t;
        pw[0] = 1.0L;
        for (int i = 1; i <= m; ++i) pw[i] = pw[i - 1] * q;

        fill(c.begin(), c.end(), 0.0L);

        for (int sz = 1; sz <= n; ++sz) {
            for (int mask : bySize[sz]) {
                if (sz == 1) {
                    c[mask] = 1.0L;
                    continue;
                }

                int v = low[mask];
                int withoutV = mask ^ (1 << v);
                long double res = 1.0L;

                int T = (withoutV - 1) & withoutV;
                while (true) {
                    int C = T | (1 << v);
                    int D = mask ^ C;
                    int cut = edgeCnt[mask] - edgeCnt[C] - edgeCnt[D];
                    res -= c[C] * pw[cut];

                    if (T == 0) break;
                    T = (T - 1) & withoutV;
                }

                c[mask] = res;
            }
        }

        return c[full - 1];
    };

    const int N = 32;
    vector<long double> x(N), w(N);
    long double pi = acosl(-1.0L);

    for (int i = 0; i < N; ++i) {
        long double z = cosl(pi * (i + 0.75L) / (N + 0.5L));
        long double z1;
        long double pp = 0.0L;

        do {
            long double p1 = 1.0L, p2 = 0.0L;
            for (int j = 0; j < N; ++j) {
                long double p3 = p2;
                p2 = p1;
                p1 = ((2.0L * j + 1.0L) * z * p2 - (long double)j * p3) / (j + 1.0L);
            }

            pp = (long double)N * (z * p1 - p2) / (z * z - 1.0L);
            z1 = z;
            z = z1 - p1 / pp;
        } while (fabsl(z - z1) > 1e-18L);

        x[i] = z;
        w[i] = 2.0L / ((1.0L - z * z) * pp * pp);
    }

    long double ans = 0.0L;
    for (int i = 0; i < N; ++i) {
        long double t = 0.5L * (x[i] + 1.0L);
        long double prob = connectedProb(t);
        ans += 0.5L * w[i] * (1.0L - prob);
    }

    if (ans < 0.0L && ans > -1e-12L) ans = 0.0L;
    if (ans > 1.0L && ans < 1.0L + 1e-12L) ans = 1.0L;

    printf("%.6Lf\n", ans);
    return 0;
}
