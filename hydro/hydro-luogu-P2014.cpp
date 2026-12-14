#include <bits/stdc++.h>
using namespace std;

const int MAXN = 305;
const int NEG = -1000000000;

int n, m;
int score[MAXN];
vector<int> childrenOf[MAXN];
int dp[MAXN][MAXN];

// dp[u][j]: best score for choosing exactly j courses in the subtree of u.
void dfs(int u) {
    for (int j = 0; j <= m; ++j) dp[u][j] = NEG;
    dp[u][0] = 0;

    for (int i = 0; i < (int)childrenOf[u].size(); ++i) {
        int v = childrenOf[u][i];
        dfs(v);
        for (int j = m; j >= 0; --j) {
            if (dp[u][j] == NEG) continue;
            for (int k = 1; j + k <= m; ++k) {
                if (dp[v][k] == NEG) continue;
                dp[u][j + k] = max(dp[u][j + k], dp[u][j] + dp[v][k]);
            }
        }
    }

    // A non-empty selection from this subtree must include u itself.
    for (int j = m; j >= 1; --j) {
        if (dp[u][j - 1] == NEG) dp[u][j] = NEG;
        else dp[u][j] = dp[u][j - 1] + score[u];
    }
    dp[u][0] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        int k, s;
        cin >> k >> s;
        score[i] = s;
        childrenOf[k].push_back(i);
    }

    // Merge the children of the virtual root 0 without counting root as a course.
    int rootBest[MAXN];
    for (int j = 0; j <= m; ++j) rootBest[j] = NEG;
    rootBest[0] = 0;

    for (int i = 0; i < (int)childrenOf[0].size(); ++i) {
        int v = childrenOf[0][i];
        dfs(v);
        for (int j = m; j >= 0; --j) {
            if (rootBest[j] == NEG) continue;
            for (int k = 1; j + k <= m; ++k) {
                if (dp[v][k] == NEG) continue;
                rootBest[j + k] = max(rootBest[j + k], rootBest[j] + dp[v][k]);
            }
        }
    }

    cout << rootBest[m] << "\n";
    return 0;
}
