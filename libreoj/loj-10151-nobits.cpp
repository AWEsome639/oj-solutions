// LOJ 10151 「一本通 5.1 练习 2」分离与合体
// 区间 DP：dp[l][r] = max_{k} dp[l][k] + dp[k+1][r] + (a[l]+a[r])*a[k]
// 方案按分离阶段 BFS 输出，每个区间取使 dp 最大的最左 k
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;

int n;
ll a[305];
ll dp[305][305];
int opt[305][305];

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
    for (int len = 2; len <= n; ++len) {
        for (int l = 1; l + len - 1 <= n; ++l) {
            int r = l + len - 1;
            ll best = LLONG_MIN;
            int bk = -1;
            for (int k = l; k < r; ++k) {
                ll v = dp[l][k] + dp[k + 1][r] + (a[l] + a[r]) * a[k];
                if (v > best) { best = v; bk = k; }
            }
            dp[l][r] = best;
            opt[l][r] = bk;
        }
    }
    printf("%lld\n", n >= 2 ? dp[1][n] : 0LL);
    if (n >= 2) {
        vector<pair<int, int>> cur;
        cur.push_back({1, n});
        bool first = true;
        while (!cur.empty()) {
            vector<pair<int, int>> nxt;
            for (size_t t = 0; t < cur.size(); ++t) {
                int l = cur[t].first, r = cur[t].second;
                if (l >= r) continue;
                int k = opt[l][r];
                if (!first) printf(" ");
                printf("%d", k);
                first = false;
                if (l <= k - 1) nxt.push_back({l, k});
                if (k + 1 <= r) nxt.push_back({k + 1, r});
            }
            cur.swap(nxt);
        }
        printf("\n");
    }
    return 0;
}
