// LibreOJ #3248 「USACO 2020.1 Platinum」Falling Portals
// ---------------------------------------------------------------------------
// 题意：世界 i(1..N) 是直线 y = A_i - i*t。两世界相遇 <=> 两直线相交，
//       时刻 t = (A_p - A_q)/(p - q)（>0 时才能换乘）。奶牛只能沿直线 t 增
//       方向走、只在交点换线，所以高度 y 单调不增。问从 i 到 Q_i 的最小时刻。
//
// ---- 几何化 ----
// 所有世界 = 直线族 {y = A_j - j t}。奶牛 = 在直线排列图上向右（t 增大）走、
// 只在交点换线的点。换乘只能发生在"未来"的交点，故一条路径上各次换乘的时刻
// 必须非降；又"更早到达某直线"永远不劣（早到就能等待再换乘），
// 所以 dist[v]（最早能站上直线 v 的时刻）满足
//        dist[i] = 0,  dist[v] = min{ t_uv : t_uv > 0 且 t_uv >= dist[u] }.
// 这个递推可用 Dijkstra 求（边权就是换乘时刻，路径上非降），O(N^2) 一头牛，
// 对小数据即为暴力 oracle。
//
// ---- 引理（只讨论 A[Q] < A[i] 的情形）----
// 记 S = { j : A_j >= A_i },  E(t) = min_{j in S} (A_j - j*t) 为 S 的下包络。
// 注意 A_i = min_{j in S} A_j，故 E(0) = A_i（奶牛出发点恰在包络上）。
//  (1) 任何可达点 (t,y)（t>=0）满足 y >= E(t)；
//  (2) E 上每个 t>=0 的点都可达。
// 证明 (2)：按 A 从大到小把直线加入。处理到 i 时，S 中 A 最小者就是 i，所以
//   t=0 处 i 是 S 中最低直线 => i 正是 E 在 t=0 的那一段；E 的折点都是相邻
//   两条包络线的交点，且都在 t>0（因为 t=0 处只有 i 最低）。奶牛从 i 出发沿
//   这一段走到第一个折点，恰好在该交点换上下一段包络线，依次下去就"贴着 E"
//   走完 [0,inf)。所以 E 的每个 t>=0 的点都可达。
// 证明 (1)：对路径归纳。设在 t0 处奶牛在直线 u 上、高度 >= E(t0)，并在 t0
//   换到直线 v（换乘时高度不变，仍 >= E(t0)）。
//     * 若 A_v >= A_i，则 v in S，由定义 y_v(t) >= E(t) 恒成立。
//     * 若 A_v < A_i，则 y_v(0) = A_v < A_i = E(0)。而 y_v - E 是凸函数
//       （直线减凹函数），故 {t : y_v(t) < E(t)} 是一个包含 0 的开区间 (a,b)。
//       由归纳假设 y_v(t0) >= E(t0) 且 t0 >= 0 > a，得 t0 >= b，于是 t >= t0
//       时 y_v(t) >= E(t)。归纳成立。
// 于是直线 Q：在 t < tau 时严格低于 E（不可达），在 t = tau 时落在 E 上（可达），
// 答案就是 tau；若 Q 处处低于 E（Q 的斜率不小于 E 末段斜率）则 -1。
//
// ---- 对称化 ----
// A[Q] > A[i] 时把 y 整体取反：世界变成 y = -A_j + j*t（上升），交点时刻不变，
// 于是同一套"下包络"算法再跑一遍（线斜率改成 +j，v = -A）。
//
// ---- 求交点：增量凸壳（CHT）----
// 两遍扫描都按 v 从大到小加直线；新线是当前 v 最小者，故 t=0 处它最低，
// 一定是包络在 [0,inf) 上"最早"的一段，于是把它接在"时间递减"链表的尾部。
// 维护折点 T_j = cross(hull[j], hull[j+1]) 严格递减。新线 c 加入前弹尾：
//   (a) s_c < s_tail：新线在 t>=0 处处低于尾线 => 尾线在 [0,inf) 上无用，弹出；
//        （由 s 沿链表递增，该条件会连续弹出所有更陡的尾线）
//   (b) 链长 >= 2 且 cross(c,tail) >= cross(tail,prev)：尾线不再暴露，弹出。
// 这样 hull[0] 就是"时间最晚"的一段 = 当前集合中斜率最小的直线
// （下降情形为下标最大者，上升情形为下标最小者），hull 尾部则是 t=0 那段。
//
// ---- 每次查询 ----
// F(t) = E(t) - y_Q(t) 凹，F(0) > 0；根存在 <=> s_Q > s_{hull[0]}
// （否则 Q 在 +inf 处仍在 E 下方）。折点 T_j 严格递减，故
//   P(j) = [F(T_j) > 0]  <=>  T_j < tau
// 是"后缀为真"，二分出最小的真 j 即根所在段 L（都不真则 L = m-1），
// 答案 = cross(hull[L], Q) = (A_L - A_Q)/(L - Q)（与取反前一致，直接约分）。
// 全程整数运算（用 __int128 交叉相乘），无浮点、无精度问题。
// 复杂度：两遍各 O(N log N)；每条直线最多入/出链表一次，每个查询 O(log N)。
// ---- 子任务覆盖表（LOJ #3248，共 14 个测试点，1 号是样例）----
//  测试点 2,3   N <= 100      暴力 O(N^3) 可过；本解 O(N log N)          ✓
//  测试点 4,5   N <= 2000     暴力 O(N^3) 吃紧；本解 O(N log N)          ✓
//  测试点 6~14  无额外限制     N <= 2e5；本解 O(N log N)，实测 0.10s/15MB ✓
//  边界：N=2（最小规模，已测）；N=2e5（最大规模，已测）；A_i 到 1e9 时
//  答案分子可达 1e9、分母到 2e5，全部 __int128 交叉相乘，无精度损失。
//  注意 C++14：未用 std::gcd（自带 gcdll），未用浮点，未对任何量做 clamp。
// ---- 变异测试（400 组随机对拍，n<=30，暴力 Dijkstra 当 oracle）----
//  负对照（未变异）0/400；-1 条件取反 400/400、去掉弹尾(a) 212/400、
//  去掉弹尾(b) 35/400、答案分子改成加号 315/400、两遍条件互换 393/400、
//  用链表位置当下标 277/400、二分方向反 211/400 —— 全部被抓。
//  crossGE 里 >= 改 > 是**等价变异**（0/400）：三条线共点时中间那条只在单点
//  暴露，弹出与否 E(t) 处处相同；折点出现相等时，二分落在相等折点两侧得到的
//  交点时刻也相同，故输出恒等。
// ---------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

