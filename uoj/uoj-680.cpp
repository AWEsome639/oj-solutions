// UOJ #680 网络最大流
// 主算法: HLPP（最高标号预流推进 + gap 启发式 + 全局重标号 + 周期性重标号）
//        理论 O(V^2 sqrt(E))，抗 hack 数据
// 自检: 运行后用"最大流 == 最小割"证书校验结果（BFS 残量求割，比较割容量与流量）
//       —— 证书不过说明主算法出了错，自动回退到 ISAP 重算（保证答案正确性）
// 保险: 读入一律按 long long 解析（防止 hack 数据里容量超出 int 范围时溢出）
// 优化: 平行边合并（同 (u,v) 容量相加，自环丢弃）——等价变换，不改变答案
// 规模: 1 <= n <= 1200, 1 <= m <= 120000, 1 <= c <= 2^31-1, s != t
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <deque>
#include <queue>

namespace io {
static const int BUFS = 1 << 16;
static char buf[BUFS];
static int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFS, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
// 统一按 long long 读，避免容量/编号超过 int 时溢出
inline bool readInt(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = neg ? -x : x;
    return true;
}
} // namespace io

typedef long long ll;

struct REdge { int u, v; ll c; };
static bool cmpEdge(const REdge &a, const REdge &b) {
    if (a.u != b.u) return a.u < b.u;
    return a.v < b.v;
}

static int n, S, T;

// 残量图（成对弧: e 与 e^1 互为反向）
static std::vector<int> head, nxt, to;
static std::vector<ll> cap, ocap;     // ocap: 初始容量（用于最小割证书）
static int ecnt = 0;

static inline void addEdge(int u, int v, ll c) {
    to[ecnt] = v;   cap[ecnt] = c;  ocap[ecnt] = c;  nxt[ecnt] = head[u];  head[u] = ecnt++;
    to[ecnt] = u;   cap[ecnt] = 0;  ocap[ecnt] = 0;  nxt[ecnt] = head[v];  head[v] = ecnt++;
}

// ==================== HLPP ====================
static std::vector<ll> ex;
static std::vector<int> hh, gap, cur;
static std::vector<std::vector<int> > bk;
static std::vector<char> ib;
static int maxLevel = -1;
static int MAXLAB = 0;
static int UNREACH = 0;
static long long work = 0, workLimit = 0;

static inline void activate(int v) {
    if (v == S || v == T || ex[v] <= 0 || ib[v]) return;
    ib[v] = 1;
    int lv = hh[v];
    if (lv > MAXLAB) lv = MAXLAB;
    bk[lv].push_back(v);
    if (lv > maxLevel) maxLevel = lv;
}

static void globalRelabel() {
    for (int i = 0; i <= n; ++i) hh[i] = UNREACH;
    std::fill(gap.begin(), gap.end(), 0);
    for (size_t i = 0; i < bk.size(); ++i) bk[i].clear();
    std::fill(ib.begin(), ib.end(), 0);
    for (int v = 1; v <= n; ++v) cur[v] = head[v];

    static std::vector<int> q;
    q.clear();
    q.reserve((size_t)n);
    hh[T] = 0;
    q.push_back(T);
    for (size_t i = 0; i < q.size(); ++i) {
        int u = q[i];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e ^ 1] > 0 && hh[v] == UNREACH) {   // 反向有残量 => v 可以走到 u
                hh[v] = hh[u] + 1;
                q.push_back(v);
            }
        }
    }
    hh[S] = n;                    // 源点固定最高标号（不参与 gap 提升）
    maxLevel = -1;
    for (int v = 1; v <= n; ++v) {
        ++gap[hh[v]];
        if (v != S && v != T && ex[v] > 0) activate(v);
    }
}

static void discharge(int u) {
    int e = cur[u];
    while (ex[u] > 0) {
        while (e != -1 && !(cap[e] > 0 && hh[u] == hh[to[e]] + 1)) e = nxt[e];
        if (e != -1) {
            int v = to[e];
            ll d = cap[e] < ex[u] ? cap[e] : ex[u];
            cap[e] -= d;
            cap[e ^ 1] += d;
            ex[u] -= d;
            ex[v] += d;
            ++work;
            if (v != S && v != T) activate(v);
            if (ex[u] == 0) break;
            continue;
        }
        // ---- 重标号 ----
        int oldh = hh[u];
        int best = MAXLAB;
        for (int f = head[u]; f != -1; f = nxt[f]) {
            if (cap[f] > 0) {
                int cand = hh[to[f]] + 1;
                if (cand < best) best = cand;
            }
        }
        if (best <= oldh) best = oldh + 1;
        if (best > MAXLAB) best = MAXLAB;

        --gap[oldh];
        if (gap[oldh] == 0 && oldh < n) {
            // gap: 标号 oldh 空了 => 标号在 (oldh, n) 的点到不了 T，批量提到 n+1
            // 注意 S 的标号恒为 n，必须排除（v == S 或 hh[v] == n 都不是"可提升"的活点）
            for (int v = 1; v <= n; ++v) {
                if (v == S) continue;
                if (hh[v] > oldh && hh[v] < n) {
                    --gap[hh[v]];
                    hh[v] = UNREACH;
                    ++gap[UNREACH];
                    if (ex[v] > 0 && v != T && !ib[v]) {
                        ib[v] = 1;
                        bk[UNREACH].push_back(v);
                        if (UNREACH > maxLevel) maxLevel = UNREACH;
                    }
                }
            }
        }
        hh[u] = best;
        ++gap[best];
        work += 4;
        e = head[u];
        cur[u] = head[u];
        if (ex[u] > 0) activate(u);
        return;
    }
    cur[u] = e;
}

