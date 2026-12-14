#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int n;
vector<vector<int> > g;
vector<int> a, parent, order;

// h[u][p][q]: min presses in subtree u, parent pressed p, f_u=q, equations satisfied
int h[100005][2][2];

void buildRoot() {
    parent.assign(n + 1, 0);
    order.clear();
    stack<int> st;
    st.push(1);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        order.push_back(u);
        for (int v : g[u]) if (v != parent[u]) {
            parent[v] = u;
            st.push(v);
        }
    }
    reverse(order.begin(), order.end());
}

int main() {
    scanf("%d", &n);
    g.resize(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        g[u].push_back(v); g[v].push_back(u);
    }
    a.resize(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    buildRoot();

    for (int u : order) {
        for (int p = 0; p < 2; ++p) {
            for (int q = 0; q < 2; ++q) {
                int target = a[u] ^ p ^ q;
                int dp[2] = {0, INF};
                for (int c : g[u]) {
                    if (c == parent[u]) continue;
                    int best[2] = {h[c][q][0], h[c][q][1]};
                    int ndp[2] = {INF, INF};
                    for (int pr = 0; pr < 2; ++pr) {
                        if (dp[pr] >= INF) continue;
                        for (int r = 0; r < 2; ++r) {
                            if (best[r] >= INF) continue;
                            int np = pr ^ r;
                            ndp[np] = min(ndp[np], dp[pr] + best[r]);
                        }
                    }
                    dp[0] = ndp[0]; dp[1] = ndp[1];
                }
                int cost = dp[target];
                h[u][p][q] = (cost >= INF) ? INF : cost + q;
            }
        }
    }
    int ans = min(h[1][0][0], h[1][0][1]);
    if (ans >= INF) printf("impossible\n");
    else printf("%d\n", ans);
    return 0;
}
// Time: O(n), Memory: O(n)
