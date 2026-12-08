/* UOJ #522 【美团杯2020】版本答案 —— b 版：同模型，常数优化
 *
 * ===== 模型（与 uoj-522.cpp 完全一致，未改动任何语义）=====
 *   随从皆「圣盾剧毒」。一次攻击：攻击者 / 被攻击者各自独立判定，
 *     有盾 -> 掉盾存活；无盾 -> 死亡。峰哥：某方「当前无盾」的随从，若同方
 *     另有其他随从在刚才这一击掉了盾，则补回圣盾（掉盾者自己不算）。
 *   不变量 1：任一方无盾者至多 1 个。
 *   不变量 2：位置只由「无盾者相对标记者（该方下次出手者）的偏移」决定 ——
 *     C_Z(偏移 0)、C_O(偏移 >0，偏移具体值不影响后续，合一)、C_N(无)。
 *   不变量 3：回合初对方类别只有 2 种可能（它上次出手的确定性类别 / C_N）。
 *   => 每 (a,b) 6 状态，O(nm)。
 *
 * ===== b 版做了什么（只砍常数，不动递推）=====
 *   原版每 (a,b) 走 6 次 evalState，每次重新展开 hitOut 的 2~3 个分支 ×
 *   内层 2~3 个分支，且每个转移都乘一次模逆。b 版把整个 (a,b) 一次手写展开：
 *
 *   (1) 概率分母提到外面。所有转移概率都是 c/(a'b) 的形状（c 是 ≤ 2000 的小
 *       整数）。把 1/(a'b) 整体提出来，内层只用整数累加 bracket，
 *       每状态一次取模。加法的模同态保证「先累加后取模」等价。
 *       溢出界：单项 c*(2+v) ≤ 2000*(p+2) ≈ 2e12，块内最多 3 项 => <1e16 < 2^64。
 *   (2) 合并等价状态。a ≥ 2 时 sa=C_O 与 sa=C_N 的 (a1,sa1) 都是 (a,C_O)，
 *       两者只有「自环项」的处理不同（N 的该项指向同格 O，不是自环）。
 *       => 一次 bracket 同时产出 O 与 N。又 t=1 时该分支的 t2 恒 0 ≠ t，
 *       故 O1 == N1（t=1 无自环）。于是 6 状态只需 4 个累加和，写 5 个数。
 *   (3) 只留两行。原版留 3 行是为 a2 = a-2；但 C_N 类别被击中时人数不变，
 *       Z 组 ha 只给 a2 = a-1，O 组只给 a2 ∈ {a-1, a}，a-2 永不可达。
 *       => 双缓冲两行，行尾无拷贝、无三行轮转。
 *   (4) 列 b = 1 是闭式（t=0 -> 1，t=1 -> 2），整列短路；b == 1 时整题立刻
 *       输出 2（与 n 无关）。a = 1 行直接按闭式初始化。
 *   (5) 模逆仍用线性递推表 1..a+b；1/(1-selfp) 用 1-selfp = 2(a+b-2)/(ab)
 *       闭式（ab*(1/2)*inv[a+b-2]），并把 (1/2)*inv[k] 预成一维表 linv2inv。
 *   (6) 访存：按 b 连续、a 在外，内层只读 prev[b-1], prev[b], cur[b-1], cur[b]。
 *
 * ===== 复杂度 ===== O(nm) 时间，O(max(n,m)) 内存（两行 × 6 状态）。
 */
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <algorithm>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static const int MAXV = 2005;

/* 状态下标 s = sa*2 + t；t = 0 -> 对方是它上次出手的确定性类别(Z 若 b==1，否则 O)
 *                              t = 1 -> 对方是 C_N                                  */
enum { Z0 = 0, Z1 = 1, O0 = 2, O1 = 3, N0 = 4, N1 = 5 };

