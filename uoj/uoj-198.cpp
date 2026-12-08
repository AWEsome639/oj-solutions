// UOJ #198 CTSC2016 时空旅行
// 模型: 到达点 A 的 x 固定为 x0，y,z 可任调 ⇒ 对已殖民星球 B:
//   min_{A} |A-B|^2+c_B = (x0-x_B)^2 + c_B.  (y,z 取 y_B,z_B)
//   答案 = x0^2 + min_B ( -2x_B*x0 + x_B^2 + c_B ).  B 含地球(0,0,0,c0)恒可用。
// 结构: 时空树 (fr<i)。星球在 u 殖民，可在一个或多个后代 v 放弃（不同分支）。
//   生效集合 = subtree(u) \ ∪ subtree(v_i)，DFS 序上是若干不相交区间。
// 做法: 线段树(DFS 序) + 区间插入直线，每个结点按斜率序增量建下凸壳；
//   查询沿根到叶路径二分。O((n log n) + m log^2 n) 时间，O(n log n) 内存。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

static const int IOBUF = 1 << 20;
struct FastIn {
    FILE *f; char buf[IOBUF]; int len, pos;
    FastIn(FILE *fp) : f(fp), len(0), pos(0) {}
    inline int gc() {
        if (pos == len) { len = (int)fread(buf, 1, IOBUF, f); pos = 0; if (len <= 0) return -1; }
        return (unsigned char)buf[pos++];
    }
    ll nextInt() {
        int c = gc();
        while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
        int sgn = 1;
        if (c == '-') { sgn = -1; c = gc(); }
        ll v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
        return v * sgn;
    }
};

static int N;
static int *off, *top, *dat;
static ll *K, *B;

static inline bool bad(int i1, int i2, int i3) {
    // 斜率 k1 > k2 > k3；2 号直线在 1、3 之间永不最优
    return (lll)(B[i2] - B[i1]) * (K[i2] - K[i3]) >=
           (lll)(B[i3] - B[i2]) * (K[i1] - K[i2]);
}
static inline void addLine(int v, int idx) {
#ifdef LOCAL_CHECK
    assert(v >= 0 && v < 2 * N);
    assert(top[v] < off[v + 1] - off[v]);
#endif
    ll k3 = K[idx], b3 = B[idx];
    int t = top[v], *d = dat + off[v];
    while (t > 0) {                       // 同斜率只留截距最小
        int j = d[t - 1];
        if (K[j] == k3) { if (B[j] <= b3) return; t--; }
        else break;
    }
    while (t >= 2 && bad(d[t - 2], d[t - 1], idx)) t--;
    d[t] = idx;
    top[v] = t + 1;
}
static inline ll qmin(int v, ll x) {
    int t = top[v];
    if (!t) return LLONG_MAX;
    int *d = dat + off[v];
    int lo = 0, hi = t - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        ll a = K[d[mid]] * x + B[d[mid]];
        ll b = K[d[mid + 1]] * x + B[d[mid + 1]];
        if (a <= b) hi = mid; else lo = mid + 1;
    }
    return K[d[lo]] * x + B[d[lo]];
}
static inline void rangeAdd(int l, int r, int idx) {
    if (l > r) return;
    int L = l + N, R = r + N + 1;
    while (L < R) {
        if (L & 1) addLine(L++, idx);
        if (R & 1) addLine(--R, idx);
        L >>= 1; R >>= 1;
    }
}
static inline void rangeCount(int l, int r) {
    if (l > r) return;
    int L = l + N, R = r + N + 1;
    while (L < R) {
        if (L & 1) off[L++]++;
        if (R & 1) off[--R]++;
        L >>= 1; R >>= 1;
    }
}

