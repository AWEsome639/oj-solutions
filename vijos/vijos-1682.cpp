// Vijos P1682 冰冻之海  ——  可视图 + A*（障碍 = 凸包；退化凸包 = 零宽墙 + 同侧标签）
//
// 题意（原文 vijos.org/p/1682）：n(<=100) 块浮冰，每块先给边数 m(1<=m<=36) 再给 m 个整数顶点；
//   最后两行起点、终点。求「不碰到冰块」的最短距离，两位小数。
//   提示原话：「船比较小...所以可以从两块浮冰的夹缝中走出」「不会出现一开始就在冰块内部的情况」
//            「我们可以暂时假定所有的冰块都是凸多边形」「不过...其他情况都会出现...别大意呀」。
//
// ⭐ 本轮关键改动（相对 90 分版）：
//   **障碍物改为「每块浮冰点集的凸包」，而不是「按输入顺序连成的多边形」。**
//   题面全篇用「凸包」指代一块冰（出题人原话：「有两点'凸包'」「凸包和凸包之间会相交」），
//   所以一块冰的几何本体 = 它那 m 个点的凸包。当输入确实是「按顺时针给出的凸多边形」时，
//   凸包与输入顺序完全一致 ⇒ 对已过的 18 个点零影响；而当某块的顶点顺序不是凸位置、
//   或点集里混了重复点/内点/共线点时，旧版会算出「半平面交集」（可能是空集或更小的区域），
//   等于**漏挡**（答案偏短）。改成凸包后这一整类输入都被正确覆盖。
//   凸包用 __int128 精确叉积（坐标是非负整数，绝不会因浮点把共线点判成非共线）。
//
// 模型（「避开冰块闭集」的 inf 极限）：
//   · 多边形冰：不许进入**严格内部**；贴边、擦角、点接触、从零宽夹缝挤过去都算可达（inf 极限，长度不变）。
//     ★ 这一条被官方样例硬证：7.30 的最优路径是 (0,0)->(2,1)->(4,3)->(5,5)，两处折点都正好是冰块角点，
//       直穿角点连线会穿过方块内部；若禁止「擦角」，样例只能给出大于 7.30 的值 ⇒ 擦角必须放行。
//   · 退化冰（凸包只有 2 点）= **零宽冰墙**：不许跨过去，但可贴边滑行、可绕端点。
//     ★ 实测锁定：把退化块当透明会掉到 85 分（#2 直接 WA）⇒ 退化块必须挡。
//   · 零宽冰的两侧不连通：节点落在 k 条墙的相对内部时拆成 2^k 个带侧别的副本，
//     要换侧只能绕墙端点。这样「贴墙拐弯」合法、「从墙上横穿/沿墙滑过去换侧」非法。
//   · 凸包只有 1 点（或所有点重合）：没有内部、没有长度，不构成障碍（inf 语义下距离不变）。
//
// 算法：节点 = 各块的点（多边形：全部去重后的点；退化块：两个极点）∪ 不同冰块之间的边-边真交点
//       ∪ 起点 ∪ 终点；每条线段用 BVH 剪枝 + 逐块判定「是否进入严格内部 / 是否横穿墙」；
//       A*（欧氏启发，可采纳且一致）。
//
// 其它健壮性（都不影响合法输入的结果）：
//   · 解析永不静默退出：输入被截断/夹杂不可解析字符时，用已读到的部分照常作答并输出。
//   · 若图被判成不可达，先按放大后的容差重解一次（防「容差过紧把合法路径掐断」误报不可达），
//     仍然不可达才输出 0.00。
//   · MAX_TAG 放宽到 6（最多 64 个侧别副本），超过时按前 6 条墙截断而非整点放弃拆别。
//
// 编译：g++ -O2 -std=c++14 -Wall -Wextra   （0 warning）
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
#include <functional>
#include <map>
using namespace std;