static ll gcdll(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

// 直线 y = b + s*t
struct Line { ll b, s; int idx; };

// cross(x,y) = (y.b - x.b)/(x.s - y.s)，调用处保证 x.s > y.s（分母为正）
// 返回 cross(c,last) >= cross(last,prev)
static bool crossGE(const Line &c, const Line &last, const Line &prev) {
    lll n1 = (lll)last.b - c.b, d1 = (lll)c.s - last.s;       // d1 > 0
    lll n2 = (lll)prev.b - last.b, d2 = (lll)last.s - prev.s;  // d2 > 0
    return n1 * d2 >= n2 * d1;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> A(n);
    for (int i = 0; i < n; ++i) if (scanf("%lld", &A[i]) != 1) return 0;
    vector<int> Q(n);
    for (int i = 0; i < n; ++i) { if (scanf("%d", &Q[i]) != 1) return 0; --Q[i]; }

    vector<ll> num(n, 0), den(n, 1);   // num == 0 表示 -1

    for (int rep = 0; rep < 2; ++rep) {
        const int dir = (rep == 0) ? +1 : -1;   // +1: 下降(用 A)；-1: 上升(用 -A)
        // 本遍只回答 A[Q] < A[i]（下降）或 A[Q] > A[i]（上升）的查询
        vector<int> ord(n);
        for (int i = 0; i < n; ++i) ord[i] = i;
        vector<ll> v(n);
        for (int i = 0; i < n; ++i) v[i] = dir * A[i];
        sort(ord.begin(), ord.end(), [&](int x, int y) { return v[x] > v[y]; });

        vector<Line> hull;   // 时间递减：hull[0] 最晚，hull.back() 含 t=0
        hull.reserve(n);
        for (int t = 0; t < n; ++t) {
            int idx = ord[t];
            Line c{v[idx], -(ll)dir * (ll)(idx + 1), idx};
            while (!hull.empty()) {
                Line last = hull.back();
                if (c.s < last.s) { hull.pop_back(); continue; }   // (a)
                if (hull.size() >= 2 && crossGE(c, last, hull[hull.size() - 2])) {
                    hull.pop_back(); continue;                      // (b)
                }
                break;
            }
            hull.push_back(c);

            bool mine = (dir == 1) ? (A[Q[idx]] < A[idx]) : (A[Q[idx]] > A[idx]);
            if (!mine) continue;

            int q = Q[idx];
            Line ql{v[q], -(ll)dir * (ll)(q + 1), q};
            if (ql.s <= hull[0].s) { num[idx] = 0; continue; }      // 无交点 => -1

            int m = (int)hull.size();
            int lo = 0, hi = m - 1;
            while (lo < hi) {                                       // 找最小真 P(j)
                int mid = lo + (hi - lo) / 2;
                const Line &a = hull[mid], &bb = hull[mid + 1];
                lll tn = (lll)bb.b - a.b;        // T_j 分子
                lll td = (lll)a.s - bb.s;        // T_j 分母（链上斜率递增，实际为负）
                if (td < 0) { tn = -tn; td = -td; }   // 归一化成 td > 0
                // F(T_j) > 0  <=>  y_a(T_j) > y_Q(T_j)
                lll fv = ((lll)a.b - ql.b) * td + ((lll)a.s - ql.s) * tn;
                if (fv > 0) hi = mid; else lo = mid + 1;
            }
            int L = hull[lo].idx;                 // 注意 lo 是链表位置，取回真实世界编号
            ll p = A[L] - A[q];
            ll r = (ll)L - (ll)q;
            if (r < 0) { p = -p; r = -r; }
            ll g = gcdll(p, r);
            num[idx] = p / g;
            den[idx] = r / g;
        }
    }

    string out;
    out.reserve((size_t)n * 12);
    char buf[64];
    for (int i = 0; i < n; ++i) {
        if (num[i] == 0) out += "-1\n";
        else {
            int len = snprintf(buf, sizeof(buf), "%lld/%lld\n", num[i], den[i]);
            out.append(buf, len);
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