int main() {
    FastIn in(stdin);
    int n = (int)in.nextInt();
    int m = (int)in.nextInt();
    ll c0 = in.nextInt();

    vector<int> parent(n, 0), colNode(n, -1), abCnt(n, 0);
    vector<int> colIdOfNode(n, -1), abIdOfNode(n, -1);
    vector<ll> xB(n, 0), cB(n, 0);
    for (int i = 1; i < n; i++) {
        int t = (int)in.nextInt();
        int fr = (int)in.nextInt();
        int id = (int)in.nextInt();
        parent[i] = fr;
        if (t == 0) {
            ll x = in.nextInt();
            in.nextInt(); in.nextInt();          // y,z 与答案无关
            ll c = in.nextInt();
            colNode[id] = i; colIdOfNode[i] = id;
            xB[id] = x; cB[id] = c;
        } else {
            abCnt[id]++; abIdOfNode[i] = id;
        }
    }
    // 每个星球的放弃结点平铺表
    vector<int> abOff(n + 1, 0);
    for (int id = 1; id < n; id++) abOff[id + 1] = abOff[id] + abCnt[id];
    vector<int> abFlat(abOff[n]);
    {
        vector<int> cur(abOff.begin(), abOff.end() - 1);
        for (int i = 1; i < n; i++) {
            int id = abIdOfNode[i];
            if (id >= 0) abFlat[cur[id]++] = i;
        }
    }
    // 孩子 CSR
    vector<int> cst(n + 1, 0), adj(n - 1);
    for (int i = 1; i < n; i++) cst[parent[i] + 1]++;
    for (int i = 0; i < n; i++) cst[i + 1] += cst[i];
    {
        vector<int> pos(cst.begin(), cst.end() - 1);
        for (int i = 1; i < n; i++) adj[pos[parent[i]]++] = i;
    }
    vector<int> tin(n), tout(n), it(cst.begin(), cst.end() - 1);
    {
        int timer = 0;
        vector<int> stk; stk.reserve(n);
        tin[0] = timer++;
        stk.push_back(0);
        while (!stk.empty()) {
            int v = stk.back();
            if (it[v] < cst[v + 1]) {
                int c = adj[it[v]++];
                tin[c] = timer++;
                stk.push_back(c);
            } else { tout[v] = timer - 1; stk.pop_back(); }
        }
    }
    // 星球按 x_B 升序（= 斜率 -2x_B 降序）
    vector<int> ord;
    ord.reserve(n);
    for (int id = 1; id < n; id++) if (colNode[id] >= 0) ord.push_back(id);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (xB[a] != xB[b]) return xB[a] < xB[b];
        return cB[a] < cB[b];
    });
    int P = (int)ord.size();
    K = new ll[P + 1]; B = new ll[P + 1];
    for (int i = 0; i < P; i++) {
        int id = ord[i];
        K[i] = -2 * xB[id];
        B[i] = xB[id] * xB[id] + cB[id];
        // 该星球的放弃结点按 DFS 序排序
        sort(abFlat.begin() + abOff[id], abFlat.begin() + abOff[id + 1],
             [&](int a, int b) { return tin[a] < tin[b]; });
    }
    N = 1; while (N < n) N <<= 1;
    off = new int[2 * N + 1]();
    top = new int[2 * N]();
    // 计数
    for (int i = 0; i < P; i++) {
        int id = ord[i], u = colNode[id], st = tin[u];
        for (int j = abOff[id]; j < abOff[id + 1]; j++) {
            int v = abFlat[j];
            if (tin[v] > st) rangeCount(st, tin[v] - 1);
            st = tout[v] + 1;
        }
        if (st <= tout[u]) rangeCount(st, tout[u]);
    }
    // 计数 -> 前缀(off[v] = 结点 v 区域起点)
    int run = 0;
    for (int v = 0; v < 2 * N; v++) { int c = off[v]; off[v] = run; run += c; }
    off[2 * N] = run;
    ll total = run;
#ifdef LOCAL_CHECK
    assert(total >= 0 && off[2 * N] == total);
    for (int v = 0; v + 1 <= 2 * N; v++) assert(off[v] >= 0);
#endif
    dat = new int[(size_t)total + 1]();
    // 填充
    for (int i = 0; i < P; i++) {
        int id = ord[i], u = colNode[id], st = tin[u];
        for (int j = abOff[id]; j < abOff[id + 1]; j++) {
            int v = abFlat[j];
            if (tin[v] > st) rangeAdd(st, tin[v] - 1, i);
            st = tout[v] + 1;
        }
        if (st <= tout[u]) rangeAdd(st, tout[u], i);
    }
    string out;
    out.reserve((size_t)m * 14);
    for (int q = 0; q < m; q++) {
        int s = (int)in.nextInt();
        ll x0 = in.nextInt();
        ll best = c0;
        int v = tin[s] + N;
        while (v >= 1) {
            ll val = qmin(v, x0);
            if (val < best) best = val;
            v >>= 1;
        }
        out += to_string(x0 * x0 + best);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