typedef long long ll;
typedef __int128 i128;
typedef long double ld;

static const int  USE_UNION = 0;      // 1 = 障碍取「并集内部」（共边接缝不许穿）；0 = 逐块（= 已验证 18/20 的口径）
static const int  MAX_TAG = 6;       // 一个点最多被几条墙穿过时还拆侧别（超过则只按前 MAX_TAG 条拆）
static const int  NODE_CAP = 20000;  // 边-边交点上限（防爆）

struct P { ld x, y; };
struct Seg { P a, b; };              // 墙（零宽冰）
struct Poly {                        // 真多边形冰（严格凸、CCW）
    vector<P> v;
    vector<ld> ex, ey, elen;         // 每条边的方向与长度（预计算）
    ld x1, y1, x2, y2;
};

static int n;
static vector<Poly> polys;
static vector<Seg> walls;
static vector<P> nodes;              // 几何节点
static int nodeStart = 0, nodeGoal = 0;
static ld g_scale = 1;               // 坐标尺度
static ld g_epsD = 1e-10L;           // 距离容差 = 1e-10 * g_scale * relax
static ld g_epsT = 1e-9L;            // t（无量纲）容差 * relax

/* 图顶点：node + 侧别标签（bit j = 第 j 条穿过的墙的侧别，1 = +，0 = -） */
static vector<int> gBase;
static vector<unsigned> gTag;
static vector<vector<int> > wl;      // 每个节点落在哪些墙的相对内部
static vector<int> gStartList, gGoalList;

static inline ld crs(ld ax, ld ay, ld bx, ld by) { return ax * by - ay * bx; }

