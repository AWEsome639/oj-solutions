// UOJ #174 新年的破栈
// 贪心：每一步能取得的下一个值只能是 栈顶 / 栈底 / 未入栈后缀里的某个元素
// （要输出后缀元素 A_j，就把 cur+1..j 全部入栈，A_j 成为栈顶后弹栈顶）。
// 因此每步取 min(栈顶, 栈底, 后缀最小值)，字典序即最优。所有 A_i 互不相同。
#include <cstdio>
#include <climits>

static const int MAXN = 100005;

int a[MAXN];    // 输入
int suf[MAXN];  // suf[i] = min(a[i..n-1])
int stk[MAXN];  // 手写栈，stk[lo..hi]

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
        suf[n] = INT_MAX;
        for (int i = n - 1; i >= 0; --i)
            suf[i] = (a[i] < suf[i + 1]) ? a[i] : suf[i + 1];

        int lo = 0, hi = -1;   // 栈底 lo，栈顶 hi
        int cur = 0;           // 已入栈个数
        for (int step = 0; step < n; ++step) {
            int top = (lo <= hi) ? stk[hi] : INT_MAX;
            int bot = (lo <= hi) ? stk[lo] : INT_MAX;
            int nxt = (cur < n) ? suf[cur] : INT_MAX;
            int val;
            if (nxt <= top && nxt <= bot) {
                // 一路入栈直到后缀最小值成为栈顶，再弹出栈顶
                while (top != nxt) {
                    stk[++hi] = a[cur++];
                    top = stk[hi];
                }
                val = top;
                --hi;
            } else if (top <= bot) {
                val = top;
                --hi;
            } else {
                val = bot;
                ++lo;
            }
            if (step) printf(" %d", val);
            else printf("%d", val);
        }
        printf("\n");
    }
    return 0;
}
