// loj-10004 「一本通 1.1 例 5」智力大冲浪
// 题意：n 个小游戏，第 i 个须在期限 t_i 之前完成（占一个时段），
//       未完成扣 w_i；初始奖金 m，求最多能赢多少钱（= m - 最少扣款）。
// 做法：贪心。按扣款 w 从大到小排序，每个游戏尽量安排在 <= t_i 的
//       最晚空闲时段；找不到空闲时段就放弃它（扣款）。
//       n<=500，直接倒序扫描时段即可。复杂度 O(n^2)。
#include <cstdio>
#include <algorithm>
using namespace std;

static int m, n;
static int t[505], w[505], id[505];
static bool used[505];

bool cmp(const int &x, const int &y) { return w[x] > w[y]; }

int main() {
    scanf("%d %d", &m, &n);
    for (int i = 1; i <= n; i++) scanf("%d", &t[i]);
    for (int i = 1; i <= n; i++) scanf("%d", &w[i]);
    for (int i = 1; i <= n; i++) id[i] = i;
    sort(id + 1, id + n + 1, cmp);
    int lost = 0;
    for (int k = 1; k <= n; k++) {
        int i = id[k];
        int lim = t[i] < n ? t[i] : n;
        bool placed = false;
        for (int s = lim; s >= 1; s--) {
            if (!used[s]) {
                used[s] = true;
                placed = true;
                break;
            }
        }
        if (!placed) lost += w[i];
    }
    printf("%d\n", m - lost);
    return 0;
}
