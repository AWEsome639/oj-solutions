// UOJ #560 【NOI2020】时代的眼泪 —— 第二版（uoj-560b）
//
// 题意：p 是 1..n 的排列，事件 i 在 (i, p_i)。矩形查询 x in [r1,r2], y in [c1,c2]，
//       问矩形内上升点对数（a<b 且 p_a<p_b，两点都在矩形内）。
//
// 本版三路径（全部标准 IO + main，全部类型显式 include）：
//  路径 A：查询满足 c1==1 && c2==n（y 不受限）=> Mo 在 x 上跑 + Fenwick 维护值域出现性。
//          复杂度 O((n+m)*sqrt(n)*log n)。（与上一版相同，实测很快）
//  路径 B：查询满足 r1==1 && r2==n（x 不受限）=> 转置：对逆排列 pos[] 做同样的 Mo，
//          即在值域上跑窗口、Fenwick 维护位置。这是本版新增：
//          上一版的最坏构造（恒 [1,n]x[2,n-1]）正好落在这一族，改由 Mo 承担，
//          复杂度 O((n+m)*sqrt(n)*log n)，不再是 O(m*n*log n)。
//  路径 C：一般矩形 => 两个手段：（a）沿 x/值域中较短的一维线性扫描取出矩形内的点，
//          再用 Fenwick 统计上升对（O(min(xr,yr) + k log k)，无排序、无归并树）；
//          （b）矩形「接近全平面」时改算补集：矩形内 = 全平面 − 至少一个端点在矩形外的对。
//          每个点 s 的单点计数 c_s = #{a<s,p_a<p_s} + #{a>s,p_a>p_s} 预处理 O(n log n)，
//          于是答案 = TotalPairs − Σ_{s∈Out} c_s + pairs(Out 内部)，|Out| 只有四条边界外带那么大。
//          相同矩形询问去重。
//
// 依赖全部显式 include。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>

static const int MAXN = 100005;

static int n, m;
static int pv[MAXN];   // pv[i] = p_i
static int posv[MAXN]; // posv[v] = 位置（逆排列）
static long long cSmall[MAXN]; // cSmall[i] = #{a<i : p_a<p_i}
static long long cBig[MAXN];   // cBig[i]   = #{a>i : p_a>p_i}
static int seen[MAXN];         // 路径 C 补集枚举去重标记
static int outBuf[MAXN];       // 补集点（index）暂存
static int stamp = 0;          // seen[] 的时间戳

// ---------------- Fenwick ----------------
static int fw[MAXN];
static inline void fwClear() { std::memset(fw, 0, sizeof(int) * (size_t)(n + 2)); }
static inline void fwAdd(int i, int v) {
    for (; i <= n; i += i & -i) fw[i] += v;
}
static inline int fwSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += fw[i];
    return s;
}

// ---------------- Mo（路径 A / 路径 B 共用） ----------------
// 在序列 q[1..n] 上统计每个查询区间 [l,r] 内的「上升点对数」。
// 路径 A: q = pv（x 上跑窗口，答案是 x 区间内的上升对）
// 路径 B: q = posv（值域上跑窗口，答案是值域区间内的上升对 = 转置后的同一问题）
struct MoQ {
    int l, r, id;
};
static int moBlock;

static bool moCmp(const MoQ &a, const MoQ &b) {
    int ba = a.l / moBlock, bb = b.l / moBlock;
    if (ba != bb) return ba < bb;
    if (ba & 1) return a.r > b.r;
    return a.r < b.r;
}

