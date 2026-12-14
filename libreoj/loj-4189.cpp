#include <bits/stdc++.h>
using namespace std;

static const int N = 100005;
vector<int> E[N];
long long sz[N], dp[N], f[N], ans;
int n;

void dfs(int x, int fa) {
    for (int v : E[x]) {
        if (v == fa) continue;
        dfs(v, x);
        dp[x] += dp[v] + (sz[x] * 2 + 1) * sz[v];
        sz[x] += sz[v];
    }
    sz[x]++;
}

void dfs1(int x, int fa) {
    for (int v : E[x]) {
        if (v == fa) continue;
        f[v] = f[x] + (n - sz[v]) - (2 * (n - sz[v]) - 1) + sz[v] - 1;
        ans = min(ans, f[v]);
        dfs1(v, x);
    }
}

int main() {
    scanf("%d", &n);
    if (n == 1) { printf("0\n"); return 0; }
    for (int i = 1; i < n; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        E[u].push_back(v);
        E[v].push_back(u);
    }
    dfs(1, 0);
    f[1] = ans = dp[1];
    dfs1(1, 0);
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n), Memory: O(n)
