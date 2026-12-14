#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long s;
    if (scanf("%d %lld", &n, &s) != 2) return 0;

    vector<vector<pair<int, int>>> g(n + 1);
    for (int i = 0; i + 1 < n; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g[u].push_back(make_pair(v, w));
        g[v].push_back(make_pair(u, w));
    }

    vector<long long> dist;
    vector<int> par, stk;
    stk.reserve(n + 1);

    auto sweep = [&](int src) -> int {
        dist.assign(n + 1, -1);
        par.assign(n + 1, 0);
        stk.clear();
        dist[src] = 0;
        stk.push_back(src);
        int far = src;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            if (dist[u] > dist[far]) far = u;
            for (auto &e : g[u]) {
                int v = e.first;
                if (dist[v] < 0) {
                    dist[v] = dist[u] + e.second;
                    par[v] = u;
                    stk.push_back(v);
                }
            }
        }
        return far;
    };

    int A = sweep(1);
    int B = sweep(A);
    long long D = dist[B];
    vector<long long> dA = dist;
    vector<int> parA = par;

    vector<int> path;
    for (int cur = B; cur != 0; cur = parA[cur]) path.push_back(cur);
    reverse(path.begin(), path.end());
    int m = (int)path.size();

    vector<int> idx(n + 1, -1);
    for (int i = 0; i < m; ++i) idx[path[i]] = i;

    vector<long long> d(m), f(m, 0);
    for (int i = 0; i < m; ++i) d[i] = dA[path[i]];

    vector<tuple<int, int, long long>> st2;
    for (int i = 0; i < m; ++i) {
        int p = path[i];
        long long best = 0;
        for (auto &e : g[p]) {
            int v = e.first;
            if (idx[v] != -1) continue;
            st2.clear();
            st2.push_back(make_tuple(v, p, (long long)e.second));
            while (!st2.empty()) {
                int u, pa;
                long long du;
                tie(u, pa, du) = st2.back();
                st2.pop_back();
                if (du > best) best = du;
                for (auto &e2 : g[u]) {
                    if (e2.first == pa) continue;
                    st2.push_back(make_tuple(e2.first, u, du + e2.second));
                }
            }
        }
        f[i] = best;
    }

    long long ans = LLONG_MAX;
    deque<int> dq;
    int j = -1;
    for (int i = 0; i < m; ++i) {
        while (j + 1 < m && d[j + 1] - d[i] <= s) {
            ++j;
            while (!dq.empty() && f[dq.back()] <= f[j]) dq.pop_back();
            dq.push_back(j);
        }
        while (!dq.empty() && dq.front() < i) dq.pop_front();
        long long cur = max(max(d[i], D - d[j]), f[dq.front()]);
        if (cur < ans) ans = cur;
    }

    printf("%lld\n", ans);
    return 0;
}