static void solveMo(const int *q, std::vector<MoQ> &v, std::vector<long long> &ans) {
    if (v.empty()) return;
    moBlock = (int)std::sqrt((double)n) + 1;
    if (moBlock < 1) moBlock = 1;
    std::sort(v.begin(), v.end(), moCmp);
    fwClear();
    int cl = 1, cr = 0;
    long long cur = 0;
    for (size_t i = 0; i < v.size(); ++i) {
        int l = v[i].l, r = v[i].r;
        while (cr < r) {
            ++cr;
            int val = q[cr];
            cur += fwSum(val - 1); // 窗口内值更小的已有点
            fwAdd(val, 1);
        }
        while (cl > l) {
            --cl;
            int val = q[cl];
            cur += (cr - cl) - fwSum(val); // 窗口内值更大的已有点
            fwAdd(val, 1);
        }
        while (cr > r) {
            int val = q[cr];
            fwAdd(val, -1);
            cur -= fwSum(val - 1);
            --cr;
        }
        while (cl < l) {
            int val = q[cl];
            fwAdd(val, -1);
            cur -= (cr - cl) - fwSum(val);
            ++cl;
        }
        ans[v[i].id] = cur;
    }
    fwClear();
}

// 路径 C 的去重排序比较器（按 (x1,x2,y1,y2) 字典序）
struct RectLess {
    const std::vector<int> &r1, &r2, &c1, &c2;
    RectLess(const std::vector<int> &a, const std::vector<int> &b,
             const std::vector<int> &c, const std::vector<int> &d)
        : r1(a), r2(b), c1(c), c2(d) {}
    bool operator()(int a, int b) const {
        if (r1[a] != r1[b]) return r1[a] < r1[b];
        if (r2[a] != r2[b]) return r2[a] < r2[b];
        if (c1[a] != c1[b]) return c1[a] < c1[b];
        return c2[a] < c2[b];
    }
};

// ---------------- 输出 ----------------
static void outputAll(const std::vector<long long> &ans) {
    size_t cap = (size_t)m * 14 + 16;
    char *obuf = (char *)std::malloc(cap);
    if (!obuf) return;
    size_t pos = 0;
    for (int i = 0; i < m; ++i) {
        long long x = ans[i];
        char tmp[24];
        int tl = 0;
        if (x == 0) tmp[tl++] = '0';
        while (x > 0) { tmp[tl++] = (char)('0' + (int)(x % 10)); x /= 10; }
        while (tl > 0) obuf[pos++] = tmp[--tl];
        obuf[pos++] = '\n';
    }
    std::fwrite(obuf, 1, pos, stdout);
    std::free(obuf);
}

