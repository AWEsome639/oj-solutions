// LOJ 10147 「一本通 5.1 例 1」石子合并（环形区间 DP）
// dpmin/dpmax[i][j]：把 i..j 合并成一堆的最小/最大得分，环形破链成 2n。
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
const int MAXN = 405;
const ll INF = (ll)1e18;
ll a[MAXN], pre[MAXN];
ll dpmin[MAXN][MAXN], dpmax[MAXN][MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    for (int i = 1; i <= n; i++) a[i + n] = a[i];
    int m = 2 * n;
    for (int i = 1; i <= m; i++) pre[i] = pre[i - 1] + a[i];

    for (int i = 1; i <= m; i++) {
        dpmin[i][i] = 0;
        dpmax[i][i] = 0;
    }
    for (int len = 2; len <= n; len++) {
        for (int i = 1; i + len - 1 <= m; i++) {
            int j = i + len - 1;
            ll sum = pre[j] - pre[i - 1];
            ll mn = INF, mx = -INF;
            for (int k = i; k < j; k++) {
                mn = min(mn, dpmin[i][k] + dpmin[k + 1][j]);
                mx = max(mx, dpmax[i][k] + dpmax[k + 1][j]);
            }
            dpmin[i][j] = mn + sum;
            dpmax[i][j] = mx + sum;
        }
    }

    ll bestMin = INF, bestMax = -INF;
    for (int i = 1; i <= n; i++) {
        bestMin = min(bestMin, dpmin[i][i + n - 1]);
        bestMax = max(bestMax, dpmax[i][i + n - 1]);
    }
    printf("%lld\n%lld\n", bestMin, bestMax);
    return 0;
}
