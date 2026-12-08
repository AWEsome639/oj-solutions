// UOJ #136 【UER #3】开学前的作文
//
// 目标位移 a = m-1 次 →，b = n-1 次 ↓（其余方向只会抵消，不参与最优解）。
// 只有 ↑↓←→ 是"物理按键"，Fn 重放最近两个物理按键（不进入历史），
// 因此 Fn 在某个位置产生的位移向量只可能是：
//   历史 (R,R) -> (2,0)   (D,D) -> (0,2)   (R,D)/(D,R) -> (1,1)   其它含 ↑/← 更差
// 设物理键 k 个、Fn 共 T 次，则 a+b = k + 2T -> 代价 k+T = (a+b) - T，
// 即"最大化 Fn 次数"。分类（x=(1,1) 组数, y=(2,0) 组数, z=(0,2) 组数）：
//   k_R = a-2y-x >= 0, k_D = b-2z-x >= 0
//   y>0 需 k_R>=2（要有相邻 RR），z>0 需 k_D>=2，x>0 需 k_R>=1 且 k_D>=1
// 故 T = x + h(a-x) + h(b-x)，h(t)=max(0, floor((t-2)/2))；
// 又 T(x+2) >= T(x)，最大值只需查 x = lim 与 x = lim-1（lim = min(a-1,b-1)），
// 以及 x=0 的单向分支 h(a)+h(b)。
//
// 附件只有 ex_keyboard*.in/out（无 xxx.h / grader.cpp）=> 标准 IO，需要 main。
#include <cstdio>
#include <algorithm>

typedef long long ll;

// 单向分支里 f 次 Fn 提供 2f 格：k = t-2f 个物理键，要求 k>=2 且 f 最大。
static inline ll h(ll t) { return t >= 4 ? (t - 2) / 2 : 0LL; }

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        ll n, m;
        if (scanf("%lld %lld", &n, &m) != 2) return 0;
        ll a = m - 1;              // 向右步数
        ll b = n - 1;              // 向下步数
        ll best = h(a) + h(b);     // 纯单向 (2,0)/(0,2)
        ll lim = std::min(a - 1, b - 1);   // x>=1 时 k_R,k_D>=1
        if (lim >= 1) {
            for (ll x = std::max(1LL, lim - 1); x <= lim; ++x) {
                ll cand = x + h(a - x) + h(b - x);
                if (cand > best) best = cand;
            }
        }
        printf("%lld\n", a + b - best);
    }
    return 0;
}