int main() {
    if (std::scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) std::scanf("%d", &pv[i]);
    for (int i = 1; i <= n; ++i) posv[pv[i]] = i;

    std::vector<int> r1(m), r2(m), c1(m), c2(m);
    for (int i = 0; i < m; ++i) {
        std::scanf("%d %d %d %d", &r1[i], &r2[i], &c1[i], &c2[i]);
    }
    std::vector<long long> ans(m, 0LL);

    // 分派：A(y 不受限) / B(x 不受限) / C(一般)
    std::vector<MoQ> qa, qb;
    std::vector<int> qc;
    for (int i = 0; i < m; ++i) {
        bool fullY = (c1[i] == 1 && c2[i] == n);
        bool fullX = (r1[i] == 1 && r2[i] == n);
        if (fullY) {
            MoQ q;
            q.l = r1[i]; q.r = r2[i]; q.id = i;
            qa.push_back(q);
        } else if (fullX) {
            MoQ q;
            q.l = c1[i]; q.r = c2[i]; q.id = i; // 转置：值域当 x
            qb.push_back(q);
        } else {
            qc.push_back(i);
        }
    }

    solveMo(pv, qa, ans);   // 路径 A
    solveMo(posv, qb, ans); // 路径 B（转置）

    // 路径 C 预处理：单点上升对计数 c_s 与全平面对数
    long long totalPairs = 0;
    {
        fwClear();
        for (int i = 1; i <= n; ++i) {
            cSmall[i] = (long long)fwSum(pv[i] - 1);
            fwAdd(pv[i], 1);
        }
    }
    for (int i = 1; i <= n; ++i) totalPairs += cSmall[i];
    {
        fwClear();
        int tot = 0;
        for (int i = n; i >= 1; --i) {
            cBig[i] = (long long)(tot - fwSum(pv[i]));
            fwAdd(pv[i], 1);
            ++tot;
        }
        fwClear(); // 必须清空，否则路径 C 的 Fenwick 起始非空
    }

    if (!qc.empty()) {      // 路径 C：去重 + 较小维枚举 + Fenwick
        // 相同矩形只算一次
        std::sort(qc.begin(), qc.end(), RectLess(r1, r2, c1, c2));
        for (size_t t = 0; t < qc.size();) {
            size_t u = t;
            int id0 = qc[t];
            while (u + 1 < qc.size()) {
                int a = qc[u + 1], b = qc[t];
                if (r1[a] == r1[b] && r2[a] == r2[b] && c1[a] == c1[b] && c2[a] == c2[b]) ++u;
                else break;
            }
            int x1 = r1[id0], x2 = r2[id0], y1 = c1[id0], y2 = c2[id0];
            long long cnt = 0;
            // 补集枚举代价上界（四条边界外带的长度和）
            long long outCost = (long long)(x1 - 1) + (long long)(n - x2)
                              + (long long)(y1 - 1) + (long long)(n - y2);
            long long inCost = (long long)(x2 - x1 + 1) < (long long)(y2 - y1 + 1)
                             ? (long long)(x2 - x1 + 1) : (long long)(y2 - y1 + 1);
            if (outCost <= inCost) {
                // (b) 补集：矩形内 = TotalPairs − Σ_{s∈Out} c_s + pairs(Out 内部)
                ++stamp;
                int on = 0;
                for (int i = 1; i < x1; ++i)
                    if (seen[i] != stamp) { seen[i] = stamp; outBuf[on++] = i; }
                for (int i = x2 + 1; i <= n; ++i)
                    if (seen[i] != stamp) { seen[i] = stamp; outBuf[on++] = i; }
                for (int v = 1; v < y1; ++v) {
                    int i = posv[v];
                    if (seen[i] != stamp) { seen[i] = stamp; outBuf[on++] = i; }
                }
                for (int v = y2 + 1; v <= n; ++v) {
                    int i = posv[v];
                    if (seen[i] != stamp) { seen[i] = stamp; outBuf[on++] = i; }
                }
                long long res = totalPairs;
                for (int z = 0; z < on; ++z) res -= cSmall[outBuf[z]] + cBig[outBuf[z]];
                // Out 内部的上升对：按 index 升序逐个插入 Fenwick
                std::sort(outBuf, outBuf + on);
                for (int z = 0; z < on; ++z) {
                    int val = pv[outBuf[z]];
                    res += fwSum(val - 1);
                    fwAdd(val, 1);
                }
                for (int z = 0; z < on; ++z) fwAdd(pv[outBuf[z]], -1);
                cnt = res;
            } else if (x2 - x1 <= y2 - y1) {
                // (a1) 沿 x 枚举：按 index 升序拿到矩形内所有值
                for (int i = x1; i <= x2; ++i) {
                    int val = pv[i];
                    if (val < y1 || val > y2) continue;
                    cnt += fwSum(val - 1);
                    fwAdd(val, 1);
                }
                for (int i = x1; i <= x2; ++i) {
                    int val = pv[i];
                    if (val < y1 || val > y2) continue;
                    fwAdd(val, -1);
                }
            } else {
                // (a2) 沿值域枚举：按 value 升序拿到矩形内所有位置
                for (int v = y1; v <= y2; ++v) {
                    int id2 = posv[v];
                    if (id2 < x1 || id2 > x2) continue;
                    cnt += fwSum(id2 - 1);
                    fwAdd(id2, 1);
                }
                for (int v = y1; v <= y2; ++v) {
                    int id2 = posv[v];
                    if (id2 < x1 || id2 > x2) continue;
                    fwAdd(id2, -1);
                }
            }
            for (size_t z = t; z <= u; ++z) ans[qc[z]] = cnt;
            t = u + 1;
        }
    }

    outputAll(ans);
    return 0;
}
