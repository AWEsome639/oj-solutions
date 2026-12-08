// LOJ 10115 「一本通 4.1 例 3」校门外的树
// 每次种树占一段 [l,r]（一种新树），询问 [l,r] 内树「种类数」= 与询问区间相交的段数。
// 相交段数 = 总段数 - 右端点 < l 的段数 - 左端点 > r 的段数（这两类互斥）。
// 两个树状数组分别统计左、右端点出现次数，O((n+m) log n)。
#include <cstdio>

static int n, m;
static int bitL[50005], bitR[50005];

static void add(int *b, int i, int v) {
    for (; i <= n; i += i & -i) b[i] += v;
}
static int sum(int *b, int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += b[i];
    return s;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int total = 0;
    for (int i = 0; i < m; i++) {
        int k, l, r;
        if (scanf("%d %d %d", &k, &l, &r) != 3) break;
        if (k == 1) {
            add(bitL, l, 1);
            add(bitR, r, 1);
            total++;
        } else {
            int ans = total - sum(bitR, l - 1) - (total - sum(bitL, r));
            printf("%d\n", ans);
        }
    }
    return 0;
}
