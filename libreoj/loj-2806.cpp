#include <bits/stdc++.h>
using namespace std;

int N, K;
vector<vector<pair<int, long long>>> adj;
vector<int> parent, order;
vector<long long> pw;
vector<char> mark;
vector<int> sub;
vector<long long> down, up, W;

int main() {
    scanf("%d%d", &N, &K);
    adj.assign(N + 1, {});
    for (int i = 0; i < N - 1; i++) {
        int a, b; long long c;
        scanf("%d%d%lld", &a, &b, &c);
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    mark.assign(N + 1, 0);
    for (int i = 0; i < K; i++) { int x; scanf("%d", &x); mark[x] = 1; }

    parent.assign(N + 1, 0);
    pw.assign(N + 1, 0);
    order.reserve(N);
    vector<int> stk;
    stk.push_back(1);
    parent[1] = -1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (auto &e : adj[u]) {
            int v = e.first;
            if (v == parent[u]) continue;
            parent[v] = u;
            pw[v] = e.second;
            stk.push_back(v);
        }
    }

    sub.assign(N + 1, 0);
    down.assign(N + 1, LLONG_MIN / 4);
    for (int idx = N - 1; idx >= 0; idx--) {
        int u = order[idx];
        sub[u] = mark[u] ? 1 : 0;
        if (mark[u]) down[u] = 0;
        for (auto &e : adj[u]) {
            int v = e.first;
            if (v == parent[u]) continue;
            sub[u] += sub[v];
            if (down[v] > LLONG_MIN / 8)
                down[u] = max(down[u], down[v] + pw[v]);
        }
    }

    W.assign(N + 1, 0);
    for (int v = 2; v <= N; v++) {
        if (sub[v] > 0) W[1] += pw[v];
    }

    up.assign(N + 1, LLONG_MIN / 4);
    for (int u : order) {
        long long best = LLONG_MIN / 4, second = LLONG_MIN / 4;
        int bestChild = -1;
        for (auto &e : adj[u]) {
            int v = e.first;
            if (v == parent[u]) continue;
            long long val = down[v] + pw[v];
            if (val > best) { second = best; best = val; bestChild = v; }
            else if (val > second) second = val;
        }
        for (auto &e : adj[u]) {
            int v = e.first;
            if (v == parent[u]) continue;
            long long sib = (v == bestChild) ? second : best;
            long long base = max(up[u], sib);
            if (base > LLONG_MIN / 8) up[v] = pw[v] + base;
            else up[v] = LLONG_MIN / 4;
            W[v] = W[u];
            if (sub[v] > 0) W[v] -= pw[v];
            if (K - sub[v] > 0) W[v] += pw[v];
        }
    }

    for (int u = 1; u <= N; u++) {
        long long L = max(down[u], up[u]);
        printf("%lld\n", 2 * W[u] - L);
    }
    return 0;
}
// Time: O(N), Memory: O(N)
