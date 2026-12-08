// LOJ 2593 「NOIP2010」乌龟棋
// N 格棋盘，M 张卡片（1..4），N-1 = sum(b_i)，求最大得分。
// dp[i][j][k][l] = 用了 i 张 1、j 张 2、k 张 3、l 张 4 时的最大得分，
// 当前位置 pos = 1 + i + 2j + 3k + 4l（1-indexed）。
#include <bits/stdc++.h>
using namespace std;
const int C = 40;
static int a[355];
static int dp[C + 1][C + 1][C + 1][C + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    for (int i = 1; i <= N; ++i) cin >> a[i];
    int cnt[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < M; ++i) {
        int b;
        cin >> b;
        if (b >= 1 && b <= 4) cnt[b]++;
    }
    // 全 0 初始化即可：所有可达状态都由更小的状态转移而来，
    // 且分数非负，非法/不可达状态不会被用到（坐标组合与位置一一对应）。
    for (int i = 0; i <= cnt[1]; ++i)
        for (int j = 0; j <= cnt[2]; ++j)
            for (int k = 0; k <= cnt[3]; ++k)
                for (int l = 0; l <= cnt[4]; ++l) {
                    int pos = 1 + i + 2 * j + 3 * k + 4 * l;
                    int best = -1;
                    if (i) best = max(best, dp[i - 1][j][k][l]);
                    if (j) best = max(best, dp[i][j - 1][k][l]);
                    if (k) best = max(best, dp[i][j][k - 1][l]);
                    if (l) best = max(best, dp[i][j][k][l - 1]);
                    if (i == 0 && j == 0 && k == 0 && l == 0) best = 0;
                    dp[i][j][k][l] = best + a[pos];
                }
    cout << dp[cnt[1]][cnt[2]][cnt[3]][cnt[4]] << '\n';
    return 0;
}
