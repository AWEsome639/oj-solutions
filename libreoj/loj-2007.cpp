// LOJ-2007 「SCOI2015」国旗计划
// 环上区间覆盖：断环成链（区间复制 +M 一份），按左端点排序后贪心跳跃 + 倍增
// 复杂度 O(n log n)
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXN = 200005;
static const int LOG = 20;

struct Seg {
    int c, d, id; // id>=0 表示原始区间（其第一次出现的位置就是它的起点）
};

static Seg v[2 * MAXN];
static int nxt[2 * MAXN];
static int up[LOG][2 * MAXN];
static int pos0[MAXN];
static int ansArr[MAXN];

int main() {
    int n, M;
    if (scanf("%d %d", &n, &M) != 2) return 0;
    int tot = 0;
    for (int i = 0; i < n; i++) {
        int c, d;
        scanf("%d %d", &c, &d);
        if (d <= c) d += M; // 注意 d==c 视为绕一整圈
        Seg A; A.c = c;     A.d = d;     A.id = i;
        Seg B; B.c = c + M; B.d = d + M; B.id = -1;
        v[tot++] = A;
        v[tot++] = B;
    }
    sort(v, v + tot, [](const Seg &x, const Seg &y) {
        if (x.c != y.c) return x.c < y.c;
        return x.d < y.d;
    });
    for (int i = 0; i < tot; i++) if (v[i].id >= 0) pos0[v[i].id] = i;

    // 复制一份后「跨半区」会出现包含关系，所以不能取最大下标，
    // nxt[i] = 满足 c_j <= d_i 的所有 j 中 d_j 最大者（前缀最大值下标）
    {
        static int cs[2 * MAXN], pmIdx[2 * MAXN];
        for (int i = 0; i < tot; i++) cs[i] = v[i].c;
        pmIdx[0] = 0;
        for (int i = 1; i < tot; i++)
            pmIdx[i] = (v[i].d > v[pmIdx[i - 1]].d) ? i : pmIdx[i - 1];
        for (int i = 0; i < tot; i++) {
            int p = (int)(upper_bound(cs, cs + tot, v[i].d) - cs) - 1;
            nxt[i] = (p < 0) ? i : pmIdx[p];
        }
    }
    for (int i = 0; i < tot; i++) up[0][i] = nxt[i];
    for (int k = 1; k < LOG; k++)
        for (int i = 0; i < tot; i++) up[k][i] = up[k - 1][up[k - 1][i]];

    for (int i = 0; i < n; i++) {
        int st = pos0[i];
        int target = v[st].c + M;
        int cur = st, ans = 1;
        for (int k = LOG - 1; k >= 0; k--) {
            int j = up[k][cur];
            if (v[j].d < target && j != cur) { cur = j; ans += (1 << k); }
        }
        ansArr[i] = ans + 1;
    }
    for (int i = 0; i < n; i++) printf("%d%c", ansArr[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
