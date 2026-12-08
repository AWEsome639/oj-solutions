// UOJ #276 【清华集训2016】汽水
// ---------------------------------------------------------------------------
// 模型（先于代码确定，已用两份官方样例的真值核对）：
//   令 a_i = w_i - k。一次旅行 = 树上一条简单路径（至少一条边），
//   其“平均每天汽水量” = (Σ_{i∈P} w_i) / L = k + (Σ a_i)/L。
//   故 |平均 - k| = |Σ a_i| / L，所求 = floor( min_{路径 P, L>=1} |Σ a_i| / L )。
//   （样例 1: min = 3/2 -> 1；样例 2（99 条星形边）: min = 31628279389 恰为整数 -> 输出该整数。）
//
// 精确化（全程整数，无浮点）：
//   设 m = min |Σa|/L。答案 = min{ A ∈ Z : m < A+1 }
//        = min{ A : 存在路径 |Σa| < (A+1)L }
//        = min{ A : 存在路径 |Σa| <= (A+1)L - 1 }        （两边皆整数，严格<化为≤-1）
//   （m 为整数 M 时答案 = M；m 非整数时答案 = floor(m)。两种情形同一式子成立。）
//
// 判定 feasible(T)（T = A+1 >= 1）：是否存在路径满足 |Σa| <= T*L - 1
//   即  Σ(a_i - T) <= -1  且  Σ(-a_i - T) <= -1。
//   点分治：对经过重心 c 的路径，端点 u,v 记 S=Σa(路上), d=边数，
//     L_u = S_u - T*d_u, R_u = S_u + T*d_u   （整数）
//     路径条件 <=> L_u + L_v <= -1 且 R_u + R_v >= 1。
//   （v 取重心本身时即 (L,R)=(0,0)，覆盖 u 到重心的单枝路径。）
//   按 L 升序排序，查询按 L 降序（阈值 -1-L_u 单调增大），前缀最大 R + “不同枝的两个最大 R”
//   即可 O(m log m) 处理一个重心；总分治 O(n log^2 n)。
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <algorithm>

typedef long long ll;

static const int MAXN = 50005;
static const int MAXE = 100010;
static const ll NEG = LLONG_MIN / 4;
static const ll LIMW = 10000000000000LL;   // 1e13

static int n;
static ll K;

static int head[MAXN], nxt[MAXE], to[MAXE];
static ll wgt[MAXE];
static int ecnt;

static void add_edge(int u, int v, ll w) {
    if (ecnt >= MAXE) abort();
    to[ecnt] = v; wgt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt; ++ecnt;
}

// ---- 快读 --------------------------------------------------------------
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static int read_char(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static ll read_int(void) {
    int c = read_char();
    while (c < '0' || c > '9') {
        if (c == -1) abort();          // 输入不足：视为越界，直接终止
        c = read_char();
    }
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (x > 4000000000000000000LL) abort();   // 明显越界保护
        c = read_char();
    }
    return x;
}

// ---- 点分治结构 --------------------------------------------------------
static bool removed[MAXN];
static int par_[MAXN], sz_[MAXN], order_[MAXN];

struct Ent { ll L, R; int b; };
static Ent ent_[MAXN];
static ll brMax_[MAXN];

static int stNode[MAXN], stPar[MAXN], stDep[MAXN];
static ll stSum[MAXN];

static int compStack[MAXN];

static bool ent_cmp(const Ent &x, const Ent &y) { return x.L < y.L; }

static int find_centroid(int start) {
    int h = 0, t = 0;
    order_[t++] = start;
    par_[start] = -1;
    while (h < t) {
        int u = order_[h++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == par_[u] || removed[v]) continue;
            par_[v] = u;
            order_[t++] = v;             // t <= 分量大小 <= n
        }
    }
    for (int i = 0; i < t; ++i) sz_[order_[i]] = 1;
    for (int i = t - 1; i > 0; --i) {
        int u = order_[i];
        sz_[par_[u]] += sz_[u];
    }
    int total = t;
    for (int i = 0; i < t; ++i) {
        int u = order_[i];
        int mx = total - sz_[u];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (removed[v] || par_[v] != u) continue;
            if (sz_[v] > mx) mx = sz_[v];
        }
        if (mx * 2 <= total) return u;
    }
    return start;                        // 不会到达（连通分量必有重心）
}

