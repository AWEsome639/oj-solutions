#include <bits/stdc++.h>
using namespace std;
static const long long NEG = -(1LL << 60);
int main() {
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> W(N + 1), V(N + 1), D(N + 1);
    for (int i = 1; i <= N; i++) cin >> W[i];
    for (int i = 1; i <= N; i++) cin >> V[i];
    for (int i = 1; i <= N; i++) cin >> D[i];
    // graph for Kosaraju: edge i -> D[i] when D[i]!=0
    vector<vector<int> > g(N + 1), rg(N + 1);
    for (int i = 1; i <= N; i++) {
        if (D[i] != 0 && D[i] != i) {
            g[i].push_back(D[i]);
            rg[D[i]].push_back(i);
        }
    }
    vector<char> vis(N + 1, 0);
    vector<int> order;
    for (int i = 1; i <= N; i++) {
        if (vis[i]) continue;
        vector<pair<int,int> > st;
        st.push_back(make_pair(i, 0));
        vis[i] = 1;
        while (!st.empty()) {
            int u = st.back().first;
            int &idx = st.back().second;
            if (idx < (int)g[u].size()) {
                int v = g[u][idx++];
                if (!vis[v]) { vis[v] = 1; st.push_back(make_pair(v, 0)); }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }
    vector<int> comp(N + 1, -1);
    int comps = 0;
    for (int idx = N - 1; idx >= 0; idx--) {
        int s = order[idx];
        if (comp[s] != -1) continue;
        vector<int> st; st.push_back(s); comp[s] = comps;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (size_t e = 0; e < rg[u].size(); e++) {
                int v = rg[u][e];
                if (comp[v] == -1) { comp[v] = comps; st.push_back(v); }
            }
        }
        comps++;
    }
    vector<int> cw(comps, 0), cv(comps, 0), cp(comps, -1);
    for (int i = 1; i <= N; i++) {
        cw[comp[i]] += W[i];
        cv[comp[i]] += V[i];
    }
    for (int i = 1; i <= N; i++) {
        if (D[i] != 0 && D[i] != i && comp[i] != comp[D[i]]) {
            cp[comp[i]] = comp[D[i]];
        }
    }
    // forest: virtual root = comps
    vector<vector<int> > ch(comps + 1);
    for (int c = 0; c < comps; c++) {
        if (cp[c] == -1) ch[comps].push_back(c);
        else ch[cp[c]].push_back(c);
    }
    vector<vector<long long> > dp(comps + 1, vector<long long>(M + 1, NEG));
    // post-order iterative
    vector<int> ord;
    vector<int> st; st.push_back(comps);
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        ord.push_back(u);
        for (size_t e = 0; e < ch[u].size(); e++) st.push_back(ch[u][e]);
    }
    for (int oi = (int)ord.size() - 1; oi >= 0; oi--) {
        int u = ord[oi];
        if (u == comps) dp[u][0] = 0;
        else {
            if (cw[u] <= M) dp[u][cw[u]] = max(dp[u][cw[u]], (long long)cv[u]);
        }
        for (size_t e = 0; e < ch[u].size(); e++) {
            int v = ch[u][e];
            vector<long long> ndp = dp[u];
            for (int j = 0; j <= M; j++) {
                if (dp[u][j] <= NEG / 2) continue;
                for (int t = 0; t + j <= M; t++) {
                    if (dp[v][t] <= NEG / 2) continue;
                    long long val = dp[u][j] + dp[v][t];
                    if (val > ndp[j + t]) ndp[j + t] = val;
                }
            }
            dp[u].swap(ndp);
        }
    }
    long long ans = 0;
    for (int j = 0; j <= M; j++) if (dp[comps][j] > ans) ans = dp[comps][j];
    cout << ans << "\n";
    return 0;
}
