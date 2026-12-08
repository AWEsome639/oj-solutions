// P1677 Hoofball B：每头牛把球传给最近的牛（等距取 x 小的）。
// 每点出度 = 1 ⇒ 函数图，每个连通块是「尾巴 + 一个 2-环」。
// 最少球数 = 【入度为 0 的牛数】+【没有任何外部入边的 2-环个数】
#include <cstdio>
#include <algorithm>
using namespace std;
static int x[105], nxt[105], indeg[105];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &x[i]);
    sort(x, x + n);
    for (int i = 0; i < n; ++i) {
        // 与左右邻居比距离；等距取 x 更小的（即左边的）
        int t = -1;
        if (i > 0) t = i - 1;
        if (i + 1 < n) {
            if (t < 0) t = i + 1;
            else {
                int dl = x[i] - x[i-1], dr = x[i+1] - x[i];
                if (dr < dl) t = i + 1;      // 严格更近才换到右边（等距保持左边）
            }
        }
        nxt[i] = t;
        ++indeg[t];
    }
    int ans = 0;
    for (int i = 0; i < n; ++i) if (indeg[i] == 0) ++ans;
    for (int i = 0; i < n; ++i) {
        int j = nxt[i];
        if (j > i && nxt[j] == i) {          // i↔j 是 2-环
            if (indeg[i] == 1 && indeg[j] == 1) ++ans;
        }
    }
    printf("%d\n", ans);
    return 0;
}
