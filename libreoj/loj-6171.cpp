#include <bits/stdc++.h>
using namespace std;

const int N = 2005;
const int DIS = 15;

int n, m, p, T;
vector<int> ch[N];
int du[N];
double g[N], sum[N], dp[N][N], step[N][N];
bool vis[N];

void dfs(int x) {
    vis[x] = true;
    g[x] = 1.0;
    double acc = 0;
    for (int y : ch[x]) {
        dfs(y);
        acc += g[y];
    }
    if (!ch[x].empty()) g[x] = 1.0 + acc / (double)ch[x].size();
}

int main() {
    scanf("%d", &T);
    while (T--) {
        scanf("%d %d %d", &n, &m, &p);
        for (int i = 1; i <= m; i++) {
            ch[i].clear(); du[i] = 0; vis[i] = false; sum[i] = 0;
        }
        for (int i = 1; i <= m - n; i++) {
            int x, y; scanf("%d %d", &x, &y);
            ch[x].push_back(y);
            du[x]++;
        }
        for (int i = 1; i < n; i++) du[i]++;
        for (int i = n + 1; i <= m; i++)
            if (!vis[i]) dfs(i);
        for (int i = 1; i <= n; i++) {
            sum[i] = 0;
            for (int y : ch[i]) sum[i] += g[y];
        }
        for (int i = 1; i <= n; i++) {
            step[i][i] = 0;
            for (int j = i + 1; j <= n; j++)
                step[i][j] = (double)du[j-1] * step[i][j-1] + sum[j-1] + du[j-1];
        }
        for (int i = 0; i <= n; i++)
            for (int j = 0; j <= p; j++) dp[i][j] = 1e18;
        dp[n][1] = 0;
        for (int j = 2; j <= p; j++) {
            for (int i = 1; i <= n; i++) {
                for (int k = i + 1; k <= n && k - i <= DIS; k++) {
                    dp[i][j] = min(dp[i][j], step[i][k] + dp[k][j-1]);
                }
            }
        }
        printf("%.4lf\n", dp[1][p]);
    }
    return 0;
}
// Time: O(n*p*DIS), Memory: O(n*p)
