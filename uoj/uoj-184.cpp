// UOJ #184 【ZJOI2016】旅行者
// 无向带权网格最短路，q 次询问。分治最短路（按长边切中位线，逐中位点 Dijkstra）。
// 标准 IO + main。编译：g++ -O2 -std=c++14 -Wall -Wextra

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
#include <utility>

// ---------------- 快读 ----------------
static const int BUF = 1 << 22;
static char ibuf[BUF];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) {
        if (c == '-') break;
        c = gc();
    }
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

// ---------------- 全局 ----------------
static int n, m;            // 0-indexed 内部
static std::vector<int> rv; // 横边 rv[i*(m-1)+j] : (i,j)-(i,j+1), i in [0,n-1], j in [0,m-2]
static std::vector<int> cv; // 竖边 cv[i*m+j]   : (i,j)-(i+1,j), i in [0,n-2], j in [0,m-1]
static std::vector<int> dist;        // 当前矩形内距离，按 (i-x1)*W + (j-y1) 存
static std::vector<long long> ansv;  // 答案
static std::vector<int> qa, qb;      // 询问端点（展平成点号 i*m+j，0-indexed）

// 堆键编码：低 20 位放 id（矩形内编号），高位放距离
static const int SHIFT = 20;  // id < 2^20（远大于 n*m<=2e4，留余量防超出规格数据）
static const unsigned long long MASK = (1ULL << SHIFT) - 1ULL;

typedef std::priority_queue<unsigned long long, std::vector<unsigned long long>,
                            std::greater<unsigned long long> > Heap;

static void dijkstra(int x1, int x2, int y1, int y2, int sr, int sc) {
    const int H = x2 - x1 + 1;
    const int W = y2 - y1 + 1;
    const int sz = H * W;
    for (int k = 0; k < sz; ++k) dist[k] = INT_MAX;

    Heap h;
    const int sid = (sr - x1) * W + (sc - y1);
    dist[sid] = 0;
    h.push((unsigned long long)sid); // 距离 0

    while (!h.empty()) {
        unsigned long long key = h.top();
        h.pop();
        const int dcur = (int)(key >> SHIFT);
        const int id = (int)(key & MASK);
        if (dcur > dist[id]) continue;

        const int i = x1 + id / W;
        const int j = y1 + id % W;
        const int base = (i - x1) * W + (j - y1);

        // 左
        if (j > y1) {
            const int w = rv[i * (m - 1) + (j - 1)];
            const int nd = dcur + w;
            if (nd < dist[base - 1]) {
                dist[base - 1] = nd;
                h.push(((unsigned long long)nd << SHIFT) | (unsigned long long)(base - 1));
            }
        }
        // 右
        if (j < y2) {
            const int w = rv[i * (m - 1) + j];
            const int nd = dcur + w;
            if (nd < dist[base + 1]) {
                dist[base + 1] = nd;
                h.push(((unsigned long long)nd << SHIFT) | (unsigned long long)(base + 1));
            }
        }
        // 上
        if (i > x1) {
            const int w = cv[(i - 1) * m + j];
            const int nd = dcur + w;
            if (nd < dist[base - W]) {
                dist[base - W] = nd;
                h.push(((unsigned long long)nd << SHIFT) | (unsigned long long)(base - W));
            }
        }
        // 下
        if (i < x2) {
            const int w = cv[i * m + j];
            const int nd = dcur + w;
            if (nd < dist[base + W]) {
                dist[base + W] = nd;
                h.push(((unsigned long long)nd << SHIFT) | (unsigned long long)(base + W));
            }
        }
    }
}

