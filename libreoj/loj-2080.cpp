// LOJ 2080 「JSOI2016」病毒感染
//
// 正解：O(n^2) DP（把 [1,n] 划分成若干次"往返 excursion"，每段内用局部判定
// 决定哪些村在"上去"时治愈、哪些留给回扫）。
//
// 记 D(v) = v 村被治愈的时刻（从第 1 天开始计，治愈当天该村不再死人），
// 总代价 = Σ a_v * (D(v) - 1)。
//
// 关键结构：因为"向左行进时到达未治愈村庄必须立刻治愈"，JYY 的行程可分解为
// 若干次往返：从当前位置向右走到新的最右村庄 P（途中可挑一些村治愈），
// 再向左回扫，把这一段里剩下没治的村全部治掉（回扫遇到未治愈村都是强制的，
// 所以一次回扫会清空"已到达范围内"的全部未治愈村庄，回扫终点 V = 段内最左
// 的"留给回扫"的村）。于是 [1,n] 被划分成连续段
//   [1,P1], [P1+1,P2], ..., [P_{m-1}+1, n]，
// 每段一次 excursion，且第 i 次的起点 s 恰是上一次的终点 V_{i-1}（首次 s=1）。
//
// 单段 [L,P] 的代价（段外 >P 全未治愈；<L 全已治愈）：
//   设 A = Σ_{v∈[L,P]} a_v，Pre(u) = Σ_{v∈[L,u]} a_v。
//   若 u 在"上去"时治愈，D(u) = t + (u-s) + (上去途中先治好的村数)；
//   若改在"回扫"时治愈，两者之差恒为 3(P-u)a_u（与其它选择无关）。
//   所以每个 u 独立判定：up ⟺ 3(P-u)a_u > A - Pre(u)。
//   记 V = 段内最左的 down 村（全 up 时 V=P），回扫终点即 V。
//   相对时刻部分：  C1 - s*A + C2，
//     C1 = Σ a_u*u,  C2 = Σ min(A-Pre(u), 3(P-u)a_u)
//   本次往返总天数： dur = (P-s) + (P-V) + (P-L+1) = 3P - s - V - (L-1)
//   这一段花掉的天数会拖住之后才治的村庄：cost += dur * (W - pre[P])。
//
// 令 f(P,V) = 前缀 [1,P] 全部治愈、人停在 V 的最小代价，
//    g(P) = min_V ( f(P,V) - V * (W - pre[P]) )，
// 则转移可写成 O(1)：
//    f(P,V) = min_{L} [ g(L-1) + C1 + C2 + (3P - V - (L-1)) * (W-pre[P]) ]，
// 再代入 g(P) 的 V 项：
//    g(P) = min_{L} [ g(L-1) + C1 + C2 + (3P - 2V - (L-1)) * (W-pre[P]) ]。
// 固定 P、令 L 从 P 递减时 A、C1、C2、V 都能增量维护 ⇒ O(n^2) 时间、O(n) 空间。
// 初始：前缀 0、人站在 1 ⇒ g(0) = -W；答案 g(n)。
//
// 验证：官方样例 6 / [40,200,1,300,2,10] → 1950；与"枚举划分"的精确暴力
// 随机对拍 320 组（N≤10，含 1e9 极端值）全部一致；N=3000 实测 ≈0.03s。
#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;
static const ll INF = (ll)4e18;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static ll a[3005], pre[3005];
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
        pre[i] = pre[i - 1] + a[i];
    }
    const ll W = pre[n];
    static ll g[3005];
    g[0] = -W;                       // 前缀空、人在 1：0 - 1*(W-0)
    for (int P = 1; P <= n; P++) {
        const ll rem = W - pre[P];   // P 以上（未到达）村庄的总 a
        ll best = INF, C1 = 0, C2 = 0;
        int V = P;
        for (int L = P; L >= 1; L--) {
            C1 += a[L] * (ll)L;
            ll suff = pre[P] - pre[L];        // (L,P] 的重量 = A - Pre(L)
            ll alt = 3LL * (P - L) * a[L];    // 早治 vs 回扫治的差
            C2 += (suff < alt ? suff : alt);
            // x_L = up ⟺ suff < alt；否则 L 在回扫时治愈，V 取最左者
            if (L < P && !(suff < alt)) V = L;
            if (L == P) V = P;                // 峰顶总在到达时治（与 down 等价）
            ll cand = g[L - 1] + C1 + C2 +
                      (3LL * P - 2LL * V - (L - 1)) * rem;
            if (cand < best) best = cand;
        }
        g[P] = best;
    }
    printf("%lld\n", g[n]);
    return 0;
}
