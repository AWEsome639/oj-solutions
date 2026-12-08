// LOJ 500 「LibreOJ β Round」ZQC 的拼图
// 二分答案 k。缩放后第 i 块的直角边长 k/a_i（水平）、k/b_i（垂直），
// 直角顶点必须落在整格点上。把整条路线看成从 (0,0) 到 (m,m) 的单调阶梯，
// 一块拼图若在阶梯上"吃掉"位移 (dx,dy)（dx,dy 为非负整数），
// 则顶点放在 (x+dx, y+dy) 恰好覆盖 x..x+dx 与 y..y+dy 围成的矩形，条件为
//   (dx)/(k/a_i) + (dy)/(k/b_i) <= 1  <=>  a_i*dx + b_i*dy <= k。
// 各块拼图独立、位移可拼接，故问题化为：是否能给每块选 (dx,dy)，使
//   sum dx = m 且 sum dy >= m（多出来的竖直位移可以裁掉）。
// dp[j] = 处理过的拼图产生水平位移恰为 j 时，可获得的最大竖直位移。
// 每块枚举 dx，O(n*m^2) 判定；二分 O(log(2*m*max a)) 次。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int NEG = -1000000000;

int n, m;
ll a[105], b[105];
int dp[105], ndp[105];

static bool check(ll K) {
    fill(dp, dp + m + 1, NEG);
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        memcpy(ndp, dp, sizeof(int) * (m + 1)); // 这块拼图不用
        int maxdx = (int)min<ll>(m, K / a[i]);
        for (int dx = 0; dx <= maxdx; dx++) {
            int dy = (int)min<ll>(m, (K - a[i] * dx) / b[i]);
            for (int j = 0; j + dx <= m; j++) {
                if (dp[j] <= NEG) continue;
                int v = min(m, dp[j] + dy);
                if (v > ndp[j + dx]) ndp[j + dx] = v;
            }
        }
        memcpy(dp, ndp, sizeof(int) * (m + 1));
        if (dp[m] >= m) return true;
    }
    return dp[m] >= m;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    ll mx = 0;
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &a[i], &b[i]);
        mx = max(mx, max(a[i], b[i]));
    }
    ll lo = 0, hi = 2LL * m * mx; // 单块即可取 dx=dy=m，故 hi 必可行
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
