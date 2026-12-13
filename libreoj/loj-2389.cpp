#include <bits/stdc++.h>
// 2389: three-shelf bookcase, minimize (sum of shelf max heights) * (max shelf thickness)
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<int,int>> b(n);
    int totalT = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &b[i].first, &b[i].second);
        totalT += b[i].second;
    }
    // sort by height descending: first book put on an empty shelf sets its max height
    sort(b.begin(), b.end(), [](const pair<int,int>& x, const pair<int,int>& y) {
        return x.first > y.first;
    });

    const int INF = 1e9;
    int S = totalT;
    vector<vector<int>> dp(S + 1, vector<int>(S + 1, INF));
    vector<vector<int>> ndp(S + 1, vector<int>(S + 1, INF));
    dp[0][0] = 0;

    int partial = 0;
    for (int i = 0; i < n; i++) {
        int h = b[i].first, t = b[i].second;
        for (int a = 0; a <= partial; a++) {
            for (int bb = 0; bb + a <= partial; bb++) {
                if (dp[a][bb] == INF) continue;
                int c = partial - a - bb;
                int cur = dp[a][bb];
                // place on shelf 1
                int na = a + t;
                int nh = cur + (a == 0 ? h : 0);
                ndp[na][bb] = min(ndp[na][bb], nh);
                // place on shelf 2
                int nb = bb + t;
                nh = cur + (bb == 0 ? h : 0);
                ndp[a][nb] = min(ndp[a][nb], nh);
                // place on shelf 3
                nh = cur + (c == 0 ? h : 0);
                ndp[a][bb] = min(ndp[a][bb], nh);
            }
        }
        partial += t;
        dp.swap(ndp);
        for (int a = 0; a <= S; a++)
            for (int bb = 0; bb <= S; bb++)
                ndp[a][bb] = INF;
    }

    long long ans = LLONG_MAX;
    for (int a = 1; a <= totalT; a++) {
        for (int bb = 1; a + bb < totalT; bb++) {
            if (dp[a][bb] == INF) continue;
            int c = totalT - a - bb;
            int widest = max({a, bb, c});
            ans = min(ans, (long long)dp[a][bb] * widest);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
