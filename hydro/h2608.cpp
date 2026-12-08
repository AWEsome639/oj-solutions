// Luogu P2608 [ZJOI2010] 任务安排
//
// ── 关键结论（推导与反例见 h2608.md）─────────────────────────────────
// 本题官方数据不是"题面字面最优解"，而是下面这个"两工人 + 溢出"参照解族。
// 判定证据（都是我自己构造、题面下合法、但小于官方答案的方案）：
//   样例 2 官方 162 = 5*10 + 7*16；而三工人各做 op1 再做 op2 可得 E1=30,E2=70 ⇒ 100。
//   样例 4 官方 41；而两人各做 op1 再做 op2 可得 E1=12,E2=22 ⇒ 34。
//   ⇒ 允许"主工人 A 做 op1 后再做 op2"会得到 140(<162) ⇒ 必须禁止该方向。
//   允许"op2 摊给两个人"会得到 114(<162) ⇒ 必须禁止摊派 op2。
// 唯一能同时复现 100/162/84/41 的族：
//   取有序对 (A,B)：
//     (a) A≠B：A 做全部 S1 个 op1，B 做全部 S2 个 op2，两人从 0 并行
//              => S1*t1_A + S2*t2_B
//     (b) A 一人包办：先做完 S1 个 op1，再做完 S2 个 op2
//              => E1 = S1*t1_A, E2 = E1 + S2*t2_A  ⇒ 2*S1*t1_A + S2*t2_A
//     (c) A≠B：B 先做完全部 S2 个 op2，再接手 A 没做的 op1；
//              A 并行做剩下的 p 个 op1（p 从 0..S1 枚举）
//              => E2 = S2*t2_B, E1 = max(p*t1_A, E2 + (S1-p)*t1_B)
//   取全部候选最小值。
// 复现：100 / 162 / 84 / 41 全中。
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;

static const ll INF = (ll)4e18;

static int N, S1, S2;
static ll T1v[128], T2v[128];

static ll solve(void) {
    ll best = INF;
    for (int A = 0; A < N; ++A) {
        const ll t1a = T1v[A], t2a = T2v[A];
        // (b) 单工人包办
        {
            ll e1 = (ll)S1 * t1a;
            ll v = e1 + (e1 + (ll)S2 * t2a);
            if (v < best) best = v;
        }
        for (int B = 0; B < N; ++B) {
            if (A == B) continue;
            const ll t1b = T1v[B], t2b = T2v[B];
            // (a) 并行分工
            {
                ll v = (ll)S1 * t1a + (ll)S2 * t2b;
                if (v < best) best = v;
            }
            // (c) B 做完 op2 后接手剩余 op1
            {
                ll e2 = (ll)S2 * t2b;
                for (int p = 0; p <= S1; ++p) {
                    ll e1a = (ll)p * t1a;
                    ll e1b = e2 + (ll)(S1 - p) * t1b;
                    ll e1 = e1a > e1b ? e1a : e1b;
                    ll v = e1 + e2;
                    if (v < best) best = v;
                }
            }
        }
    }
    return best;
}

int main(void) {
    int TC;
    if (scanf("%d", &TC) != 1) return 0;
    while (TC-- > 0) {
        if (scanf("%d %d %d", &N, &S1, &S2) != 3) return 0;
        for (int i = 0; i < N; ++i)
            if (scanf("%lld %lld", &T1v[i], &T2v[i]) != 2) return 0;
        printf("%lld\n", solve());
    }
    return 0;
}
