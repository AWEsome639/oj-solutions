// UOJ #423 【集训队作业2018】万圣节的积木
// 标准 IO。稳定判定用 2*重心 的有理数比较（整数，无浮点）。
//
// 模型：把 n 层自顶向下切成若干连续段，按「自底向上」搭建，中间形态恰为若干后缀
// [p, n]。任一中间形态稳定 + 最终塔稳定（题面保证）是充要条件；而「每段自身稳定」
// 的约束是该段对应后缀稳定约束的子集，故只需求所有合法分点 p 满足「后缀 [p,n] 稳定」。
// 于是：good(u) (u=p-1) = 对所有 k>u： 2L_{k+1} <= slope(P_u,P_k) <= 2R_{k+1}，
// 其中 P_u = (A_u, B_u)，A_u=sum w，B_u=sum w*(L+R)，斜率即 2*几何重心。
// 每个 k 给出两条直线（斜率 2L / 2R，过 P_k），要求 B_u 落在 [下包络, 上包络] 内：
// 从 u=n-1 往下扫，动态插入直线，用两棵离散 Li Chao 树（点集为 x=A_u）在线问值。
// 答案：合法分点集合上的「最小化最大段长」——二分 D + 贪心跳到最远的合法分点。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <climits>

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 100005;
static const lll NEG_INF = -((lll)1 << 120);

static int n;
static ll Lv[MAXN], Rv[MAXN];
static ll PA[MAXN], PB[MAXN];   // PA[u]=W(1..u), PB[u]=W(1..u)*2*center
static char good_[MAXN];
static int nxtGood[MAXN];

struct LiChao {
    int m;
    ll mm[4 * MAXN];
    ll bb[4 * MAXN];
    unsigned char has[4 * MAXN];

    void init(int m_) {
        m = m_;
        std::memset(has, 0, sizeof(unsigned char) * (size_t)(4 * m_ + 4));
    }
    static lll val(ll s, ll t, ll x) { return (lll)s * (lll)x + (lll)t; }

    void add(ll s, ll t, int node, int l, int r) {
        int mid = (l + r) >> 1;
        if (!has[node]) {
            has[node] = 1;
            mm[node] = s;
            bb[node] = t;
            return;
        }
        bool lf = val(s, t, PA[l]) > val(mm[node], bb[node], PA[l]);
        bool mf = val(s, t, PA[mid]) > val(mm[node], bb[node], PA[mid]);
        if (mf) {
            std::swap(s, mm[node]);
            std::swap(t, bb[node]);
        }
        if (l == r) return;
        if (lf != mf) add(s, t, node << 1, l, mid);
        else add(s, t, node << 1 | 1, mid + 1, r);
    }
    void add(ll s, ll t) {
        if (m > 0) add(s, t, 1, 0, m - 1);
    }

    lll qry(int idx, int node, int l, int r) const {
        lll res = has[node] ? val(mm[node], bb[node], PA[idx]) : NEG_INF;
        if (l == r) return res;
        int mid = (l + r) >> 1;
        lll o;
        if (idx <= mid) o = qry(idx, node << 1, l, mid);
        else o = qry(idx, node << 1 | 1, mid + 1, r);
        return o > res ? o : res;
    }
    lll qry(int idx) const { return qry(idx, 1, 0, m - 1); }
};

static LiChao upTree;   // max of (B_k + 2R_{k+1} (x - A_k))  -> 需 B_u >= 它
static LiChao dnTree;   // max of (-B_k - 2L_{k+1} (x - A_k)) -> 需 B_u <= -它

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;
    for (int i = 1; i <= n; i++) {
        long long a, b;
        if (scanf("%lld %lld", &a, &b) != 2) return 0;
        Lv[i] = a;
        Rv[i] = b;
    }
    PA[0] = 0;
    PB[0] = 0;
    for (int i = 1; i <= n; i++) {
        ll w = Rv[i] - Lv[i];
        ll s = Rv[i] + Lv[i];
        PA[i] = PA[i - 1] + w;
        PB[i] = PB[i - 1] + w * s;
    }

    upTree.init(n);
    dnTree.init(n);

    for (int u = n - 1; u >= 0; u--) {
        int k = u + 1;                 // 需要加入的边 k 对应第 k+1 块
        if (k <= n - 1) {
            ll sL = 2 * Lv[k + 1];
            ll sR = 2 * Rv[k + 1];
            ll tR = PB[k] - sR * PA[k];
            ll tL = PB[k] - sL * PA[k];
            upTree.add(sR, tR);
            dnTree.add(-sL, -tL);
        }
        lll up = upTree.qry(u);
        lll dn = -dnTree.qry(u);
        good_[u] = (up <= (lll)PB[u] && (lll)PB[u] <= dn) ? 1 : 0;
    }

    nxtGood[0] = good_[0] ? 0 : -1;
    for (int i = 1; i < n; i++)
        nxtGood[i] = good_[i] ? i : nxtGood[i - 1];

    int lo = 1, hi = n, ans = n;
    while (lo <= hi) {
        int D = (lo + hi) >> 1;
        bool ok = true;
        int cur = 0;
        while (cur + D < n) {
            int j = nxtGood[cur + D];
            if (j <= cur) { ok = false; break; }
            cur = j;
        }
        if (ok) { ans = D; hi = D - 1; }
        else lo = D + 1;
    }
    printf("%d\n", ans);
    return 0;
}