// 在矩形内用中位线更新询问答案，并把询问分到两半
static void solve(int x1, int x2, int y1, int y2, std::vector<int> &qs) {
    if (qs.empty()) return;
    const int H = x2 - x1 + 1;
    const int W = y2 - y1 + 1;
    (void)H; (void)W;

    if (x1 == x2 && y1 == y2) {
        // 两端点都在同一单点 => 已在读入时定为 0
        return;
    }

    if (H >= W) {
        const int mid = (x1 + x2) >> 1;
        const int Wr = y2 - y1 + 1;
        for (int j = y1; j <= y2; ++j) {
            dijkstra(x1, x2, y1, y2, mid, j);
            for (size_t t = 0; t < qs.size(); ++t) {
                const int id = qs[t];
                const int ax = qa[id] / m, ay = qa[id] % m;
                const int bx = qb[id] / m, by = qb[id] % m;
                const long long v = (long long)dist[(ax - x1) * Wr + (ay - y1)]
                                  + (long long)dist[(bx - x1) * Wr + (by - y1)];
                if (v < ansv[id]) ansv[id] = v;
            }
        }
        std::vector<int> lo, hi;
        lo.reserve(qs.size());
        hi.reserve(qs.size());
        for (size_t t = 0; t < qs.size(); ++t) {
            const int id = qs[t];
            const int ax = qa[id] / m, bx = qb[id] / m;
            if (ax < mid && bx < mid) lo.push_back(id);
            else if (ax > mid && bx > mid) hi.push_back(id);
        }
        if (!lo.empty()) solve(x1, mid - 1, y1, y2, lo);
        if (!hi.empty()) solve(mid + 1, x2, y1, y2, hi);
    } else {
        const int mid = (y1 + y2) >> 1;
        const int Wr = y2 - y1 + 1;
        for (int i = x1; i <= x2; ++i) {
            dijkstra(x1, x2, y1, y2, i, mid);
            for (size_t t = 0; t < qs.size(); ++t) {
                const int id = qs[t];
                const int ax = qa[id] / m, ay = qa[id] % m;
                const int bx = qb[id] / m, by = qb[id] % m;
                const long long v = (long long)dist[(ax - x1) * Wr + (ay - y1)]
                                  + (long long)dist[(bx - x1) * Wr + (by - y1)];
                if (v < ansv[id]) ansv[id] = v;
            }
        }
        std::vector<int> lo, hi;
        lo.reserve(qs.size());
        hi.reserve(qs.size());
        for (size_t t = 0; t < qs.size(); ++t) {
            const int id = qs[t];
            const int ay = qa[id] % m, by = qb[id] % m;
            if (ay < mid && by < mid) lo.push_back(id);
            else if (ay > mid && by > mid) hi.push_back(id);
        }
        if (!lo.empty()) solve(x1, x2, y1, mid - 1, lo);
        if (!hi.empty()) solve(x1, x2, mid + 1, y2, hi);
    }
}

int main() {
    if (!readInt(n) || !readInt(m)) return 0;
    if (n <= 0 || m <= 0) return 0;

    rv.assign((size_t)n * (m > 1 ? m - 1 : 0) + 1, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j + 1 < m; ++j) {
            int w; readInt(w);
            rv[i * (m - 1) + j] = w;
        }

    cv.assign((size_t)(n > 1 ? n - 1 : 0) * m + 1, 0);
    for (int i = 0; i + 1 < n; ++i)
        for (int j = 0; j < m; ++j) {
            int w; readInt(w);
            cv[i * m + j] = w;
        }

    int q = 0;
    readInt(q);
    if (q < 0) q = 0;

    qa.assign(q, 0);
    qb.assign(q, 0);
    ansv.assign(q, (long long)4e18);

    std::vector<int> qs;
    qs.reserve(q);
    for (int t = 0; t < q; ++t) {
        int x1, y1, x2, y2;
        if (!readInt(x1)) { q = t; break; }
        readInt(y1); readInt(x2); readInt(y2);
        --x1; --y1; --x2; --y2;
        // 越界保护（题面保证合法，这里只做夹紧避免 UB）
        if (x1 < 0) x1 = 0; if (x1 >= n) x1 = n - 1;
        if (x2 < 0) x2 = 0; if (x2 >= n) x2 = n - 1;
        if (y1 < 0) y1 = 0; if (y1 >= m) y1 = m - 1;
        if (y2 < 0) y2 = 0; if (y2 >= m) y2 = m - 1;
        qa[t] = x1 * m + y1;
        qb[t] = x2 * m + y2;
        if (qa[t] == qb[t]) {
            ansv[t] = 0;
        } else {
            qs.push_back(t);
        }
    }
    qa.resize(q); qb.resize(q); ansv.resize(q);

    dist.assign((size_t)n * m + 1, INT_MAX);

    if (!qs.empty()) solve(0, n - 1, 0, m - 1, qs);

    // 输出
    {
        std::vector<char> ob;
        ob.reserve((size_t)q * 12 + 16);
        char tmp[32];
        for (int t = 0; t < q; ++t) {
            long long v = ansv[t];
            if (v < 0) v = 0;
            int len = 0;
            if (v == 0) tmp[len++] = '0';
            while (v > 0) { tmp[len++] = (char)('0' + (int)(v % 10)); v /= 10; }
            while (len > 0) ob.push_back(tmp[--len]);
            ob.push_back('\n');
        }
        fwrite(ob.data(), 1, ob.size(), stdout);
    }
    return 0;
}
