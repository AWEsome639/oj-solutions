// UOJ #32 【UR #2】跳蚤公路
// 形态依据: 附件 ex_road1..4.in/out，无 xxx.h + grader.cpp => 标准 IO，必须有 main。
//
// 建模:
//   过路费可为负 => 司机「赚钱」等价于路径总过路费为负。发财路径 = 从 1 到 v 的
//   总权 < -1e100 的游走。固定 x 时边权 a_e = w + s*x。
//   若 H_v(1 可达 且 可达 v 的点集) 内存在负权环, 可无限绕行使总权 -> -inf => 发财。
//   反之所有可达环权 >= 0 时, 环可删除, 游走长度 <= n-1, 单边 |a_e| <= 1e9+1e30,
//   总权 >= -100*(1e9+1e30) >> -1e100 => 不可能发财。故
//       发财 <=> H_v 内存在负权环。
//
//   一个环 (W = sum w, S = sum s) 的约束: W + S*x >= 0
//     S > 0 : x >= -W/S   (下界 L = max ceil(-W/S))
//     S < 0 : x <= -W/S   (上界 R = min floor(-W/S))
//     S = 0 : 需 W >= 0, 否则任何 x 都发财 => 答案 0
//   合法 x 是整数区间 [L,R], 输出交 [-1e30,1e30] 的整数个数, >1e18 输出 -1。
//
//   端点求解: check(x) = 在 H_v 上 Bellman-Ford 求最短路, 找负环, 返回
//     0 无负环 / +1 找到的负环 S>0 / -1 找到的负环 S<0。
//   事实: 存在 S<0 的负环 <=> x > R_real; 存在 S>0 的负环 <=> x < L_real。
//   区间非空时两类负环不会同时存在, 故用 check 的符号即可二分出 R 与 L。
//   求得候选后严格自检: check(R)==0, check(L)==0 (端点可行 => 整段可行),
//   且 check(R+1) 必须是 -1, check(L-1) 必须是 +1 (端点最紧)。自检失败 => 空集 => 0。
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <map>

typedef long long ll;
typedef __int128 i128;

struct Edge {
    int a, b;
    ll w;
    int s;
};

struct Sub {
    int n;
    std::vector<Edge> e;
    std::vector<std::vector<int> > out;   // 出边下标
};

static const ll XMAX = 100000000000LL + 16;    // 1e11+16, 覆盖 |W/S| <= 1e11
static const ll VINF = 1000000000000000000LL;  // 1e18: 标记 +INF/-INF


// 向下/向上取整的整数除法 (den != 0)
static ll flrDiv(ll a, ll b) {          // a/b 向下取整
    ll q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) --q;
    return q;
}
static ll ceiDiv(ll a, ll b) {          // a/b 向上取整
    ll q = a / b;
    if ((a % b != 0) && ((a < 0) == (b < 0))) ++q;
    return q;
}
static int checkCycle(const Sub &g, ll x, ll *outS, ll *outW);
// SPFA 最短路, 检测负环; 返回 0 / +1 / -1 / 2 (所找到负环的 S 符号, 2 表示 S=0)
static int checkCycle(const Sub &g, ll x, ll *outS, ll *outW) {
    const int n = g.n;
    std::vector<ll> dist((size_t)n, 0);
    std::vector<int> pre((size_t)n, -1), len((size_t)n, 0);
    std::vector<char> inq((size_t)n, 1);
    std::vector<int> q((size_t)n);
    for (int i = 0; i < n; ++i) q[(size_t)i] = i;
    size_t head = 0, tail = (size_t)n;
    int found = -1;
    while (head < tail) {
        int u = q[head++];
        inq[(size_t)u] = 0;
        for (size_t k = 0; k < g.out[(size_t)u].size(); ++k) {
            const Edge &ed = g.e[(size_t)g.out[(size_t)u][k]];
            ll cand = dist[(size_t)u] + ed.w + ed.s * x;
            if (cand < dist[(size_t)ed.b]) {
                dist[(size_t)ed.b] = cand;
                pre[(size_t)ed.b] = (int)g.out[(size_t)u][k];
                len[(size_t)ed.b] = len[(size_t)u] + 1;
                if (!inq[(size_t)ed.b]) {
                    inq[(size_t)ed.b] = 1;
                    q.push_back(ed.b); ++tail;
                }
                if (len[(size_t)ed.b] >= n) { found = ed.b; break; }
            }
        }
        if (found >= 0) break;
    }
    if (found < 0) return 0;
    int v = found;
    for (int i = 0; i < n; ++i) {
        if (pre[(size_t)v] < 0) return 0;
        v = g.e[(size_t)pre[(size_t)v]].a;
    }
    ll sumS = 0, sumW = 0;
    int u = v;
    for (int guard = 0; guard <= n; ++guard) {
        int ei = pre[(size_t)u];
        if (ei < 0) return 0;
        sumS += g.e[(size_t)ei].s;
        sumW += g.e[(size_t)ei].w;
        u = g.e[(size_t)ei].a;
        if (u == v) break;
    }
    if (outS) *outS = sumS;
    if (outW) *outW = sumW;
    if (sumS > 0) return 1;
    if (sumS < 0) return -1;
    return 2;
}