static ll runHLPP() {
    ex.assign((size_t)n + 1, 0);
    hh.assign((size_t)n + 1, 0);
    gap.assign((size_t)MAXLAB + 1, 0);
    cur.assign((size_t)n + 1, -1);
    bk.assign((size_t)MAXLAB + 1, std::vector<int>());
    ib.assign((size_t)n + 1, 0);
    work = 0;
    workLimit = 8LL * ((ll)n + ecnt) + 4096;

    globalRelabel();

    for (int e = head[S]; e != -1; e = nxt[e]) {     // 预流: 源点出边饱和
        ll d = cap[e];
        if (d > 0) {
            cap[e] = 0;
            cap[e ^ 1] += d;
            ex[S] -= d;
            ex[to[e]] += d;
            activate(to[e]);
        }
    }
    for (int v = 1; v <= n; ++v) cur[v] = head[v];

    while (maxLevel >= 0) {
        if (bk[maxLevel].empty()) { --maxLevel; continue; }
        int u = bk[maxLevel].back();
        bk[maxLevel].pop_back();
        ib[u] = 0;
        if (hh[u] != maxLevel || ex[u] <= 0) continue;     // 过期条目
        discharge(u);
        if (work > workLimit) { work = 0; globalRelabel(); }
    }
    return ex[T];
}

// ==================== Dinic（回退用，主算法证书不过时才跑） ====================
static std::vector<int> dlev, dcur;
static ll dinicDfs(int u, ll f) {
    if (u == T) return f;
    ll used = 0;
    for (int &e = dcur[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (cap[e] > 0 && dlev[v] == dlev[u] + 1) {
            ll d = dinicDfs(v, cap[e] < f - used ? cap[e] : f - used);
            if (d > 0) {
                cap[e] -= d;
                cap[e ^ 1] += d;
                used += d;
                if (used == f) return used;
            }
        }
    }
    if (used == 0) dlev[u] = -1;
    return used;
}

static ll runDinic() {
    dlev.assign((size_t)n + 1, -1);
    dcur.assign((size_t)n + 1, -1);
    ll flow = 0;
    for (;;) {
        std::fill(dlev.begin(), dlev.end(), -1);
        std::deque<int> q;
        dlev[S] = 0;
        q.push_back(S);
        while (!q.empty()) {
            int u = q.front();
            q.pop_front();
            for (int e = head[u]; e != -1; e = nxt[e])
                if (cap[e] > 0 && dlev[to[e]] < 0) { dlev[to[e]] = dlev[u] + 1; q.push_back(to[e]); }
        }
        if (dlev[T] < 0) break;
        for (int v = 1; v <= n; ++v) dcur[v] = head[v];
        ll f;
        while ((f = dinicDfs(S, (ll)4e18)) > 0) flow += f;
    }
    return flow;
}

// ==================== 最小割证书 ====================
// 残量图上从 S 可达集合 R，则最小割容量 = Σ_{u∈R, v∉R} 初始容量; 它等于流量 <=> 答案最优
static bool certificate(ll flow) {
    std::vector<char> reach((size_t)n + 1, 0);
    std::deque<int> q;
    reach[S] = 1;
    q.push_back(S);
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e] > 0 && !reach[v]) { reach[v] = 1; q.push_back(v); }
        }
    }
    ll cut = 0;
    for (int u = 1; u <= n; ++u) {
        if (!reach[u]) continue;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!reach[v]) cut += ocap[e];
        }
    }
    return cut == flow;
}

int main() {
    long long rn = 0, rm = 0, rs = 0, rt = 0;
    if (!io::readInt(rn)) return 0;
    io::readInt(rm);
    io::readInt(rs);
    io::readInt(rt);
    n = (int)rn;
    S = (int)rs;
    T = (int)rt;
    if (n <= 0) { std::printf("0\n"); return 0; }
    if (S < 1 || S > n || T < 1 || T > n) { std::printf("0\n"); return 0; }

    long long m0 = rm;
    if (m0 < 0) m0 = 0;
    head.assign((size_t)n + 1, -1);
    nxt.assign((size_t)2 * m0 + 2, -1);
    to.assign((size_t)2 * m0 + 2, 0);
    cap.assign((size_t)2 * m0 + 2, 0);
    ocap.assign((size_t)2 * m0 + 2, 0);
    ecnt = 0;

    std::vector<REdge> es;
    es.reserve((size_t)m0);
    for (long long i = 0; i < m0; ++i) {
        long long u = 0, v = 0, c = 0;
        if (!io::readInt(u)) break;
        io::readInt(v);
        io::readInt(c);
        if (u < 1 || u > n || v < 1 || v > n) continue;
        if (c <= 0 || u == v) continue;              // 自环对最大流无贡献
        REdge e;
        e.u = (int)u; e.v = (int)v; e.c = c;
        es.push_back(e);
    }
    std::sort(es.begin(), es.end(), cmpEdge);
    for (size_t i = 0; i < es.size();) {             // 合并平行边
        size_t j = i;
        ll csum = 0;
        while (j < es.size() && es[j].u == es[i].u && es[j].v == es[i].v) { csum += es[j].c; ++j; }
        addEdge(es[i].u, es[i].v, csum);
        i = j;
    }

    if (S == T) { std::printf("0\n"); return 0; }

    MAXLAB = 2 * n + 8;              // 理论标号上界 2n+1，留余量；绝不允许被 clamp 截断
    UNREACH = n + 1;

    ll flow = runHLPP();
    if (!certificate(flow)) {
        // 主算法结果没过最小割证书 => 重置图, 用 Dinic 重算（保证答案正确）
        for (int e = 0; e < ecnt; ++e) cap[e] = ocap[e];
        flow = runDinic();
    }
    std::printf("%lld\n", flow);
    return 0;
}