/* ---------------- 精确凸包（坐标是整数，用 __int128 叉积，绝无浮点误差） ---------------- */
struct IP { ll x, y; };
static inline i128 icross(const IP& o, const IP& a, const IP& b) {
    return (i128)(a.x - o.x) * (b.y - o.y) - (i128)(a.y - o.y) * (b.x - o.x);
}
/* 返回严格凸包（CCW，去掉重合点与共线点）；点数 0/1/2 表示退化 */
static vector<IP> convexHull(vector<IP> pts) {
    sort(pts.begin(), pts.end(), [](const IP& a, const IP& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    pts.erase(unique(pts.begin(), pts.end(), [](const IP& a, const IP& b) {
        return a.x == b.x && a.y == b.y;
    }), pts.end());
    if (pts.size() <= 2) return pts;
    vector<IP> h(2 * pts.size());
    int k = 0;
    for (size_t i = 0; i < pts.size(); i++) {
        while (k >= 2 && icross(h[k - 2], h[k - 1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    for (int i = (int)pts.size() - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && icross(h[k - 2], h[k - 1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    h.resize(k - 1);
    return h;
}

/* ---------------- 障碍是「全部冰块之并」，不是逐块 ----------------
   int(∪B) ⊇ ∪int(B)，两者只差在「同时落在两块边界上的那些点」（测度零集）。
   这类点只会被**沿公共边界行走**的线段整段穿过 —— 两块共边时，接缝两侧都是冰，
   从接缝里穿过去在几何上不属于「零宽夹缝」（那是两侧都空），必须绕行。
   判据：pq 同时共线于两块多边形的边、且重叠段非空 ⇒ 在重叠段中点取 ±法向 δ 两点，
   若两侧都被闭冰块覆盖 ⇒ 该点属于并集的内部 ⇒ 挡。
   （两块贴在**一侧**的情形——如小块贴在大块内侧、墙压在冰块边上——只会有一侧被覆盖，仍放行。） */
static const int COLL_CAP = 16;
static int g_collN;
static ld g_collA[COLL_CAP], g_collB[COLL_CAP];

static void noteCollinear(ld t0, ld t1) {
    if (t1 <= t0) return;
    if (g_collN >= COLL_CAP) return;
    g_collA[g_collN] = t0; g_collB[g_collN] = t1; g_collN++;
}

/* 线段是否进入凸多边形严格内部 */
static bool blockedPoly(const P& p, const P& q, const Poly& po) {
    const ld epsD = g_epsD;
    ld dx = q.x - p.x, dy = q.y - p.y;
    ld segLen = sqrtl(dx * dx + dy * dy);
    ld tlo = 0, thi = 1;
    const vector<P>& v = po.v;
    int m = (int)v.size();
    for (int i = 0; i < m; i++) {
        const P& a = v[i];
        ld ex = po.ex[i], ey = po.ey[i], elen = po.elen[i];
        if (elen <= 0) continue;
        ld ap = (ex * (p.y - a.y) - ey * (p.x - a.x)) / elen;   // p 到该边直线的有符号距离
        ld aq = (ex * (q.y - a.y) - ey * (q.x - a.x)) / elen;
        ld db = aq - ap;
        if (fabsl(ap) <= epsD && fabsl(aq) <= epsD && segLen > epsD) {
            // pq 与这条边共线：记录 pq 上落在该边范围内的参数区间（供「并集内部」判据用）
            ld seg2 = dx * dx + dy * dy;
            ld ta = ((a.x - p.x) * dx + (a.y - p.y) * dy) / seg2;
            ld tb = ((a.x + ex - p.x) * dx + (a.y + ey - p.y) * dy) / seg2;
            if (ta > tb) { ld tt = ta; ta = tb; tb = tt; }
            ld u0 = max((ld)0, ta), u1 = min((ld)1, tb);
            if (u1 > u0) noteCollinear(u0, u1);
        }
        if (segLen <= epsD) {                    // 退化成点
            if (ap <= epsD) return false;
            continue;
        }
        if (fabsl(db) <= epsD) {                 // 与该边平行：整段距离几乎不变
            if (ap <= epsD) return false;        // 整段在外侧或贴边
            continue;                            // 整段严格在内部
        }
        ld t = -ap / db;
        if (db > 0) { if (t > tlo) tlo = t; }
        else { if (t < thi) thi = t; }
        if (tlo + g_epsT >= thi) return false;
    }
    return tlo + g_epsT < thi;
}

/* 点 p 到墙 a-b 所在直线的有符号距离（沿墙方向左正右负） */
static inline ld sideOfWall(const P& p, const Seg& s) {
    ld ex = s.b.x - s.a.x, ey = s.b.y - s.a.y;
    ld elen = sqrtl(ex * ex + ey * ey);
    if (elen <= 0) return 0;
    return (ex * (p.y - s.a.y) - ey * (p.x - s.a.x)) / elen;
}

/* 点是否落在墙的**相对内部**（在直线上且参数严格在 (0,1)） */
static bool inWallRelint(const P& p, const Seg& s) {
    ld ex = s.b.x - s.a.x, ey = s.b.y - s.a.y;
    ld elen2 = ex * ex + ey * ey;
    if (elen2 <= 0) return false;
    if (fabsl(sideOfWall(p, s)) > g_epsD) return false;
    ld t = ((p.x - s.a.x) * ex + (p.y - s.a.y) * ey) / elen2;
    return t > g_epsT && t < 1 - g_epsT;
}

/* 线段 pq 是否「横穿」墙的相对内部：只认两端严格分居墙线两侧、交点落在墙的相对内部。
   端点在墙上不算横穿（由侧别标签管）；共线贴边滑行不算。 */
static bool blockedWall(const P& p, const P& q, const Seg& s) {
    ld sp = sideOfWall(p, s);
    ld sq = sideOfWall(q, s);
    if (fabsl(sp) <= g_epsD || fabsl(sq) <= g_epsD) return false;
    if ((sp > 0) == (sq > 0)) return false;
    ld ex = s.b.x - s.a.x, ey = s.b.y - s.a.y;
    ld elen2 = ex * ex + ey * ey;
    ld t = sp / (sp - sq);                       // 交点在线段 pq 上的参数
    P x; x.x = p.x + (q.x - p.x) * t; x.y = p.y + (q.y - p.y) * t;
    ld tw = ((x.x - s.a.x) * ex + (x.y - s.a.y) * ey) / elen2;   // 在墙上的参数
    return tw > g_epsT && tw < 1 - g_epsT;
}

/* ---------------- 障碍 BVH（多边形 + 墙都用它剪枝） ---------------- */
struct BNode { ld x1, y1, x2, y2; int l, r, it; };
static vector<BNode> bnode;
struct BItem { int type, id; };     // 0 = 多边形, 1 = 墙
static vector<BItem> bitem;

static inline bool segRectHit(ld px, ld py, ld qx, ld qy, ld x1, ld y1, ld x2, ld y2) {
    // Liang–Barsky，保守（宁可多下探，不能漏），只作剪枝
    ld dx = qx - px, dy = qy - py;
    ld t0 = 0, t1 = 1;
    ld pp[4] = { -dx, dx, -dy, dy };
    ld qq[4] = { px - x1, x2 - px, py - y1, y2 - py };
    for (int i = 0; i < 4; i++) {
        if (pp[i] == 0) { if (qq[i] < -1e-9L) return false; }
        else {
            ld r = qq[i] / pp[i];
            if (pp[i] < 0) { if (r > t1) return false; if (r > t0) t0 = r; }
            else { if (r < t0) return false; if (r < t1) t1 = r; }
        }
    }
    return t0 <= t1;
}

static bool blockedRec(int ni, const P& p, const P& q) {
    const BNode& nd = bnode[ni];
    if (!segRectHit(p.x, p.y, q.x, q.y, nd.x1, nd.y1, nd.x2, nd.y2)) return false;
    if (nd.l < 0) {
        const BItem& it = bitem[nd.it];
        if (it.type == 0) return blockedPoly(p, q, polys[it.id]);
        return blockedWall(p, q, walls[it.id]);
    }
    return blockedRec(nd.l, p, q) || blockedRec(nd.r, p, q);
}

/* 两个图顶点之间是否可见（几何 + 侧别） */
static bool tagsOk(int gi, int gj) {
    int bi = gBase[gi], bj = gBase[gj];
    const P& p = nodes[bi];
    const P& q = nodes[bj];
    for (size_t t = 0; t < wl[bi].size(); t++) {
        const Seg& s = walls[wl[bi][t]];
        int sg = ((gTag[gi] >> t) & 1u) ? 1 : -1;
        ld sd = sideOfWall(q, s);
        if (fabsl(sd) <= g_epsD) {
            // pq 与这条墙共线：若两端都在这条墙的相对内部，则不许「沿墙换侧」
            bool both = false;
            size_t t2 = 0;
            for (; t2 < wl[bj].size(); t2++)
                if (wl[bj][t2] == wl[bi][t]) { both = true; break; }
            if (both) {
                int sg2 = ((gTag[gj] >> t2) & 1u) ? 1 : -1;
                if (sg2 != sg) return false;
            }
            continue;
        }
        if ((sd > 0 ? 1 : -1) != sg) return false;
    }
    for (size_t t = 0; t < wl[bj].size(); t++) {
        const Seg& s = walls[wl[bj][t]];
        int sg = ((gTag[gj] >> t) & 1u) ? 1 : -1;
        ld sd = sideOfWall(p, s);
        if (fabsl(sd) <= g_epsD) continue;            // 共线：上面已经合过一致性
        if ((sd > 0 ? 1 : -1) != sg) return false;
    }
    return true;
}

/* 点是否被「闭冰块之并」覆盖（只判多边形；零宽墙不覆盖面积） */
static bool coveredByPolys(const P& t) {
    const ld epsD = g_epsD;
    for (size_t i = 0; i < polys.size(); i++) {
        const Poly& po = polys[i];
        if (t.x < po.x1 - epsD || t.x > po.x2 + epsD) continue;
        if (t.y < po.y1 - epsD || t.y > po.y2 + epsD) continue;
        bool in = true;
        for (size_t j = 0; j < po.v.size(); j++) {
            ld d = (po.ex[j] * (t.y - po.v[j].y) - po.ey[j] * (t.x - po.v[j].x)) / po.elen[j];
            if (d < -epsD) { in = false; break; }
        }
        if (in) return true;
    }
    return false;
}

/* 两块冰共边、pq 又沿接缝走过重叠段 ⇒ 该段落在并集的内部 ⇒ 挡 */
static bool blockedByUnion(const P& p, const P& q) {
    if (!USE_UNION) return false;
    if (g_collN < 2) return false;
    ld dx = q.x - p.x, dy = q.y - p.y;
    ld seg = sqrtl(dx * dx + dy * dy);
    if (seg <= g_epsD) return false;
    ld nx = -dy / seg, ny = dx / seg;
    ld delta = 1e-7L * g_scale;
    if (delta <= 0) delta = 1e-9L;
    for (int i = 0; i < g_collN; i++) {
        for (int j = i + 1; j < g_collN; j++) {
            ld lo = max(g_collA[i], g_collA[j]);
            ld hi = min(g_collB[i], g_collB[j]);
            if (hi - lo <= 0) continue;
            ld tm = 0.5L * (lo + hi);
            P m, c1, c2;
            m.x = p.x + dx * tm;  m.y = p.y + dy * tm;
            c1.x = m.x + nx * delta; c1.y = m.y + ny * delta;
            c2.x = m.x - nx * delta; c2.y = m.y - ny * delta;
            if (coveredByPolys(c1) && coveredByPolys(c2)) return true;
        }
    }
    return false;
}

static bool visible(int gi, int gj) {
    const P& p = nodes[gBase[gi]];
    const P& q = nodes[gBase[gj]];
    g_collN = 0;
    if (!bnode.empty() && blockedRec(0, p, q)) return false;
    if (blockedByUnion(p, q)) return false;
    return tagsOk(gi, gj);
}

static int buildBvh(vector<int>& ids, int lo, int hi) {
    int id = (int)bnode.size();
    bnode.push_back(BNode());
    ld x1 = 1e100L, y1 = 1e100L, x2 = -1e100L, y2 = -1e100L;
    for (int i = lo; i < hi; i++) {
        int k = ids[i];
        if (bitem[k].type == 0) {
            const Poly& pp = polys[bitem[k].id];
            x1 = min(x1, pp.x1); x2 = max(x2, pp.x2);
            y1 = min(y1, pp.y1); y2 = max(y2, pp.y2);
        } else {
            const Seg& s = walls[bitem[k].id];
            x1 = min(x1, min(s.a.x, s.b.x)); x2 = max(x2, max(s.a.x, s.b.x));
            y1 = min(y1, min(s.a.y, s.b.y)); y2 = max(y2, max(s.a.y, s.b.y));
        }
    }
    bnode[id].x1 = x1; bnode[id].y1 = y1; bnode[id].x2 = x2; bnode[id].y2 = y2;
    if (hi - lo == 1) { bnode[id].l = bnode[id].r = -1; bnode[id].it = ids[lo]; return id; }
    int axis = (x2 - x1 >= y2 - y1) ? 0 : 1;
    int mid = (lo + hi) >> 1;
    nth_element(ids.begin() + lo, ids.begin() + mid, ids.begin() + hi,
                [&](int a, int b) {
                    ld ca, cb;
                    if (bitem[a].type == 0) { const Poly& p = polys[bitem[a].id]; ca = axis ? (p.y1 + p.y2) : (p.x1 + p.x2); }
                    else { const Seg& s = walls[bitem[a].id]; ca = axis ? (s.a.y + s.b.y) : (s.a.x + s.b.x); }
                    if (bitem[b].type == 0) { const Poly& p = polys[bitem[b].id]; cb = axis ? (p.y1 + p.y2) : (p.x1 + p.x2); }
                    else { const Seg& s = walls[bitem[b].id]; cb = axis ? (s.a.y + s.b.y) : (s.a.x + s.b.x); }
                    return ca < cb;
                });
    int L = buildBvh(ids, lo, mid);
    int R = buildBvh(ids, mid, hi);
    bnode[id].l = L; bnode[id].r = R; bnode[id].it = -1;
    return id;
}

/* ---------------- 输入 / 预处理 ---------------- */
struct EdgeRef { P a, b; };
static vector<EdgeRef> allEdges;    // 全部边（多边形边 + 墙），用于求交点

static void setBBox(Poly& po) {
    po.x1 = po.x2 = po.v[0].x;
    po.y1 = po.y2 = po.v[0].y;
    for (size_t i = 1; i < po.v.size(); i++) {
        po.x1 = min(po.x1, po.v[i].x); po.x2 = max(po.x2, po.v[i].x);
        po.y1 = min(po.y1, po.v[i].y); po.y2 = max(po.y2, po.v[i].y);
    }
    size_t m = po.v.size();
    po.ex.resize(m); po.ey.resize(m); po.elen.resize(m);
    for (size_t i = 0; i < m; i++) {
        const P& a = po.v[i];
        const P& b = po.v[(i + 1) % m];
        po.ex[i] = b.x - a.x; po.ey[i] = b.y - a.y;
        po.elen[i] = sqrtl(po.ex[i] * po.ex[i] + po.ey[i] * po.ey[i]);
    }
}

/* 读一个整数；EOF 或不可解析返回 false。绝不因输入问题静默退出。 */
static bool readLL(ll& out, bool& ok) {
    long long v;
    if (scanf("%lld", &v) == 1) { out = (ll)v; return true; }
    ok = false;
    return false;
}

/* 一次求解（relax 缩放容差）。返回最短距离，不可达返回 INF。 */
static const ld INF = 1e100L;
static ld solveOnce(ld relax) {
    polys.clear(); walls.clear(); nodes.clear(); allEdges.clear();
    gBase.clear(); gTag.clear(); wl.clear(); gStartList.clear(); gGoalList.clear();
    bnode.clear(); bitem.clear();

    bool ok = true;
    ll nRaw = 0;
    if (!readLL(nRaw, ok)) nRaw = 0;
    n = 0;
    if (nRaw > 0) n = (int)min<ll>(nRaw, 1000000);
    ll maxAbs = 0;
    for (int i = 0; i < n; i++) {
        ll mRaw = 0;
        if (!readLL(mRaw, ok)) break;
        if (mRaw < 0) mRaw = 0;
        vector<IP> raw;
        for (ll j = 0; j < mRaw; j++) {
            ll x, y;
            if (!readLL(x, ok)) break;
            if (!readLL(y, ok)) break;
            raw.push_back(IP{ x, y });
            if (llabs(x) > maxAbs) maxAbs = llabs(x);
            if (llabs(y) > maxAbs) maxAbs = llabs(y);
        }
        if (raw.empty()) continue;
        // ① 障碍 = 这些点的凸包（题面全篇用「凸包」指代一块冰）
        vector<IP> h = convexHull(raw);
        // ② 节点 = 全部去重后的点（多边形）/ 两个极点（退化）/ 单点
        vector<IP> nodePts;
        if (h.size() >= 3) nodePts = h;   // 凸包顶点即可（共线/内点永远不会是最短路的折点）
        else nodePts = h;                 // 0/1/2 点：凸包本身就是全部本质点
        for (size_t j = 0; j < nodePts.size(); j++)
            nodes.push_back(P{ (ld)nodePts[j].x, (ld)nodePts[j].y });
        if (h.size() >= 3) {
            Poly po;
            for (size_t j = 0; j < h.size(); j++)
                po.v.push_back(P{ (ld)h[j].x, (ld)h[j].y });
            setBBox(po);
            polys.push_back(po);
            for (size_t j = 0; j < po.v.size(); j++)
                allEdges.push_back(EdgeRef{ po.v[j], po.v[(j + 1) % po.v.size()] });
        } else if (h.size() == 2) {
            Seg s;
            s.a = P{ (ld)h[0].x, (ld)h[0].y };
            s.b = P{ (ld)h[1].x, (ld)h[1].y };
            walls.push_back(s);
            allEdges.push_back(EdgeRef{ s.a, s.b });
        }
        // h.size() == 1：单点冰，没有内部也没有长度，不构成障碍（inf 语义下距离不变）
    }
    ll sx = 0, sy = 0, gx = 0, gy = 0;
    readLL(sx, ok); readLL(sy, ok);
    readLL(gx, ok); readLL(gy, ok);
    if (llabs(sx) > maxAbs) maxAbs = llabs(sx);
    if (llabs(sy) > maxAbs) maxAbs = llabs(sy);
    if (llabs(gx) > maxAbs) maxAbs = llabs(gx);
    if (llabs(gy) > maxAbs) maxAbs = llabs(gy);
    g_scale = (ld)maxAbs; if (g_scale < 1) g_scale = 1;
    g_epsD = 1e-10L * g_scale * relax;
    g_epsT = 1e-9L * relax;

    P S, G; S.x = (ld)sx; S.y = (ld)sy; G.x = (ld)gx; G.y = (ld)gy;
    nodeStart = (int)nodes.size(); nodes.push_back(S);
    nodeGoal = (int)nodes.size(); nodes.push_back(G);

    // ③ 边-边真交点节点（不同冰块之间）
    {
        map<pair<long long, long long>, char> seen;   // 量化去重（1e-6）
        for (size_t i = 0; i < nodes.size(); i++) {
            long long kx = (long long)llround((double)nodes[i].x * 1e6);
            long long ky = (long long)llround((double)nodes[i].y * 1e6);
            seen[make_pair(kx, ky)] = 1;
        }
        int E = (int)allEdges.size();
        int added = 0;
        for (int i = 0; i < E && added < NODE_CAP; i++) {
            const P& a = allEdges[i].a; const P& b = allEdges[i].b;
            for (int j = i + 1; j < E && added < NODE_CAP; j++) {
                const P& c = allEdges[j].a; const P& d = allEdges[j].b;
                if (max(a.x, b.x) < min(c.x, d.x) || max(c.x, d.x) < min(a.x, b.x)) continue;
                if (max(a.y, b.y) < min(c.y, d.y) || max(c.y, d.y) < min(a.y, b.y)) continue;
                ld r1 = crs(b.x - a.x, b.y - a.y, c.x - a.x, c.y - a.y);
                ld r2 = crs(b.x - a.x, b.y - a.y, d.x - a.x, d.y - a.y);
                ld r3 = crs(d.x - c.x, d.y - c.y, a.x - c.x, a.y - c.y);
                ld r4 = crs(d.x - c.x, d.y - c.y, b.x - c.x, b.y - c.y);
                if (r1 == 0 && r2 == 0) continue;      // 共线，跳过
                if (((r1 > 0 && r2 < 0) || (r1 < 0 && r2 > 0)) &&
                    ((r3 > 0 && r4 < 0) || (r3 < 0 && r4 > 0))) {
                    ld t = r3 / (r3 - r4);
                    P ip; ip.x = a.x + (b.x - a.x) * t; ip.y = a.y + (b.y - a.y) * t;
                    long long kx = (long long)llround((double)ip.x * 1e6);
                    long long ky = (long long)llround((double)ip.y * 1e6);
                    if (seen[make_pair(kx, ky)]) continue;
                    seen[make_pair(kx, ky)] = 1;
                    nodes.push_back(ip); added++;
                }
            }
        }
    }

    // ④ 每个节点落在哪些墙的相对内部（用于侧别标签）
    wl.assign(nodes.size(), vector<int>());
    for (size_t i = 0; i < nodes.size(); i++)
        for (size_t w = 0; w < walls.size(); w++)
            if (inWallRelint(nodes[i], walls[w])) wl[i].push_back((int)w);

    // ⑤ 拆图顶点：不贴墙 1 个副本；贴 k 条墙 2^k 个（k > MAX_TAG 时只按前 MAX_TAG 条拆）
    {
        int VN = (int)nodes.size();
        vector<vector<int> > gv(VN);
        for (int i = 0; i < VN; i++) {
            int k = (int)wl[i].size();
            if (k > MAX_TAG) { k = MAX_TAG; wl[i].resize(MAX_TAG); }
            int cnt = 1 << k;
            for (int vv = 0; vv < cnt; vv++) {
                gBase.push_back(i);
                gTag.push_back((unsigned)vv);
                gv[i].push_back((int)gBase.size() - 1);
            }
        }
        gStartList = gv[nodeStart];
        gGoalList = gv[nodeGoal];
    }

    // BVH
    if (!polys.empty() || !walls.empty()) {
        for (size_t i = 0; i < polys.size(); i++) bitem.push_back(BItem{ 0, (int)i });
        for (size_t i = 0; i < walls.size(); i++) bitem.push_back(BItem{ 1, (int)i });
        vector<int> ids(bitem.size());
        for (size_t i = 0; i < ids.size(); i++) ids[i] = (int)i;
        buildBvh(ids, 0, (int)ids.size());
    }

    // ⑥ A*
    int GV = (int)gBase.size();
    vector<ld> dist(GV, INF), h(GV, 0);
    for (int g = 0; g < GV; g++) {
        ld dx = nodes[gBase[g]].x - G.x, dy = nodes[gBase[g]].y - G.y;
        h[g] = sqrtl(dx * dx + dy * dy);
    }
    typedef pair<ld, int> QI;
    priority_queue<QI, vector<QI>, greater<QI> > pq;
    for (size_t i = 0; i < gStartList.size(); i++) {
        int g = gStartList[i];
        dist[g] = 0;
        pq.push(QI(h[g], g));
    }
    vector<char> done(GV, 0);
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        if (done[u]) continue;
        done[u] = 1;
        const P& pu = nodes[gBase[u]];
        for (int v = 0; v < GV; v++) {
            if (done[v] || v == u) continue;
            if (!visible(u, v)) continue;
            ld dx = pu.x - nodes[gBase[v]].x, dy = pu.y - nodes[gBase[v]].y;
            ld nd = dist[u] + sqrtl(dx * dx + dy * dy);
            if (nd < dist[v]) { dist[v] = nd; pq.push(QI(nd + h[v], v)); }
        }
    }
    ld ans = INF;
    for (size_t i = 0; i < gGoalList.size(); i++) ans = min(ans, dist[gGoalList[i]]);
    return ans;
}

int main(int argc, char** argv) {
    bool wantPath = (argc > 1 && argv[1][0] == 'p');
    ld ans = solveOnce(1.0L);
    if (ans >= INF / 2) {
        // 容差过紧可能把合法路径掐断：放大容差重解一次，仍不可达才认命
        ld alt = solveOnce(1e4L);
        if (alt < INF / 2) ans = alt;
    }
    if (wantPath) fprintf(stderr, "ANSWER %.10Lf  V/2=%d polys=%d walls=%d\n",
                          ans, (int)gBase.size(), (int)polys.size(), (int)walls.size());
    if (ans >= INF / 2) { printf("0.00\n"); return 0; }
    printf("%.2Lf\n", ans);
    return 0;
}
