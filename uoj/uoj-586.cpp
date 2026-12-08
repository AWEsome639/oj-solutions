// UOJ #586 【ZJOI2020】序列
// 提交形态：标准 IO（非交互、无 SPJ）。官方附件 attachment.zip 里只有
// ex_seq1.in/ans、ex_seq2.in/ans 两组样例数据，没有 grader / checker / interactor，
// 因此按普通标准输入输出交即可。
//
// 做法（O(n) 贪心，从左往右增量）：
//   记 c = 能向右延伸到当前位置的“直线”（区间全体减一）条数，
//      x = 能延伸到当前位置的“跳线”（同奇偶位减一）条数，
//      y = 能延伸到下一位置的跳线条数（奇偶性不同）。
//   处理 a[i]：
//     1) 若 c+x > a[i]，必须砍掉 t=c+x-a[i] 条线；用“反悔 + 免费线”技巧：
//        把 c、x 各减 t，同时把答案先减去 t（这 t 条线可以在 c/x 间任选类型），
//        若 t 超过 c 或 x 就先各自削到合法范围（等价于直接丢掉对应种类的线）。
//     2) 剩下的空位都要新开操作，代价 a[i]-c-x。
//     3) 新开的操作优先做成直线：能继续承接 a[i+1] 的余量
//        d = min(新开数, max(a[i+1]-c-y, 0))，其余做成跳线（只能跳到 i+2）。
//     4) 处理完把 x 和 y 互换（跳线只能隔一格延伸）。
#include <cstdio>
#include <algorithm>
#include <utility>

typedef long long ll;
static const int MAXN = 100005;

int n;
ll a[MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);

        ll ans = 0, c = 0, x = 0, y = 0;  // 直线 / 同奇偶跳线 / 异奇偶跳线
        for (int i = 1; i <= n; ++i) {
            if (c + x > a[i]) {           // 经过 i 的线太多，必须截断
                ll t = c + x - a[i];
                if (t > c) { x -= t - c; t = c; }
                if (t > x) { c -= t - x; t = x; }
                x -= t; c -= t; ans -= t; // 这 t 条等价于“免费”新开，先退还代价
            }
            ll t = a[i] - c - x;          // 必须新开的操作数
            ans += t;
            if (i < n) {                  // 新开操作分配类型：直线优先
                ll d = std::min(t, std::max(a[i + 1] - c - y, 0LL));
                c += d;
                x += t - d;
            }
            std::swap(x, y);              // 跳线只能隔一格延伸
        }
        printf("%lld\n", ans);
    }
    return 0;
}
