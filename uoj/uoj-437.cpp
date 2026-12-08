// UOJ #437 【NOIP2018】货币系统
// 排序后完全背包：若 a[i] 可被已保留的更小面额表出，则删去。
#include <cstdio>
#include <cstddef>
#include <cstring>
#include <algorithm>

static const int MAXA = 25000;
static unsigned char reach[MAXA + 1];
static int a[105];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        int mx = 0;
        for (int i = 0; i < n; ++i) {
            if (scanf("%d", &a[i]) != 1) return 0;
            if (a[i] > mx) mx = a[i];
        }
        std::sort(a, a + n);
        memset(reach, 0, (size_t)(mx + 1));
        reach[0] = 1;
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int v = a[i];
            if (reach[v]) continue;
            ++ans;
            for (int j = v; j <= mx; ++j)
                if (reach[j - v]) reach[j] = 1;
        }
        printf("%d\n", ans);
    }
    return 0;
}
