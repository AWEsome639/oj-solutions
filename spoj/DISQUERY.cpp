#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int LOG = 17;
static const int INF = 1000000007;
static vector<pair<int, int> > adj[MAXN];
static int depth_[MAXN], up[LOG][MAXN], mn[LOG][MAXN], mx[LOG][MAXN];

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N - 1; i++) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        adj[a].push_back(make_pair(b, c));
        adj[b].push_back(make_pair(a, c));
    }
    vector<int> order;
    order.reserve(N);
    vector<int> st;
    st.push_back(1);
    vector<int> par(N + 1, 0), pw(N + 1, 0);
    depth_[1] = 0;
    par[1] = 0;
    vector<char> vis(N + 1, 0);
    vis[1] = 1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;
            if (vis[v]) continue;
            vis[v] = 1;
            par[v] = u;
            pw[v] = w;
            depth_[v] = depth_[u] + 1;
            st.push_back(v);
        }
    }
    for (int v = 0; v <= N; v++) {
        up[0][v] = par[v];
        if (v == 0 || v == 1) { mn[0][v] = INF; mx[0][v] = 0; }
        if (v >= 2) { mn[0][v] = pw[v]; mx[0][v] = pw[v]; }
    }
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= N; v++) {
            int mid = up[k - 1][v];
            if (mid == 0) {
                up[k][v] = 0;
                mn[k][v] = mn[k - 1][v];
                mx[k][v] = mx[k - 1][v];
            } else {
                up[k][v] = up[k - 1][mid];
                mn[k][v] = min(mn[k - 1][v], mn[k - 1][mid]);
                mx[k][v] = max(mx[k - 1][v], mx[k - 1][mid]);
            }
        }
    }
    int K;
    scanf("%d", &K);
    string out;
    char buf[64];
    while (K--) {
        int a, b;
        scanf("%d %d", &a, &b);
        int rmin = INF, rmax = 0;
        if (depth_[a] < depth_[b]) swap(a, b);
        int diff = depth_[a] - depth_[b];
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) {
                rmin = min(rmin, mn[k][a]);
                rmax = max(rmax, mx[k][a]);
                a = up[k][a];
            }
        }
        if (a != b) {
            for (int k = LOG - 1; k >= 0; k--) {
                if (up[k][a] != up[k][b]) {
                    rmin = min(rmin, min(mn[k][a], mn[k][b]));
                    rmax = max(rmax, max(mx[k][a], mx[k][b]));
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            rmin = min(rmin, min(mn[0][a], mn[0][b]));
            rmax = max(rmax, max(mx[0][a], mx[0][b]));
        }
        snprintf(buf, sizeof(buf), "%d %d\n", rmin, rmax);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
