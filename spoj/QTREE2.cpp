#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 10005;
static vector<pair<int, int> > adj[MAXN];
static int depth_[MAXN];
static long long dist_[MAXN];
static int up[15][MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        for (int i = 0; i <= N; i++) { adj[i].clear(); depth_[i] = 0; dist_[i] = 0; }
        for (int i = 1; i <= N - 1; i++) {
            int a, b, c;
            scanf("%d %d %d", &a, &b, &c);
            adj[a].push_back(make_pair(b, c));
            adj[b].push_back(make_pair(a, c));
        }
        vector<int> st;
        st.push_back(1);
        up[0][1] = 0;
        depth_[1] = 0;
        dist_[1] = 0;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;
                if (v == up[0][u]) continue;
                up[0][v] = u;
                depth_[v] = depth_[u] + 1;
                dist_[v] = dist_[u] + w;
                st.push_back(v);
            }
        }
        for (int k = 1; k < 15; k++)
            for (int v = 1; v <= N; v++)
                up[k][v] = up[k - 1][up[k - 1][v]];
        auto jump = [&](int v, int steps) {
            for (int k = 0; k < 15; k++)
                if (steps & (1 << k)) v = up[k][v];
            return v;
        };
        auto lca = [&](int a, int b) {
            if (depth_[a] < depth_[b]) swap(a, b);
            int diff = depth_[a] - depth_[b];
            for (int k = 0; k < 15; k++)
                if (diff & (1 << k)) a = up[k][a];
            if (a == b) return a;
            for (int k = 14; k >= 0; k--) {
                if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
            }
            return up[0][a];
        };
        char cmd[16];
        while (scanf("%s", cmd) == 1) {
            if (cmd[0] == 'D' && cmd[1] == 'O') break;
            if (cmd[0] == 'D') {
                int a, b;
                scanf("%d %d", &a, &b);
                int l = lca(a, b);
                printf("%lld\n", dist_[a] + dist_[b] - 2LL * dist_[l]);
            } else {
                int a, b, k;
                scanf("%d %d %d", &a, &b, &k);
                int l = lca(a, b);
                int da = depth_[a] - depth_[l];
                int db = depth_[b] - depth_[l];
                int steps = k - 1;
                int ans;
                if (steps <= da) ans = jump(a, steps);
                else ans = jump(b, da + db - steps);
                printf("%d\n", ans);
            }
        }
    }
    return 0;
}
