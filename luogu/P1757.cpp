// P1757 通天之分组背包：每组至多选一件 ⇒ 分组背包
// 对每组，用「上一组处理完的 dp 副本 prev」来转移，保证组内互斥
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static vector<pair<int,int> > grp[10005];
static int dp[1005], prev_[1005];
int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    int maxg = 0;
    for (int i = 0; i < n; ++i) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        if (c < 0) c = 0;
        if (c > 10000) c = 10000;
        grp[c].push_back(make_pair(a, b));
        if (c > maxg) maxg = c;
    }
    for (int g = 0; g <= maxg; ++g) {
        if (grp[g].empty()) continue;
        for (int j = 0; j <= m; ++j) prev_[j] = dp[j];
        for (int j = 0; j <= m; ++j) {
            for (size_t t = 0; t < grp[g].size(); ++t) {
                int a = grp[g][t].first, b = grp[g][t].second;
                if (j >= a && prev_[j - a] + b > dp[j]) dp[j] = prev_[j - a] + b;
            }
        }
    }
    printf("%d\n", dp[m]);
    return 0;
}