// 是否存在 S>0 (或 S<0) 的负环 (只看 s, 与 x 无关)
static bool hasNegSCycle(const Sub &g, bool sPositive) {
    const int n = g.n;
    std::vector<ll> dist((size_t)n, 0);
    std::vector<int> len((size_t)n, 0);
    std::vector<char> inq((size_t)n, 1);
    std::vector<int> q((size_t)n);
    for (int i = 0; i < n; ++i) q[(size_t)i] = i;
    size_t head = 0, tail = (size_t)n;
    while (head < tail) {
        int u = q[head++];
        inq[(size_t)u] = 0;
        for (size_t k = 0; k < g.out[(size_t)u].size(); ++k) {
            const Edge &ed = g.e[(size_t)g.out[(size_t)u][k]];
            ll wgt = sPositive ? -(ll)ed.s : (ll)ed.s;
            ll cand = dist[(size_t)u] + wgt;
            if (cand < dist[(size_t)ed.b]) {
                dist[(size_t)ed.b] = cand;
                len[(size_t)ed.b] = len[(size_t)u] + 1;
                if (!inq[(size_t)ed.b]) { inq[(size_t)ed.b] = 1; q.push_back(ed.b); ++tail; }
                if (len[(size_t)ed.b] >= n) return true;
            }
        }
    }
    return false;
}

