#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static const ll NEG = -(1LL << 60);

int n, m, q, d;
vector<ll> book;
vector<vector<int>> colr;
vector<vector<ll>> f;

// 计算花 g 金币后单个机器人的最大得分（路线可相同，三机器人权重和为 1）
ll bestScore(int g) {
    int L = max(1, d - g);
    int R = d + g;
    vector<vector<ll>> dp(n + 1, vector<ll>(n + 1, NEG));
    // colDq[j][color]：第 j 列上方候选行
    vector<deque<pair<int, ll>>> colDq1(n + 1), colDq2(n + 1);
    dp[1][1] = f[1][1];
    ll best = dp[1][1];
    for (int i = 1; i <= n; ++i) {
        deque<pair<int, ll>> row1, row2;
        for (int j = 1; j <= n; ++j) {
            if (i == 1 && j == 1) continue;
            // 行方向前驱列 c = j-L .. j-R
            if (j - L >= 1) {
                int c = j - L;
                if (dp[i][c] != NEG) {
                    auto &dq = colr[i][c] == 1 ? row1 : row2;
                    while (!dq.empty() && dq.back().second <= dp[i][c]) dq.pop_back();
                    dq.push_back({c, dp[i][c]});
                }
            }
            while (!row1.empty() && row1.front().first < j - R) row1.pop_front();
            while (!row2.empty() && row2.front().first < j - R) row2.pop_front();
            // 列方向前驱行 r = i-L .. i-R
            if (i - L >= 1) {
                int r = i - L;
                if (dp[r][j] != NEG) {
                    auto &dq = colr[r][j] == 1 ? colDq1[j] : colDq2[j];
                    while (!dq.empty() && dq.back().second <= dp[r][j]) dq.pop_back();
                    dq.push_back({r, dp[r][j]});
                }
            }
            while (!colDq1[j].empty() && colDq1[j].front().first < i - R) colDq1[j].pop_front();
            while (!colDq2[j].empty() && colDq2[j].front().first < i - R) colDq2[j].pop_front();

            ll cur = NEG;
            int cc = colr[i][j];
            // 同行
            if (cc == 1) {
                if (!row1.empty()) cur = max(cur, row1.front().second + 1);
                if (!row2.empty()) cur = max(cur, row2.front().second);
            } else {
                if (!row2.empty()) cur = max(cur, row2.front().second + 1);
                if (!row1.empty()) cur = max(cur, row1.front().second);
            }
            // 同列
            if (cc == 1) {
                if (!colDq1[j].empty()) cur = max(cur, colDq1[j].front().second + 1);
                if (!colDq2[j].empty()) cur = max(cur, colDq2[j].front().second);
            } else {
                if (!colDq2[j].empty()) cur = max(cur, colDq2[j].front().second + 1);
                if (!colDq1[j].empty()) cur = max(cur, colDq1[j].front().second);
            }
            if (cur == NEG) dp[i][j] = NEG;
            else dp[i][j] = f[i][j] + cur;
            best = max(best, dp[i][j]);
        }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n >> m >> q >> d)) return 0;
    book.resize(m + 1);
    for (int i = 1; i <= m; ++i) cin >> book[i];
    ll need = 0;
    for (int i = 1; i <= q; ++i) {
        int l; ll b, w;
        cin >> l >> b >> w;
        ll p = 1;
        for (int k = 0; k < l; ++k) p *= 10;
        bool ok = false;
        for (int k = 1; k <= m; ++k) {
            if (book[k] % p == b) { ok = true; break; }
        }
        if (!ok) need += w;
    }
    colr.assign(n + 1, vector<int>(n + 1));
    f.assign(n + 1, vector<ll>(n + 1));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) cin >> colr[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) cin >> f[i][j];

    if (need <= 0) { cout << 0 << '\n'; return 0; }

    // 单调：g 越大可达范围越大，得分不减
    int G = 2 * n;
    if (bestScore(G) < need) { cout << -1 << '\n'; return 0; }
    int lo = 0, hi = G, ans = G;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (bestScore(mid) >= need) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    cout << ans << '\n';
    return 0;
}
