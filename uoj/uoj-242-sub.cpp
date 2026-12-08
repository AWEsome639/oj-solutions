// UOJ #242 【UR #16】破坏蛋糕
#include <functional>
#include <map>
#include <queue>
#include <deque>
#include <numeric>
#include <cstdint>
#include <tuple>
#include <array>
#include <climits>
#include <cstring>
#include <cmath>
#include <utility>
#include <iostream>
#include <limits>
// 模型：整条流程只用有理数精确比较（__int128 交叉相乘），零浮点。
// 1) 把第 n+1 条直线 L 当 x 轴建仿射系 (X,Y)：X 沿 L 向右，Y = L 的法向。
//    第 i 条线（i<n）在此系下 Y = m_i (X - X_i)，m_i != 0（不与 L 平行）。
// 2) 点 p 所在面的凸多面体 = 交集半平面；面有界 <=> 外法向不被任何"过原点的闭半平面"包含。
//    记 s_i = sign f_i(p)（f_i = Y - m_i(X - X_i)），w_i = s_i * (-m_i, 1)，
//    面有界 <=> 0 ∈ int conv{w_i} <=> 单位圆上最大角隙 < pi。
// 3) 把每个 w_i 写成"参考法向 ν_i 的角 phi_i ∈ [0,pi)"加上符号 eps_i（eps=-1 时角为 phi_i+pi）。
//    非竖直线：ν_i = 上半平面的 (-m_i,1)，phi_i = atan2(1,-m_i)。该函数关于 m_i 严格递增
//    （m->-inf 时 phi->0，m->+inf 时 phi->pi），故"比角度"完全等价于"比 m_i"，整数精确比较即可。
//    注意 m_i = cross(E,d_i)/(E·d_i)：E·d_i == 0 表示第 i 条线垂直于 L（在本坐标系里竖直，
//    斜率无穷）——题目只禁止"平行"，所以这种情况合法且必须处理：它的参考法向取 (1,0)，
//    phi_i = 0（严格小于所有非竖直线的 phi）。
//    于是圆周被切在 U = {phi : eps=+1} ⊂ [0,pi) 与 D = {phi+pi : eps=-1} ⊂ [pi,2pi)，
//    两段内部相邻角隙自动 < pi，只剩两个跨界角隙：
//        有界 <=> U、D 均非空 且  min_{D} phi < max_{U} phi  且  min_{U} phi < max_{D} phi
// 4) 沿 L 扫过 n 个交点，每跨一条线 eps_i 翻转一次 => multiset 维护 U/D 的 min/max 排名。
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>

typedef long long ll;
typedef __int128 i128;

// ---------- 精确有理数 ----------
struct Frac {
    ll p, q; // q > 0，值 p/q
};

static bool fracLess(const Frac &a, const Frac &b) {
    return (i128)a.p * (i128)b.q < (i128)b.p * (i128)a.q;
}
static bool fracEq(const Frac &a, const Frac &b) {
    return (i128)a.p * (i128)b.q == (i128)b.p * (i128)a.q;
}

// ---------- 快速输入 ----------
static char *g_buf = 0;
static size_t g_len = 0, g_pos = 0;

static void slurp() {
    size_t cap = 1u << 22, len = 0;
    char *b = (char *)malloc(cap);
    if (!b) abort();
    for (;;) {
        if (len == cap) {
            cap <<= 1;
            char *nb = (char *)realloc(b, cap);
            if (!nb) abort();
            b = nb;
        }
        size_t got = fread(b + len, 1, cap - len, stdin);
        if (got == 0) break;
        len += got;
    }
    g_buf = b;
    g_len = len;
    g_pos = 0;
}

static ll readInt() {
    while (g_pos < g_len && (g_buf[g_pos] < '-' || g_buf[g_pos] > '9')) ++g_pos;
    if (g_pos >= g_len) abort(); // 输入不足：按超限处理
    int sg = 1;
    if (g_buf[g_pos] == '-') { sg = -1; ++g_pos; }
    ll v = 0;
    while (g_pos < g_len && g_buf[g_pos] >= '0' && g_buf[g_pos] <= '9') {
        v = v * 10 + (g_buf[g_pos] - '0');
        ++g_pos;
    }
    return v * sg;
}

