// P1696 Blocked Billboard II：第一行是【要盖住】的广告牌，第二行是挡在前面的那块。
// 求能盖住「没被挡住的部分」的最小矩形防水布面积
// = 未覆盖区域 U 的**包围盒面积**（U 可能 L 形或拆成两块，一块矩形至少得包住它的包围盒）
#include <cstdio>
#include <algorithm>
using namespace std;
int main() {
    int x3, y3, x4, y4;   // 要盖住的
    int x1, y1, x2, y2;   // 挡住的
    if (scanf("%d %d %d %d", &x3, &y3, &x4, &y4) != 4) return 0;
    if (scanf("%d %d %d %d", &x1, &y1, &x2, &y2) != 4) return 0;
    int ix1 = max(x3, x1), iy1 = max(y3, y1);
    int ix2 = min(x4, x2), iy2 = min(y4, y2);
    if (ix1 >= ix2 || iy1 >= iy2) {                 // 没有重叠
        printf("%d\n", (x4 - x3) * (y4 - y3));
        return 0;
    }
    // 四块可能残留：左、右、下、上
    int bx1 = 1 << 30, by1 = 1 << 30, bx2 = -(1 << 30), by2 = -(1 << 30);
    bool any = false;
    #define ADD(a,b,c,d) do { if ((a) < (c) && (b) < (d)) { \
        bx1 = min(bx1, (a)); by1 = min(by1, (b)); bx2 = max(bx2, (c)); by2 = max(by2, (d)); any = true; } } while (0)
    ADD(x3, y3, ix1, y4);        // 左
    ADD(ix2, y3, x4, y4);        // 右
    ADD(max(x3,ix1), y3, min(x4,ix2), iy1);   // 下
    ADD(max(x3,ix1), iy2, min(x4,ix2), y4);   // 上
    #undef ADD
    printf("%d\n", any ? (bx2 - bx1) * (by2 - by1) : 0);
    return 0;
}