int main() {
    int N, M;
    ll P;
    if (scanf("%d %d %lld", &N, &M, &P) != 3) return 0;
    /* 题面界：1 <= n,m <= 2000，n+m < p <= 1e9+7，p 质数 */
    assert(N >= 1 && N <= 2000 && M >= 1 && M <= 2000 && (ll)N + M < P);

    int a = max(N, M), b = min(N, M);   /* 随从多的一方先手 */
    const int amax = a, bmax = b;

    /* 列 b == 1：E(a, C_N, 1, C_N) = 2（对方唯一随从被我一击打死，共 2 次进攻）*/
    if (b == 1) { printf("%lld\n", 2 % P); return 0; }

    /* ---- 线性逆元表，覆盖 1..a+b-2（并留余量给小下标）---- */
    static ll invv[2 * MAXV + 16];
    static ll linv2inv[2 * MAXV + 16];  /* linv2inv[k] = (1/2)*inv[k] */
    int need = a + b + 3;               /* 覆盖 inv[a], inv[a-1], inv[b], inv[a+b-2] */
    int lim;
    {   /* 递推只在 i < P 时成立；需要的下标都 < P（因 N+M < P），故截断到 P-1 */
        if ((ll)need >= P) lim = (int)P - 1; else lim = need;
    }
    assert(lim >= a + b - 2 && lim >= 2); /* a+b-2 < P 由 N+M<P 保证 */
    invv[1] = 1 % P;
    for (int i = 2; i <= lim; i++) invv[i] = (P - (P / i) * invv[P % i] % P) % P;
    ll inv2 = invv[2];
    for (int k = 2; k <= lim; k++) linv2inv[k] = inv2 * invv[k] % P;

    /* ---- 双缓冲两行 ---- */
    static ll RA[MAXV * 6], RB[MAXV * 6];
    ll *prv = RA, *cur = RB;   /* prv = 第 a-1 行，cur = 正在写的第 a 行 */

    /* ---- a == 1 行（闭式）：sa=Z 恒 1（它无盾出手，必死，本方空 => 共 1 次进攻）；
     *      sa=O/C_N：a1=1,sa1=C_Z 被打 -> a2=0 => 2；b==1 的 t=0 例外为 1（一击打空）*/
    for (int bb = 1; bb <= bmax; bb++) {
        ll *p = prv + bb * 6;
        ll one = 1 % P, two = 2 % P;
        if (bb == 1) {
            p[Z0] = one; p[Z1] = one;
            p[O0] = one; p[O1] = two;
            p[N0] = one; p[N1] = two;
        } else {
            p[Z0] = one; p[Z1] = one;
            p[O0] = two; p[O1] = two;
            p[N0] = two; p[N1] = two;
        }
    }

    for (int aa = 2; aa <= amax; aa++) {
        ll *c = cur;
        { /* b == 1 列闭式：t=0 -> 1（我方一击打空对方），t=1 -> 2（对方先死一个）*/
            ll *q = c + 6;   /* bb = 1 */
            (void)q;
            c[6 + Z0] = 1 % P; c[6 + Z1] = 2 % P;
            c[6 + O0] = 1 % P; c[6 + O1] = 2 % P;
            c[6 + N0] = 1 % P; c[6 + N1] = 2 % P;
        }
        const ll inva = invv[aa], invm = invv[aa - 1];
        const ll mm1 = aa - 1;    /* m = a-1, 即 Z 组的 ha 人数 */
        const ll aa2 = aa - 2;    /* O 组第三条 ha 分支的分子 */
        const int az = aa - 2;    /* (a-2) 参与 selfk=(a-2)(b-2) */

        for (int bb = 2; bb <= bmax; bb++) {
            const ll invb = invv[bb];
            const ll *pm1 = prv + (bb - 1) * 6, *pb = prv + bb * 6;
            ll *cm1 = c + (bb - 1) * 6, *cb = c + bb * 6;

            /* ================= Z 组 (sa = C_Z)：ha = hitOut(m, C_N) =================
             * (1/m) -> (m, Z) ; ((m-1)/m) -> (m, O)。人数不减，a2 = m = a-1。
             * 分母 ab 提出 => 内层整数 g/t2 = (2+vZ) + (m-1)(2+vO)。
             * hb(hb 分支)：t=0: (1,b-1,t2=0) (1,b-1,t2=1) (b-2,b,t2=0)
             *              t=1: (1,b-1,t2=1) (b-1,b,t2=0)                        */
            const ll g0 = (2 + pm1[Z0]) + (mm1 - 1) * (2 + pm1[O0]);
            const ll g1 = (2 + pm1[Z1]) + (mm1 - 1) * (2 + pm1[O1]);
            const ll h0 = (2 + pb[Z0]) + (mm1 - 1) * (2 + pb[O0]);
            const ll bz0 = g0 + g1 + (bb - 2) * h0;
            const ll bz1 = g1 + (bb - 1) * h0;
            const ll scaleZ = invm * invb % P;      /* 1/(m*b) */
            cb[Z0] = (bz0 % P) * scaleZ % P;
            cb[Z1] = (bz1 % P) * scaleZ % P;

            /* ============ O/N 组 (sa = C_O 或 C_N，共用 a1=a, sa1=C_O) ============
             * ha = (1/a)->(a-1,N) ; (1/a)->(a,Z) ; ((a-2)/a)->(a,O)
             * q(bb,t2) = (2+v[a-1][N,t2]) + (2+v[a][Z,t2])   r = (2+v[a][O,t2])
             * t=0: (1,b-1,0) (1,b-1,1) (b-2,b,0)  <- 最后一条是自环源（a,O,b,0）
             * t=1: (1,b-1,1) (b-1,b,0)           <- 该分支 t2=0 != t => 无自环   */
            const ll qm0 = (2 + pm1[N0]) + (2 + cm1[Z0]);
            const ll rm0 = (2 + cm1[O0]);
            const ll qm1 = (2 + pm1[N1]) + (2 + cm1[Z1]);
            const ll rm1 = (2 + cm1[O1]);
            const ll qb0 = (2 + pb[N0]) + (2 + cb[Z0]);   /* cb[Z0] 由 Z 组先写好 */
            const ll scaleO = inva * invb % P;            /* 1/(a*b) */

            /* --- t = 0：自环项 (a-2)*(2+v[a][O,0]) 先剔除，最后闭式解 --- */
            const ll bex = (qm0 + aa2 * rm0) + (qm1 + aa2 * rm1) + (bb - 2) * qb0;
            const ll Aex = (bex % P) * scaleO % P;            /* 不含自环项的 acc */
            const ll selfk = (ll)az * (bb - 2) % P;           /* (a-2)(b-2) */
            const ll pself = scaleO * selfk % P;              /* selfp */
            const ll iden = ((ll)aa * bb % P) * linv2inv[aa + bb - 2] % P; /* 1/(1-selfp) = ab/2/(a+b-2) */
            ll num = Aex + pself; if (num >= P) num -= P;
            num += pself;         if (num >= P) num -= P;     /* Aex + 2*pself */
            const ll O0v = num * iden % P;
            /* N0 的该分支指向同格 (a,O,b,0)（不是自环），故 += pself*(2+O0) */
            ll N0v = Aex + pself * (O0v + 2) % P;
            if (N0v >= P) N0v -= P;

            /* --- t = 1：无自环，O1 == N1 --- */
            /* 该情况的 b2==b 分支 t2=0，目标是同格 (a,O,b,0)，即上面刚算出的 O0v
             * （原版按 sa 顺序 Z->O->N 保证 O0 先于 O1 写好）。O1 == N1 因两者目标相同。*/
            const ll rb0 = 2 + O0v;
            const ll bo1 = (qm1 + aa2 * rm1) + (bb - 1) * (qb0 + aa2 * rb0);
            const ll O1v = (bo1 % P) * scaleO % P;

            cb[O0] = O0v; cb[N0] = N0v;
            cb[O1] = O1v; cb[N1] = O1v;
        }
        { ll *t = prv; prv = cur; cur = t; }   /* prv = 第 aa 行 */
    }

    printf("%lld\n", prv[bmax * 6 + N1] % P);
    return 0;
}
