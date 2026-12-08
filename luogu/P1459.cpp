// P1459 三值的排序：最少交换次数
// 目标区域：前 c1 个位置放 1、接着 c2 个放 2、最后 c3 个放 3
// cnt[i][j] = 第 i 区里放着值 j 的个数
// 先做「两两互换」（每组代价 1），剩下的必然构成 3 元环，每个环 2 次交换
#include <cstdio>
#include <algorithm>
using namespace std;
static int a[100005], cnt[4][4];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int c[4] = {0,0,0,0};
    for (int i = 0; i < n; ++i) { scanf("%d", &a[i]); ++c[a[i]]; }
    for (int i = 0; i < n; ++i) {
        int region = (i < c[1]) ? 1 : ((i < c[1] + c[2]) ? 2 : 3);
        if (region != a[i]) ++cnt[region][a[i]];
    }
    int ans = 0;
    ans += min(cnt[1][2], cnt[2][1]);
    ans += min(cnt[1][3], cnt[3][1]);
    ans += min(cnt[2][3], cnt[3][2]);
    int rem = 0;
    for (int i = 1; i <= 3; ++i)
        for (int j = 1; j <= 3; ++j)
            if (i != j) {
                int used = (i == 1 && j == 2) || (i == 2 && j == 1) ? min(cnt[1][2], cnt[2][1]) :
                           (i == 1 && j == 3) || (i == 3 && j == 1) ? min(cnt[1][3], cnt[3][1]) :
                           (i == 2 && j == 3) || (i == 3 && j == 2) ? min(cnt[2][3], cnt[3][2]) : 0;
                rem += cnt[i][j] - used;
            }
    ans += 2 * rem / 3;
    printf("%d\n", ans);
    return 0;
}
