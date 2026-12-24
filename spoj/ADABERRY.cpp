#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) scanf("%d", &A[i]);
    vector<vector<int>> adj(N);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> qa(Q), qs(Q);
    for (int i = 0; i < Q; ++i) scanf("%d %d", &qa[i], &qs[i]);
    vector<int> tin(N), tout(N), parent(N, -1), iter(N, 0), st;
    st.reserve(N);
    int timer = 0;
    st.push_back(0);
    tin[0] = ++timer;
    while (!st.empty()) {
        int u = st.back();
        if (iter[u] < (int)adj[u].size()) {
            int v = adj[u][iter[u]++];
            if (v == parent[u]) continue;
            parent[v] = u;
            tin[v] = ++timer;
            st.push_back(v);
        } else {
            tout[u] = timer;
            st.pop_back();
        }
    }
    vector<vector<int>> coords(N + 1);
    auto addCoord = [&](int pos, int val) {
        for (int i = pos; i <= N; i += i & -i) coords[i].push_back(val);
    };
    for (int i = 0; i < N; ++i) addCoord(tin[i], A[i]);
    for (int i = 0; i < Q; ++i) addCoord(tin[qa[i]], qs[i]);
    vector<vector<int>> bits(N + 1);
    for (int i = 1; i <= N; ++i) {
        auto &v = coords[i];
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        bits[i].assign(v.size() + 1, 0);
    }
    auto update = [&](int pos, int val, int delta) {
        for (int i = pos; i <= N; i += i & -i) {
            int idx = (int)(lower_bound(coords[i].begin(), coords[i].end(), val) - coords[i].begin()) + 1;
            for (int j = idx; j < (int)bits[i].size(); j += j & -j) bits[i][j] += delta;
        }
    };
    auto prefixLess = [&](int pos, int val) {
        long long res = 0;
        for (int i = pos; i > 0; i -= i & -i) {
            int cnt = (int)(lower_bound(coords[i].begin(), coords[i].end(), val) - coords[i].begin());
            for (int j = cnt; j > 0; j -= j & -j) res += bits[i][j];
        }
        return res;
    };
    for (int i = 0; i < N; ++i) update(tin[i], A[i], 1);
    string out;
    for (int i = 0; i < Q; ++i) {
        int a = qa[i], S = qs[i];
        long long ans = prefixLess(tout[a], S) - prefixLess(tin[a] - 1, S);
        out += to_string(ans);
        out.push_back('\n');
        update(tin[a], S, 1);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
