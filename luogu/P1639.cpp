// P1639 Teleportation：从 a 到 b，可选使用一次传送门 (x,y)。求最小拖拉机距离。
// 三种走法取最小：直接走 / a→x 传送 y→b / a→y 传送 x→b
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;
int main() {
    int a, b, x, y;
    if (scanf("%d %d %d %d", &a, &b, &x, &y) != 4) return 0;
    int ans = abs(a - b);
    ans = min(ans, abs(a - x) + abs(y - b));
    ans = min(ans, abs(a - y) + abs(x - b));
    printf("%d\n", ans);
    return 0;
}