// 处理以 c 为重心的当前分量；找到合法路径返回 true
static bool process_centroid(int c, ll T) {
    int m = 0;
    int deg = 0;
    for (int e = head[c]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (removed[v]) continue;
        int bid = deg++;
        int sp = 0;
        stNode[sp] = v; stPar[sp] = c; stSum[sp] = wgt[e]; stDep[sp] = 1; ++sp;
        while (sp > 0) {
            --sp;
            int u = stNode[sp], p = stPar[sp], d = stDep[sp];
            ll S = stSum[sp];
            ent_[m].L = S - T * (ll)d;
            ent_[m].R = S + T * (ll)d;
            ent_[m].b = bid;
            ++m;
            for (int ee = head[u]; ee != -1; ee = nxt[ee]) {
                int x = to[ee];
                if (x == p || removed[x]) continue;
                stNode[sp] = x; stPar[sp] = u; stSum[sp] = S + wgt[ee];
                stDep[sp] = d + 1; ++sp;
            }
        }
    }
    // 重心自身（与所有枝都“不同枝”）：单枝路径
    ent_[m].L = 0; ent_[m].R = 0; ent_[m].b = -1; ++m;

    std::sort(ent_, ent_ + m, ent_cmp);

    for (int i = 0; i < deg; ++i) brMax_[i] = NEG;      // 枝 0..deg-1
    brMax_[deg] = NEG;                                  // 枝 -1（重心）映射到下标 deg
    ll t1v = NEG, t2v = NEG;
    int t1b = -2, t2b = -2;                             // -2 = 空标记（与真实枝号 -1..deg-1 不同）

    int j = 0;
    for (int i = m - 1; i >= 0; --i) {
        ll thr = -1 - ent_[i].L;
        while (j < m && ent_[j].L <= thr) {
            ll R = ent_[j].R;
            int b = ent_[j].b;
            int idx = b + 1;                            // -1 -> 0, b>=0 -> b+1
            if (R > brMax_[idx]) {
                brMax_[idx] = R;
                if (t1b == b) {
                    t1v = R;                            // 仍是最优枝，只抬其值
                } else if (R > t1v) {
                    t2v = t1v; t2b = t1b;
                    t1v = R;   t1b = b;
                } else if (t2b == b) {
                    t2v = R;
                } else if (R > t2v) {
                    t2v = R;   t2b = b;
                }
            }
            ++j;
        }
        ll best = (t1b != ent_[i].b) ? t1v : t2v;       // 不同枝的最大 R
        if (best >= 1 - ent_[i].R) return true;
    }
    return false;
}

static ll g_minAbs;                                  // min_i |a_i|（长度 1 路径的上界）

static bool feasible(ll T) {
    if (g_minAbs <= T - 1) return true;              // 单边即可
    memset(removed, 0, sizeof(bool) * (size_t)(n + 1));
    int sp = 0;
    compStack[sp++] = 1;
    while (sp > 0) {
        int start = compStack[--sp];
        int c = find_centroid(start);
        if (process_centroid(c, T)) return true;
        removed[c] = true;
        for (int e = head[c]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!removed[v]) compStack[sp++] = v;
        }
    }
    return false;
}

int main(void) {
    n = (int)read_int();
    K = read_int();
    if (n < 1 || n > 50000) abort();                  // 约束越界 -> 终止
    if (K < 0 || K > LIMW) abort();

    for (int i = 1; i <= n; ++i) head[i] = -1;
    ecnt = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u = (int)read_int();
        int v = (int)read_int();
        ll w = read_int();
        if (u < 1 || u > n || v < 1 || v > n) abort();
        if (w < 0 || w > LIMW) abort();
        ll a = w - K;                        // 边上权：a_i = w_i - k（全程只用 a）
        add_edge(u, v, a);
        add_edge(v, u, a);
    }

    if (n == 1) {                                    // 无任何边：不存在合法旅行
        printf("0\n");
        return 0;
    }

    // 连通性自检（输入保证是树；违例按越界处理）
    {
        static int st[MAXN];
        static bool vis[MAXN];
        memset(vis, 0, sizeof(bool) * (size_t)(n + 1));
        int sp = 0, cnt = 0;
        st[sp++] = 1; vis[1] = true;
        while (sp > 0) {
            int u = st[--sp];
            ++cnt;
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (!vis[v]) { vis[v] = true; st[sp++] = v; }
            }
        }
        if (cnt != n) abort();
    }

    g_minAbs = LLONG_MAX;
    for (int i = 0; i < ecnt; i += 2) {
        ll a = wgt[i];                       // 已是 w - k
        if (a < 0) a = -a;
        if (a < g_minAbs) g_minAbs = a;
    }

    // 答案 = 最小的 A 使 feasible(A+1) 为真；lo=-1 必假，hi=g_minAbs 必真
    ll lo = -1, hi = g_minAbs;
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (feasible(mid + 1)) hi = mid;
        else lo = mid;
    }
    printf("%lld\n", hi);
    return 0;
}
