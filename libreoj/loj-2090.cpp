// LOJ 2090 「ZJOI2016」旅行者
// 分治：每次取较长边的中线，从线上每个点在当前矩形内跑 Dijkstra，
// 用 min_p (dist_p[s]+dist_p[t]) 更新矩形内所有询问的答案（因为最短路若
// 离开某半区必穿过中线），再把两端落在同一半区的询问递归下去。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static const int INF = 1000000000;

int n, m;
vector<int> rw;  // rw[i*(m-1)+j] : (i,j)-(i,j+1)
vector<int> cw;  // cw[i*m+j]     : (i,j)-(i+1,j)
vector<int> dst;
vector<int> sn, tn;   // 询问端点编号
vector<int> qx1, qy1, qx2, qy2;
vector<int> ans;
int qn;

typedef pair<int, int> pii;

struct MinHeap {
    vector<pii> h;
    void clear() { h.clear(); }
    bool empty() const { return h.empty(); }
    void push(int d, int v) {
        h.push_back(pii(d, v));
        push_heap(h.begin(), h.end(), greater<pii>());
    }
    pii pop() {
        pop_heap(h.begin(), h.end(), greater<pii>());
        pii r = h.back();
        h.pop_back();
        return r;
    }
};

static MinHeap HEAP;

static void dijkstra(int x0, int x1, int y0, int y1, int src) {
    // 清空矩形内 dist
    for (int i = x0; i <= x1; ++i) {
        int base = i * m;
        for (int j = y0; j <= y1; ++j) dst[base + j] = INF;
    }
    HEAP.clear();
    dst[src] = 0;
    HEAP.push(0, src);
    int rwStride = m - 1;
    while (!HEAP.empty()) {
        pii pr = HEAP.pop();
        int d = pr.first, u = pr.second;
        if (d != dst[u]) continue;
        int ui = u / m, uj = u - ui * m;
        if (uj > y0) {
            int v = u - 1, nd = d + rw[ui * rwStride + (uj - 1)];
            if (nd < dst[v]) { dst[v] = nd; HEAP.push(nd, v); }
        }
        if (uj < y1) {
            int v = u + 1, nd = d + rw[ui * rwStride + uj];
            if (nd < dst[v]) { dst[v] = nd; HEAP.push(nd, v); }
        }
        if (ui > x0) {
            int v = u - m, nd = d + cw[(ui - 1) * m + uj];
            if (nd < dst[v]) { dst[v] = nd; HEAP.push(nd, v); }
        }
        if (ui < x1) {
            int v = u + m, nd = d + cw[ui * m + uj];
            if (nd < dst[v]) { dst[v] = nd; HEAP.push(nd, v); }
        }
    }
}

static void solve(int x0, int x1, int y0, int y1, vector<int> &qs) {
    int sz = (int)qs.size();
    if (sz == 0) return;
    if (x0 == x1 && y0 == y1) {
        for (int i = 0; i < sz; ++i) ans[qs[i]] = 0;
        return;
    }
    vector<int> A, B;
    if ((x1 - x0) >= (y1 - y0)) {
        int mid = (x0 + x1) >> 1;
        for (int j = y0; j <= y1; ++j) {
            dijkstra(x0, x1, y0, y1, mid * m + j);
            for (int i = 0; i < sz; ++i) {
                int q = qs[i];
                int s = sn[q], t = tn[q];
                int v = dst[s] + dst[t];
                if (v < ans[q]) ans[q] = v;
            }
        }
        A.reserve(sz); B.reserve(sz);
        for (int i = 0; i < sz; ++i) {
            int q = qs[i];
            if (qx1[q] <= mid && qx2[q] <= mid) A.push_back(q);
            else if (qx1[q] > mid && qx2[q] > mid) B.push_back(q);
        }
        if (!A.empty()) solve(x0, mid, y0, y1, A);
        if (!B.empty()) solve(mid + 1, x1, y0, y1, B);
    } else {
        int mid = (y0 + y1) >> 1;
        for (int i = x0; i <= x1; ++i) {
            dijkstra(x0, x1, y0, y1, i * m + mid);
            for (int k = 0; k < sz; ++k) {
                int q = qs[k];
                int s = sn[q], t = tn[q];
                int v = dst[s] + dst[t];
                if (v < ans[q]) ans[q] = v;
            }
        }
        A.reserve(sz); B.reserve(sz);
        for (int i = 0; i < sz; ++i) {
            int q = qs[i];
            if (qy1[q] <= mid && qy2[q] <= mid) A.push_back(q);
            else if (qy1[q] > mid && qy2[q] > mid) B.push_back(q);
        }
        if (!A.empty()) solve(x0, x1, y0, mid, A);
        if (!B.empty()) solve(x0, x1, mid + 1, y1, B);
    }
}

static inline int readInt() {
    int c = getchar_unlocked();
    while (c <= ' ' && c != EOF) c = getchar_unlocked();
    int f = 1;
    if (c == '-') { f = -1; c = getchar_unlocked(); }
    int r = 0;
    while (c > ' ') { r = r * 10 + (c - '0'); c = getchar_unlocked(); }
    return r * f;
}

int main() {
    n = readInt(); m = readInt();
    rw.assign((size_t)n * (m - 1) + 2, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m - 1; ++j) rw[i * (m - 1) + j] = readInt();
    cw.assign((size_t)(n - 1) * m + 2, 0);
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < m; ++j) cw[i * m + j] = readInt();
    qn = readInt();
    qx1.resize(qn); qy1.resize(qn); qx2.resize(qn); qy2.resize(qn);
    sn.resize(qn); tn.resize(qn); ans.assign(qn, INF);
    vector<int> root;
    root.reserve(qn);
    for (int i = 0; i < qn; ++i) {
        int a = readInt() - 1, b = readInt() - 1, c = readInt() - 1, d = readInt() - 1;
        qx1[i] = a; qy1[i] = b; qx2[i] = c; qy2[i] = d;
        sn[i] = a * m + b; tn[i] = c * m + d;
        if (sn[i] == tn[i]) ans[i] = 0;
        else root.push_back(i);
    }
    dst.assign((size_t)n * m + 2, INF);
    if (!root.empty()) solve(0, n - 1, 0, m - 1, root);
    {
        // 快速输出
        vector<char> buf;
        buf.reserve((size_t)qn * 12 + 16);
        for (int i = 0; i < qn; ++i) {
            int x = ans[i];
            if (x < 0) x = 0;
            char tmp[12];
            int len = 0;
            if (x == 0) tmp[len++] = '0';
            while (x > 0) { tmp[len++] = char('0' + x % 10); x /= 10; }
            while (len) buf.push_back(tmp[--len]);
            buf.push_back('\n');
        }
        fwrite(buf.data(), 1, buf.size(), stdout);
    }
    return 0;
}
