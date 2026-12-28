#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, R;
    while (cin >> N >> R) {
        if (N == 0 && R == 0) break;
        vector<long long> C(N);
        for (int i = 0; i < N; i++) cin >> C[i];
        vector<vector<int>> adj(N);
        for (int i = 0; i < N - 1; i++) {
            int u, v; cin >> u >> v; u--; v--;
            adj[u].push_back(v); adj[v].push_back(u);
        }
        R--;
        vector<int> par(N, -1);
        vector<int> st = {R};
        par[R] = -2;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : adj[u]) if (par[v] == -1) { par[v] = u; st.push_back(v); }
        }
        par[R] = -1;
        vector<long long> sum(N);
        vector<int> cnt(N, 1);
        vector<char> active(N, 1);
        vector<int> parentBlock(N, -1);
        vector<vector<int>> seq(N);
        for (int i = 0; i < N; i++) {
            sum[i] = C[i];
            seq[i] = {i};
            parentBlock[i] = par[i];
        }
        int root = R;
        for (int step = 0; step < N - 1; step++) {
            int best = -1;
            for (int i = 0; i < N; i++) {
                if (!active[i] || i == root) continue;
                if (best == -1) { best = i; continue; }
                __int128 lhs = (__int128)sum[i] * cnt[best];
                __int128 rhs = (__int128)sum[best] * cnt[i];
                if (lhs > rhs) best = i;
            }
            if (best == -1) break;
            int p = parentBlock[best];
            // merge block best into block p
            seq[p].insert(seq[p].end(), seq[best].begin(), seq[best].end());
            sum[p] += sum[best];
            cnt[p] += cnt[best];
            active[best] = 0;
            for (int i = 0; i < N; i++) {
                if (active[i] && i != p && parentBlock[i] == best) parentBlock[i] = p;
            }
        }
        long long ans = 0;
        auto &order = seq[root];
        for (int t = 0; t < (int)order.size(); t++) ans += C[order[t]] * (long long)(t + 1);
        cout << ans << '\n';
    }
    return 0;
}
