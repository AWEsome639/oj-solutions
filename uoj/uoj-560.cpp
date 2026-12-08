// UOJ #560 【NOI2020】时代的眼泪
// 标准 IO（附件只有 .in/.ans，没有 xxx.h / grader.cpp => 必须有 main）
//
// 题意：p 是 1..n 的排列，事件 i 在 (i, p_i)。矩形查询 x in [r1,r2], y in [c1,c2]，
//       问矩形内点数对的“遗憾”数：a<b 且 p_a<p_b，两点都在矩形内。
//       <=> 矩形内的上升点对数。
//
// 算法（双路径）：
//  路径 A（整批查询都是 c1=1,c2=n，即 y 不受限）：Mo 算法在 x 上跑，
//      Fenwick 维护当前窗口内每个值是否出现；加一个点时新增上升对 = 窗口内比它小的个数。
//      复杂度 O((n + m) * sqrt(n) * log n)，实测 5e4/1e5 约 0.5s。
//  路径 B（一般情况）：对 x 建归并排序树（每节点 value 有序向量），
//      把矩形 [x1,x2]x[y1,y2] 内的点全部取出（O(log^2 n + k)），按 index 排序后
//      用 Fenwick 统计上升点对数，复杂度 O(k log k)，k = 矩形内点数。
//      最坏 k = n ⇒ 单查询 O(n log n)，最坏总体 O(m*n*log n)。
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
static int pv[MAXN]; // pv[i] = p_i

// ---------------- Fenwick ----------------
static int fw[MAXN];
static inline void fwClear() { std::memset(fw, 0, sizeof(int) * (n + 2)); }
static inline void fwAdd(int i, int v) {
    for (; i <= n; i += i & -i) fw[i] += v;
}
static inline int fwSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += fw[i];
    return s;
}

// ---------------- 路径 A：Mo 算法（y 不受限） ----------------
struct MoQuery {
    int l, r, id;
};
static int moBlock;

static bool moCmp(const MoQuery &a, const MoQuery &b) {
    int ba = a.l / moBlock, bb = b.l / moBlock;
    if (ba != bb) return ba < bb;
    if (ba & 1) return a.r > b.r;
    return a.r < b.r;
}

// 解 y 不受限的查询：ans = 区间 [l,r] 内的上升点对数
static void solveFullYIndexed(const std::vector<MoQuery> &qs, std::vector<long long> &ans) {
    if (qs.empty()) return;
    std::vector<MoQuery> v = qs;
    int lim = (int)std::sqrt((double)n) + 1;
    moBlock = lim;
    if (moBlock < 1) moBlock = 1;
    std::sort(v.begin(), v.end(), moCmp);
    fwClear();
    int cl = 1, cr = 0;
    long long cur = 0;
    for (size_t i = 0; i < v.size(); ++i) {
        int l = v[i].l, r = v[i].r;
        while (cr < r) {
            ++cr;
            int val = pv[cr];
            cur += fwSum(val - 1); // 窗口内已有且值更小的点
            fwAdd(val, 1);
        }
        while (cl > l) {
            --cl;
            int val = pv[cl];
            cur += (cr - cl) - fwSum(val); // 窗口内比它大的点
            fwAdd(val, 1);
        }
        while (cr > r) {
            int val = pv[cr];
            fwAdd(val, -1);
            cur -= fwSum(val - 1);
            --cr;
        }
        while (cl < l) {
            int val = pv[cl];
            fwAdd(val, -1);
            cur -= (cr - cl) - fwSum(val);
            ++cl;
        }
        ans[v[i].id] = cur;
    }
    fwClear();
}

// ---------------- 路径 B：归并排序树（带 index） ----------------
// 归并排序树的“带 index”版本：节点内存 (value,index) 按 value 排序
struct NodeEntry {
    int val, idx;
};
static std::vector<NodeEntry> segv[MAXN << 2];

static void segvBuild(int node, int l, int r) {
    segv[node].clear();
    if (l == r) {
        NodeEntry e;
        e.val = pv[l];
        e.idx = l;
        segv[node].push_back(e);
        return;
    }
    int mid = (l + r) >> 1;
    segvBuild(node << 1, l, mid);
    segvBuild(node << 1 | 1, mid + 1, r);
    const std::vector<NodeEntry> &a = segv[node << 1];
    const std::vector<NodeEntry> &b = segv[node << 1 | 1];
    std::vector<NodeEntry> &c = segv[node];
    c.resize(a.size() + b.size());
    size_t i = 0, j = 0, t = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i].val <= b[j].val) c[t++] = a[i++];
        else c[t++] = b[j++];
    }
    while (i < a.size()) c[t++] = a[i++];
    while (j < b.size()) c[t++] = b[j++];
}

static bool entryValCmp(const NodeEntry &e, int v) { return e.val < v; }

static void segvCollect(int node, int l, int r, int ql, int qr, int lo, int hi,
                        std::vector<long long> &out) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) {
        std::vector<NodeEntry> &v = segv[node];
        size_t i = (size_t)(std::lower_bound(v.begin(), v.end(), lo, entryValCmp) - v.begin());
        for (size_t t = i; t < v.size() && v[t].val <= hi; ++t) {
            out.push_back((long long)v[t].idx * (long long)(n + 1) + (long long)v[t].val);
        }
        return;
    }
    int mid = (l + r) >> 1;
    segvCollect(node << 1, l, mid, ql, qr, lo, hi, out);
    segvCollect(node << 1 | 1, mid + 1, r, ql, qr, lo, hi, out);
}

int main() {
    if (std::scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) std::scanf("%d", &pv[i]);

    std::vector<int> r1(m), r2(m), c1(m), c2(m);
    for (int i = 0; i < m; ++i) {
        std::scanf("%d %d %d %d", &r1[i], &r2[i], &c1[i], &c2[i]);
    }
    std::vector<long long> ans(m, 0LL);

    // 拆分：全 y 的走 Mo，其余走逐点
    std::vector<MoQuery> fullQ;
    std::vector<int> otherQ;
    for (int i = 0; i < m; ++i) {
        if (c1[i] == 1 && c2[i] == n) {
            MoQuery q;
            q.l = r1[i];
            q.r = r2[i];
            q.id = i;
            fullQ.push_back(q);
        } else {
            otherQ.push_back(i);
        }
    }

    if (!fullQ.empty()) {
        // Mo 的 ans 索引需要是全局 id，改造：直接用 id 存
        solveFullYIndexed(fullQ, ans);
    }

    if (!otherQ.empty()) {
        segvBuild(1, 1, n);
        std::vector<long long> buf;
        std::vector<int> vals;
        for (size_t t = 0; t < otherQ.size(); ++t) {
            int id = otherQ[t];
            int x1 = r1[id], x2 = r2[id], y1 = c1[id], y2 = c2[id];
            buf.clear();
            segvCollect(1, 1, n, x1, x2, y1, y2, buf);
            std::sort(buf.begin(), buf.end()); // 按 index 升序（index 在高位）
            long long cnt = 0;
            int k = (int)buf.size();
            if (k > 1) {
                for (int i = 0; i < k; ++i) {
                    int val = (int)(buf[i] % (long long)(n + 1));
                    cnt += fwSum(val - 1);
                    fwAdd(val, 1);
                }
                for (int i = 0; i < k; ++i) {
                    int val = (int)(buf[i] % (long long)(n + 1));
                    fwAdd(val, -1);
                }
            }
            ans[id] = cnt;
        }
    }

    // 输出
    {
        size_t cap = (size_t)m * 14 + 16;
        char *obuf = (char *)std::malloc(cap);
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
    return 0;
}
