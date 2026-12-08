/* UOJ #522 【美团杯2020】版本答案
 *
 * ===== 模型（题面直译；已用 3 种独立实现互检）=====
 *   随从都是「圣盾剧毒」。一次攻击中，攻击者与被攻击者各自独立判定：
 *     有盾 -> 掉盾、存活；无盾 -> 死亡。
 *   峰哥效果：某一方中「当前无盾」的随从，若同方另有其他随从在刚才这次攻击中
 *     掉了盾，则它补回圣盾（掉盾者自己不算「其他随从」，故它不会立刻回盾）。
 *
 *   不变量 1：任一方「无盾随从」至多 1 个 —— 它就是该方最近一次被卷入攻击的
 *     那个随从；掉盾会触发同方其余无盾者回盾，所以不会累积。
 *   不变量 2：位置只在「圆周上相对谁」才有意义。设一方有 k 个存活随从、
 *     标记者 = 该方下一次出手的随从，则状态只需 k 与「无盾随从相对标记者的
 *     偏移是否 = 0」：
 *        C_Z : 无盾者就是标记者（它下次出手时无盾 -> 必死）
 *        C_O : 无盾者偏移 > 0（标记者有盾；出手掉盾后无盾者必然落到偏移 k-1，
 *              所以具体偏移多少完全不影响后续 -> 合一）
 *        C_N : 无盾者不存在（全员有盾）
 *   于是「回合初」状态 = (我方人数 a, 我方类别 sa, 对方人数 b, 对方类别 sb)。
 *   而对方类别在回合初只可能是它自己上次出手后的确定性类别（C_O 当 b>=2、
 *   C_Z 当 b==1），或 C_N（它上次出手把自己那个无盾随从打死了）—— 只需 1 bit。
 *   共 3*2 = 6 个状态 / (a,b)，O(nm)。
 *
 *   同一 (a,b) 内唯一自环出现在 (a,C_O,b,C_O)：我方出手有盾、对方被打掉盾但
 *   没死、对方出手有盾、再打我方时盾落在偏移 0 以外的位置。就地解一元方程，
 *   系数 1-selfp = 2(a+b-2)/(ab)，用线性逆元表 O(1) 求逆。
 *
 * ===== 复杂度 ===== O(nm)；行滚动，内存 O(max(n,m))。
 */
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXV = 2005;
int N, M;                       /* N, M 为读入；a = max, b = min，人多的先手 */
ll P;
static ll invv[2 * MAXV + 16];  /* invv[x] = 1/x mod P */
static ll inv2;                 /* 1/2 mod P */

enum { C_Z = 0, C_O = 1, C_N = 2 };

/* 滚动行：R[0] = 第 a-2 行, R[1] = 第 a-1 行, R[2] = 第 a 行（正在写）
 * 状态下标 k = sa*2 + sbDet；sbDet = 0 -> 对方是确定性类别, 1 -> C_N            */
static ll R[3][MAXV][6];

static inline ll addmod(ll a, ll b) { a += b; if (a >= P) a -= P; return a; }

static inline ll &at(int a2, int b2, int k, int a) {
    if (a2 == a)     return R[2][b2][k];
    if (a2 == a - 1) return R[1][b2][k];
    return R[0][b2][k];                       /* a2 == a-2 */
}

struct Hit { ll pr[3]; int k1[3], s1[3]; int cnt; };

/* 一方（存活 k 个、类别 s）被对面打一下：目标在 k 个存活者中等概率取。
 * 目标是那个无盾者 -> 死；否则掉盾、成为新的无盾者（原无盾者被峰哥补回盾）。*/
static inline Hit hitOut(int k, int s) {
    Hit h; h.cnt = 0;
    ll ik = invv[k];
    if (s == C_Z) {                    /* 无盾者在偏移 0 */
        h.pr[h.cnt] = ik; h.k1[h.cnt] = k - 1; h.s1[h.cnt] = C_N; h.cnt++;         /* 打中它 -> 死 */
        if (k > 1) { h.pr[h.cnt] = (ll)(k - 1) % P * ik % P; h.k1[h.cnt] = k; h.s1[h.cnt] = C_O; h.cnt++; }
    } else if (s == C_O) {             /* 无盾者在偏移 j>0（j 无关） */
        h.pr[h.cnt] = ik; h.k1[h.cnt] = k - 1; h.s1[h.cnt] = C_N; h.cnt++;         /* 打中它 -> 死 */
        h.pr[h.cnt] = ik; h.k1[h.cnt] = k;     h.s1[h.cnt] = C_Z; h.cnt++;         /* 打中偏移 0 -> 新无盾者=标记者 */
        if (k > 2) { h.pr[h.cnt] = (ll)(k - 2) % P * ik % P; h.k1[h.cnt] = k; h.s1[h.cnt] = C_O; h.cnt++; }
    } else {                           /* 全员有盾 */
        h.pr[h.cnt] = ik; h.k1[h.cnt] = k;     h.s1[h.cnt] = C_Z; h.cnt++;
        if (k > 1) { h.pr[h.cnt] = (ll)(k - 1) % P * ik % P; h.k1[h.cnt] = k; h.s1[h.cnt] = C_O; h.cnt++; }
    }
    return h;
}