// 求 [L,R]; L=-VINF 表示无下界, R=+VINF 表示无上界; 返回 false => 空集
static bool solveSub(const Sub &g, ll hiCap, ll loCap, ll *outL, ll *outR) {
    bool upExist  = hasNegSCycle(g, false); // 存在 S<0 的负环(可能成为上界)
    bool lowExist = hasNegSCycle(g, true);  // 存在 S>0 的负环(可能成为下界)
    ll R = VINF, L = -VINF, s = 0, w = 0;
    if (hiCap < -XMAX) hiCap = -XMAX;
    if (loCap > XMAX) loCap = XMAX;
    if (upExist) {
        ll lo = -XMAX, hi = XMAX;
        if (hiCap < hi) hi = hiCap;
        while (lo < hi) {
            ll mid = lo + (hi - lo + 1) / 2;
            int r = checkCycle(g, mid, &s, &w);
            if (r == -1) {
                // 见证环给出更紧的上界: x <= floor(-W/S), S<0
                ll num = -w, den = s;             // den < 0
                ll b = flrDiv(num, den);          // floor(num/den)
                if (b < mid) hi = b; else hi = mid - 1;
            } else lo = mid;
        }
        R = lo;
    }
    if (lowExist) {
        ll lo = -XMAX, hi = XMAX;
        if (loCap > lo) lo = loCap;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            int r = checkCycle(g, mid, &s, &w);
            if (r == 1) {
                // 见证环给出更紧的下界: x >= ceil(-W/S), S>0
                ll num = -w, den = s;             // den > 0
                ll b = ceiDiv(num, den);
                if (b > mid) lo = b; else lo = mid + 1;
            } else hi = mid;
        }
        L = lo;
    }
    if (R != VINF) {
        if (checkCycle(g, R, &s, &w) != 0) return false;
        if (R + 1 <= XMAX && checkCycle(g, R + 1, &s, &w) != -1) return false;
    }
    if (L != -VINF) {
        if (checkCycle(g, L, &s, &w) != 0) return false;
        if (L - 1 >= -XMAX && checkCycle(g, L - 1, &s, &w) != 1) return false;
    }
    if (L != -VINF && R != VINF && L > R) return false;
    {
        // 在 [L,R] 内取探针: 该处 S!=0 的环都非负, 故若仍有负环必为 S=0 => 空集
        ll probe = 0;
        if (L != -VINF && R != VINF) probe = L;
        else if (L != -VINF) probe = L;
        else if (R != VINF) probe = R;
        else probe = 0;
        if (checkCycle(g, probe, &s, &w) != 0) return false;
    }
    *outL = L; *outR = R;
    return true;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<Edge> edges((size_t)m);
    std::vector<std::vector<int> > adj((size_t)n), radj((size_t)n);
    for (int i = 0; i < m; ++i) {
        int v, u, s; ll w;
        if (scanf("%d %d %lld %d", &v, &u, &w, &s) != 4) return 0;
        --v; --u;
        edges[(size_t)i].a = v; edges[(size_t)i].b = u;
        edges[(size_t)i].w = w; edges[(size_t)i].s = s;
        adj[(size_t)v].push_back(i);
        radj[(size_t)u].push_back(i);
    }
    std::vector<char> from1((size_t)n, 0);
    {
        std::vector<int> st; st.push_back(0); from1[0] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (size_t k = 0; k < adj[(size_t)u].size(); ++k) {
                int to = edges[(size_t)adj[(size_t)u][k]].b;
                if (!from1[(size_t)to]) { from1[(size_t)to] = 1; st.push_back(to); }
            }
        }
    }
    std::vector<std::vector<char> > toV((size_t)n, std::vector<char>((size_t)n, 0));
    for (int v = 0; v < n; ++v) {
        std::vector<int> st; st.push_back(v); toV[(size_t)v][(size_t)v] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (size_t k = 0; k < radj[(size_t)u].size(); ++k) {
                int f = edges[(size_t)radj[(size_t)u][k]].a;
                if (!toV[(size_t)v][(size_t)f]) { toV[(size_t)v][(size_t)f] = 1; st.push_back(f); }
            }
        }
    }
    // 传递可达 (v 能否到 w)
    std::vector<std::vector<char> > reach((size_t)n, std::vector<char>((size_t)n, 0));
    for (int v = 0; v < n; ++v) {
        std::vector<int> st; st.push_back(v); reach[(size_t)v][(size_t)v] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (size_t k = 0; k < adj[(size_t)u].size(); ++k) {
                int to = edges[(size_t)adj[(size_t)u][k]].b;
                if (!reach[(size_t)v][(size_t)to]) { reach[(size_t)v][(size_t)to] = 1; st.push_back(to); }
            }
        }
    }
    std::map<std::vector<int>, int> memo;
    std::vector<int> groupOf((size_t)n, -1);
    std::vector<i128> groupAns;
    std::vector<ll> groupL, groupR;
    std::vector<char> groupEmpty;
    // 处理顺序: |H_v| 升序 (若 v->w 则 H_v <= H_w, 保证后继先算)
    std::vector<int> order((size_t)n);
    std::vector<int> hsize((size_t)n, 0);
    for (int v = 0; v < n; ++v) {
        order[(size_t)v] = v;
        int c = 0;
        for (int u = 0; u < n; ++u) if (from1[(size_t)u] && toV[(size_t)v][(size_t)u]) ++c;
        hsize[(size_t)v] = c;
    }
    {
        std::vector<int> idx((size_t)n);
        for (int i = 0; i < n; ++i) idx[(size_t)i] = i;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (hsize[(size_t)idx[(size_t)j]] < hsize[(size_t)idx[(size_t)i]]) {
                    int t = idx[(size_t)i]; idx[(size_t)i] = idx[(size_t)j]; idx[(size_t)j] = t;
                }
        order = idx;
    }
    for (int oi = 0; oi < n; ++oi) {
        int v = order[(size_t)oi];
        std::vector<int> key;
        for (int u = 0; u < n; ++u)
            if (from1[(size_t)u] && toV[(size_t)v][(size_t)u]) key.push_back(u);
        std::map<std::vector<int>, int>::iterator it = memo.find(key);
        if (it != memo.end()) { groupOf[(size_t)v] = it->second; continue; }
        Sub g; g.n = (int)key.size();
        std::vector<int> id((size_t)n, -1);
        for (size_t i = 0; i < key.size(); ++i) id[(size_t)key[i]] = (int)i;
        for (int i = 0; i < m; ++i) {
            int a = edges[(size_t)i].a, b = edges[(size_t)i].b;
            if (id[(size_t)a] >= 0 && id[(size_t)b] >= 0) {
                Edge ed; ed.a = id[(size_t)a]; ed.b = id[(size_t)b];
                ed.w = edges[(size_t)i].w; ed.s = edges[(size_t)i].s;
                g.e.push_back(ed);
            }
        }
        g.out.assign((size_t)g.n, std::vector<int>());
        for (size_t ei2 = 0; ei2 < g.e.size(); ++ei2) g.out[(size_t)g.e[ei2].a].push_back((int)ei2);
        // 单调性: v->w 时 H_v <= H_w => R_v <= R_w, L_v >= L_w; 后继空集 => 本点空集
        ll hiCap = VINF, loCap = -VINF;
        bool succEmpty = false;
        for (int w = 0; w < n; ++w) {
            if (w == v || !reach[(size_t)v][(size_t)w]) continue;
            int gid = groupOf[(size_t)w];
            if (gid < 0) continue;
            if (groupEmpty[(size_t)gid]) { succEmpty = true; break; }
            if (groupR[(size_t)gid] < hiCap) hiCap = groupR[(size_t)gid];
            if (groupL[(size_t)gid] > loCap) loCap = groupL[(size_t)gid];
        }
        i128 ans;
        ll L = 0, R = 0;
        if (succEmpty) {
            ans = 0;
        } else if (g.e.empty()) {
            ans = -1;                        // 无环 => 全部 x 可行, 计数 > 1e18
        } else if (!solveSub(g, hiCap, loCap, &L, &R)) {
            ans = 0;                         // 约束互斥
        } else {
            const i128 BIG = (i128)1000000000000000000LL;   // 1e18
            i128 LOW = -BIG * BIG, HIGH = BIG * BIG;        // +-1e30
            i128 aL = (L == -VINF) ? LOW : (i128)L;
            i128 aR = (R ==  VINF) ? HIGH : (i128)R;
            if (aL < LOW) aL = LOW;
            if (aR > HIGH) aR = HIGH;
            i128 cnt;
            if (aL > aR) cnt = 0;
            else cnt = aR - aL + 1;
            ans = (cnt > BIG) ? (i128)-1 : cnt;
        }
        memo[key] = (int)groupAns.size();
        groupAns.push_back(ans);
        groupEmpty.push_back((char)(ans == 0));
        if (ans == 0) { groupL.push_back(0); groupR.push_back(0); }
        else { groupL.push_back(L); groupR.push_back(R); }
        groupOf[(size_t)v] = (int)groupAns.size() - 1;
    }
    for (int v = 0; v < n; ++v) {
        i128 a = groupAns[(size_t)groupOf[(size_t)v]];
        if (a == -1) { printf("-1\n"); continue; }
        if (a == 0)  { printf("0\n");  continue; }
        char buf[64]; int p = 0; i128 t = a;
        while (t > 0) { buf[p++] = (char)('0' + (int)(t % 10)); t /= 10; }
        while (p > 0) putchar(buf[--p]);
        putchar('\n');
    }
    return 0;
}