int main() {
    slurp();
    ll nn = readInt();
    if (nn < 0) abort();
    int n = (int)nn;
    // 规模守卫
    if (n > 100000) abort();

    std::vector<ll> x1(n + 1), y1(n + 1), x2(n + 1), y2(n + 1);
    for (int i = 0; i <= n; i++) {
        x1[i] = readInt(); y1[i] = readInt();
        x2[i] = readInt(); y2[i] = readInt();
    }

    // L = 第 n+1 条直线，方向 E（题目保证 x1 < x2，故 Ex > 0）
    ll Ex = x2[n] - x1[n], Ey = y2[n] - y1[n];

    std::vector<Frac> slope(n); // 非竖直线：m_i = cross(E,d_i) / (E . d_i)
    std::vector<Frac> pos(n);   // t_i = cross(A_i - P1, d_i) / cross(E, d_i)
    std::vector<int> sgnM(n);   // 初始 eps_i：+1 进 U，-1 进 D
    std::vector<char> vert(n, 0);// 垂直于 L（本坐标系竖直，m_i = 无穷）

    for (int i = 0; i < n; i++) {
        ll dx = x2[i] - x1[i], dy = y2[i] - y1[i];
        ll pO = Ex * dy - Ey * dx; // cross(E, d_i)  == t 的分母, 也是 m 的分子
        ll qO = Ex * dx + Ey * dy; // E . d_i ; ==0 <=> 第 i 条线垂直于 L
        if (pO == 0) abort();      // 题目保证不与 L 平行/重合

        if (qO == 0) {
            // 竖直：phi = 0；t < t_i 时 p 在左侧，s = -1
            vert[i] = 1;
            slope[i].p = 0; slope[i].q = 1; // 占位，不参与比较
            sgnM[i] = -1;
        } else {
            ll sp = pO, sq = qO;
            if (sq < 0) { sp = -sp; sq = -sq; }
            slope[i].p = sp; slope[i].q = sq;
            sgnM[i] = (sp > 0) ? 1 : -1; // t < t_i 时 eps = sign(m)
        }

        ll num = (x1[i] - x1[n]) * dy - (y1[i] - y1[n]) * dx;
        ll tp = num, tq = pO;
        if (tq < 0) { tp = -tp; tq = -tq; }
        pos[i].p = tp; pos[i].q = tq;
    }

    // 按 t 排序（沿 L 从左到右的交点次序）
    std::vector<int> order(n);
    for (int i = 0; i < n; i++) order[i] = i;
    {
        const std::vector<Frac> &P = pos;
        std::sort(order.begin(), order.end(), [&P](int a, int b) { return fracLess(P[a], P[b]); });
    }

    // 按 m 排序并给"角度排名"（相等的 m <=> 平行 <=> 相同 alpha）
    std::vector<int> bySlope(n);
    for (int i = 0; i < n; i++) bySlope[i] = i;
    {
        const std::vector<Frac> &S = slope;
        const std::vector<char> &V = vert;
        std::sort(bySlope.begin(), bySlope.end(), [&S, &V](int a, int b) {
            if (V[a] != V[b]) return V[a] > V[b]; // 竖直线 phi=0 最小
            if (V[a]) return false;               // 均竖直：并列
            return fracLess(S[a], S[b]);
        });
    }
    std::vector<int> rank_(n);
    int rk = 0;
    for (int k = 0; k < n; k++) {
        if (k > 0) {
            bool diff;
            if (vert[bySlope[k]] || vert[bySlope[k - 1]]) diff = vert[bySlope[k]] != vert[bySlope[k - 1]];
            else diff = !fracEq(slope[bySlope[k]], slope[bySlope[k - 1]]);
            if (diff) ++rk;
        }
        rank_[bySlope[k]] = rk;
    }

    // 初始：X -> -inf 时 s_i = sign(m_i)
    std::multiset<int> U, D; // U: s=+1 (alpha in (0,pi)) ; D: s=-1 (alpha+pi)
    for (int i = 0; i < n; i++) {
        if (sgnM[i] > 0) U.insert(rank_[i]);
        else D.insert(rank_[i]);
    }

    std::string ans;
    ans.reserve((size_t)n + 1);
    for (int k = 0; k <= n; k++) {
        bool bounded = false;
        if (!U.empty() && !D.empty()) {
            int minU = *U.begin(), maxU = *U.rbegin();
            int minD = *D.begin(), maxD = *D.rbegin();
            bounded = (minD < maxU) && (minU < maxD);
        }
        ans.push_back(bounded ? '1' : '0');
        if (k < n) {
            int id = order[k];
            int r = rank_[id];
            if (sgnM[id] > 0) {
                U.erase(U.find(r));
                D.insert(r);
                sgnM[id] = -1;
            } else {
                D.erase(D.find(r));
                U.insert(r);
                sgnM[id] = 1;
            }
        }
    }
    fwrite(ans.data(), 1, ans.size(), stdout);
    fputc('\n', stdout);
    return 0;
}
