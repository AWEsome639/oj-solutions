// LibreOJ #10137 「一本通 4.4 练习 4」跳跳棋   (原题 BZOJ 2144)
//
// 模型转化
// ========
// 棋子无区别，故状态 = 有序三元组 (p<q<r)；用间隙 (u=q-p, v=r-q) 刻画。
// 三类合法跳法（"跳过恰好一颗棋子"）：
//   A) 中间棋子跳过左端: (p,q,r) -> (2p-q, p, r)   间隙 (u, u+v)   跨度 2u+v
//   B) 中间棋子跳过右端: (p,q,r) -> (p, r, 2r-q)   间隙 (v, u+v)   跨度 u+2v
//   C) 端点跳过中间（落点必须不越过另一颗）:
//        u<v: 左端跳中间 (p,q,r) -> (q, 2q-p, r)   间隙 (u, v-u)   跨度 v
//        u>v: 右端跳中间 (p,q,r) -> (p, 2q-r, q)   间隙 (u-v, v)   跨度 u
//        u=v: 2q-p=r、2q-r=p 均被占用 => 无合法端点跳 => 根
// A、B 严格增大跨度；C 严格减小跨度，且 u!=v 时 C 的方向唯一（另一侧落点会越过两颗）。
// ⇒ 每个状态恰有一个"父状态"，图是一棵以"间隙相等"为根的树（森林）。
//
// 收缩即辗转相减（更相减损）：根状态间隙为 (g,g)，g = gcd(u,v)；
// 且 u<v 时连续 k 步等价于 (p,q,r) -> (p+k*u, q+k*u, r)，u>v 时 -> (p, q-k*v, r-k*v)，
// 取 k = (较大者-1)/较小者 可一次跳完同方向整段 ⇒ 深度、第 t 级祖先均 O(log C)（欧几里得）。
//
// 可达 <=> 两状态的根三元组相同；最少步数 = 树上距离 = d1 + d2 - 2*depth(LCA)，
// LCA：先把深度对齐，再二分最小 t 使 anc(s1,t) == anc(s2,t)（"相等"对 t 单调）。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct State {
    ll p, q, r;  // 恒满足 p < q < r
};

static inline void normalize(State &s) {
    if (s.p > s.q) swap(s.p, s.q);
    if (s.q > s.r) swap(s.q, s.r);
    if (s.p > s.q) swap(s.p, s.q);
}

static inline bool same(const State &a, const State &b) {
    return a.p == b.p && a.q == b.q && a.r == b.r;
}

// 沿"收缩"方向连续走一整段，就地修改并返回步数；返回 0 表示已到根（u == v）。
// u<v: k = (v-1)/u。正确性：走 k 步后新间隙为 (u, v-k*u)，而 (v-1)/u 保证 v-k*u ∈ [1,u]，
// 即本方向恰好还有 k 步可走（再走一步就翻向或到根），所以一次跳整段不会越界。
static ll shrinkPhase(State &s) {
    ll u = s.q - s.p, v = s.r - s.q;
    if (u == v) return 0;
    if (u < v) {
        ll k = (v - 1) / u;
        s.p += k * u;
        s.q += k * u;
        return k;
    }
    ll k = (u - 1) / v;
    s.q -= k * v;
    s.r -= k * v;
    return k;
}

// 求根的间隙形态（即根三元组）与深度
static ll rootOf(State s, State &root) {
    ll depth = 0;
    for (;;) {
        ll k = shrinkPhase(s);
        if (k == 0) break;
        depth += k;
    }
    root = s;
    return depth;
}

// 第 t 级祖先（t >= 0）；t 超过深度时停在根。
static State ancestor(State s, ll t) {
    while (t > 0) {
        ll u = s.q - s.p, v = s.r - s.q;
        if (u == v) break;
        if (u < v) {
            ll k = (v - 1) / u;
            // 预算截断（非"静默 clamp"）：调用方保证 t <= depth，
            // 故 k > t 只可能发生在整段末尾，少走 t 步即为精确的第 t 级祖先。
            if (k > t) k = t;
            s.p += k * u;
            s.q += k * u;
            t -= k;
        } else {
            ll k = (u - 1) / v;
            if (k > t) k = t;
            s.q -= k * v;
            s.r -= k * v;
            t -= k;
        }
    }
    return s;
}

// 可达则返回 true 并写入最少步数
static bool solve(State s1, State s2, ll &answer) {
    normalize(s1);
    normalize(s2);

    State r1, r2;
    ll d1 = rootOf(s1, r1);
    ll d2 = rootOf(s2, r2);
    if (!same(r1, r2)) return false;  // 不同树 => 不可达

    ll extra = 0;  // 深度差：先在深的那条上独自走到较浅深度
    if (d1 > d2) {
        extra = d1 - d2;
        s1 = ancestor(s1, extra);
    } else if (d2 > d1) {
        extra = d2 - d1;
        s2 = ancestor(s2, extra);
    }

    ll lo = 0, hi = min(d1, d2);  // 对齐后共同深度；t=hi 时两者都是根，必然相等
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (same(ancestor(s1, mid), ancestor(s2, mid))) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    answer = extra + 2 * lo;
    return true;
}

int main() {
    State s1, s2;
    if (!(cin >> s1.p >> s1.q >> s1.r)) return 0;
    if (!(cin >> s2.p >> s2.q >> s2.r)) return 0;

    ll ans = 0;
    if (!solve(s1, s2, ans)) {
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n" << ans << "\n";
    return 0;
}
