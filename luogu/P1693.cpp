// P1693 Sleepy Cow Herding B：3 头牛，每次把端点牛移到「另外两头之间」的任意空位。
// 求聚成 3 个相邻位置的最小 / 最大移动次数。
//   最小：两间隔都是 1 ⇒ 0
//         有间隔恰为 2 ⇒ 1（把另一端的牛放进那个空档，{p0,p1,p2} 直接变连续）
//         否则 ⇒ 2
//   最大：max(左间隔, 右间隔) − 1
#include <cstdio>
#include <algorithm>
using namespace std;
int main() {
    int p[3];
    if (scanf("%d %d %d", &p[0], &p[1], &p[2]) != 3) return 0;
    sort(p, p + 3);
    int g1 = p[1] - p[0], g2 = p[2] - p[1];
    int mn;
    if (g1 == 1 && g2 == 1) mn = 0;
    else if (g1 == 2 || g2 == 2) mn = 1;
    else mn = 2;
    int mx = max(g1, g2) - 1;
    printf("%d\n%d\n", mn, mx);
    return 0;
}