/* 期望「还需多少次进攻」：轮到我方出手（a, sa），对方（b, sb）。cur = 当前行号 a。*/
static ll evalState(int a, int sa, int b, int sb, int cur) {
    ll acc = 0, selfp = 0;
    int a1, sa1;
    if (sa == C_Z) { a1 = a - 1; sa1 = C_N; if (a1 == 0) return 1 % P; }  /* 我方无盾者出手，必死 */
    else { a1 = a; sa1 = (a == 1 ? C_Z : C_O); }                         /* 掉盾 -> 无盾者落到偏移 a-1 */

    Hit hb = hitOut(b, sb);
    for (int i = 0; i < hb.cnt; i++) {
        ll p1 = hb.pr[i]; int b1 = hb.k1[i], sb1 = hb.s1[i];
        if (b1 == 0) { acc = addmod(acc, p1); continue; }                /* 对方被这一击打空：共 1 次进攻 */
        int b2, sb2;
        if (sb1 == C_Z) { b2 = b1 - 1; sb2 = C_N; }                       /* 对方无盾者出手 -> 自己死 */
        else { b2 = b1; sb2 = (b1 == 1 ? C_Z : C_O); }
        if (b2 == 0) { acc = addmod(acc, p1 * 2 % P); continue; }         /* 对方出手把自己打空：2 次进攻 */

        Hit ha = hitOut(a1, sa1);
        for (int j = 0; j < ha.cnt; j++) {
            ll p2 = ha.pr[j]; int a2 = ha.k1[j], sa2 = ha.s1[j];
            ll pj = p1 * p2 % P;
            if (a2 == 0) { acc = addmod(acc, pj * 2 % P); continue; }     /* 我方被打空 */
            int sbDet2 = (sb2 == C_N) ? 1 : 0;
            int k2 = sa2 * 2 + sbDet2;
            if (a2 == a && b2 == b && k2 == sa * 2 + ((sb == C_N) ? 1 : 0)) {
                selfp = addmod(selfp, pj);                                /* 自环：2 次进攻后回到同态 */
            } else {
                acc = addmod(acc, pj * ((2 + at(a2, b2, k2, cur)) % P) % P);
            }
        }
    }
    if (selfp == 0) return acc;
    /* E = acc + selfp*(2 + E)  ->  E = (acc + 2*selfp) / (1-selfp)，
     * 1-selfp = 2(a+b-2)/(ab)  =>  1/(1-selfp) = ab*inv2*inv[a+b-2] */
    ll num = addmod(acc, selfp * 2 % P);
    ll iden = (ll)a % P * ((ll)b % P) % P * inv2 % P * invv[a + b - 2] % P;
    return num % P * iden % P;
}

int main() {
    if (scanf("%d %d %lld", &N, &M, &P) != 3) return 0;
    /* 超限即 abort（题面：1<=n,m<=2000, n+m<p<=1e9+7, p 为质数）*/
    assert(N >= 1 && N <= 2000 && M >= 1 && M <= 2000 && (ll)N + M < P);
    int a = max(N, M), b = min(N, M);       /* 随从多的一方先手 */
    assert(a + b - 2 < 2 * MAXV + 16);      /* 逆元表下标上界 */
    int lim = a + b + 3;
    if (lim > 2 * MAXV + 8) lim = 2 * MAXV + 8;
    invv[1] = 1 % P;
    for (int i = 2; i <= lim; i++) invv[i] = (P - (P / i) * invv[P % i] % P) % P;
    inv2 = invv[2];

    memset(R, 0, sizeof(R));
    for (int i = 1; i <= a; i++) {
        for (int j = 1; j <= b; j++) {
            for (int si = 0; si < 3; si++) {                 /* 顺序 Z, O, N：保证同层依赖已算好 */
                int sa = (si == 0 ? C_Z : (si == 1 ? C_O : C_N));
                for (int t = 0; t < 2; t++) {
                    int sbDet = t;
                    int sb = (sbDet == 1) ? C_N : (j == 1 ? C_Z : C_O);
                    R[2][j][sa * 2 + sbDet] = evalState(i, sa, j, sb, i);
                }
            }
        }
        for (int j = 0; j <= b; j++) for (int k = 0; k < 6; k++) {
            R[0][j][k] = R[1][j][k];
            R[1][j][k] = R[2][j][k];
        }
    }
    printf("%lld\n", R[1][b][C_N * 2 + 1] % P);
    return 0;
}
