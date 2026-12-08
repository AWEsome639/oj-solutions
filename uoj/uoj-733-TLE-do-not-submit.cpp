// UOJ #733 【JOISC2022】复兴计划
// 答案 f(x) = 以 |w_e - x| 为边权的最小生成树代价。
//
// 关键引理：固定一棵生成树 T，使 T 成为 |w-x| 下 MST 的 x 集合是一个区间。
//   证明：T 是 MST <=> 对每条非树边 e：|w_e-x| >= max_{f in path_T(e)} |w_f-x|
//   每个条件等价于对 path 上每个 f 的 |w_e-x| >= |w_f-x|，即半直线
//   (w_e > w_f 时 x <= (w_e+w_f)/2，否则 x >= (w_e+w_f)/2)，故约束集是区间，交仍为区间。
// 于是对排好序的询问二分：若 x_l 与 x_r 的最优树相同，则区间内全用它 -> 区间填充。
// 否则在中点算一次 MST 继续二分。总 MST 次数 = 二分树内点数 = O(不同最优树个数)。
//
// 单次 MST：边按 w 排序后，|w-x| 的顺序 = 从下标 x 处向左右两侧“外扩归并”，
// 双指针 O(M α)，连通即停。区间填充 O(len + N)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

static const int MAXN = 505;
static const int MAXM = 100005;
static const int MAXQ = 1000005;

int N, M, Q;
int sau[MAXM], sav[MAXM], saw[MAXM]; // 按 w 升序后的边（端点、权）
int sid[MAXM];                      // 按 w 升序后的原边编号
int X[MAXQ];
long long ans[MAXQ];

/* ---------------- 快速输入输出 ---------------- */
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') {
        if (c == -1) return -1;
        c = gc();
    }
    int r = 0;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc(); }
    return r;
}
static char obuf[1 << 22];
static int opos = 0;
static inline void flushOut() { if (opos > 0) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void writeLL(long long v) {
    char tmp[24];
    int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) { tmp[t++] = (char)('0' + v % 10); v /= 10; }
    if (opos > (1 << 22) - 32) flushOut();
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

/* ---------------- 并查集 ---------------- */
static int par[MAXN], rnk[MAXN];
static inline int find_(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

struct Tree {
    std::vector<int> ids; // 升序的原边编号（用于判同）
    std::vector<int> wt;  // 升序的树边权（用于 O(N+len) 填充）
};

/* ---------------- 单次 MST：双指针外扩 Kruskal ---------------- */
static Tree getMST(int x) {
    for (int i = 0; i < N; i++) { par[i] = i; rnk[i] = 0; }
    Tree T;
    T.ids.reserve(N > 1 ? N - 1 : 0);
    T.wt.reserve(N > 1 ? N - 1 : 0);
    // p = 第一个 w > x 的位置：左侧 [0,p-1] 是 w<=x（按 w 降序距 x 递增），右侧 [p,M-1] 按 w 升序
    int lo = 0, hi = M;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (saw[mid] <= x) lo = mid + 1; else hi = mid;
    }
    int i = lo - 1, j = lo;
    int need = N - 1, cnt = 0;
    while (cnt < need && (i >= 0 || j < M)) {
        int take;
        if (i < 0) take = j++;
        else if (j >= M) take = i--;
        else {
            int dl = x - saw[i], dr = saw[j] - x;
            take = (dl <= dr) ? i-- : j++;
        }
        int a = find_(sau[take]), b = find_(sav[take]);
        if (a != b) {
            if (rnk[a] < rnk[b]) { int t = a; a = b; b = t; }
            par[b] = a;
            if (rnk[a] == rnk[b]) rnk[a]++;
            T.ids.push_back(sid[take]);
            T.wt.push_back(saw[take]);
            cnt++;
        }
    }
    std::sort(T.ids.begin(), T.ids.end());
    std::sort(T.wt.begin(), T.wt.end());
    return T;
}

/* ---------------- 用一棵树填一段询问 ---------------- */
static void fillRange(int l, int r, const std::vector<int> &wt) {
    int cnt = (int)wt.size();
    long long sumHigh = 0;
    for (int t = 0; t < cnt; t++) sumHigh += wt[t];
    int k = 0;
    long long sumLow = 0;
    for (int q = l; q <= r; q++) {
        long long x = X[q];
        while (k < cnt && wt[k] < x) { sumLow += wt[k]; sumHigh -= wt[k]; k++; }
        ans[q] = x * (long long)k - sumLow + sumHigh - x * (long long)(cnt - k);
    }
}

static void solve(int l, int r, const Tree &Tl, const Tree &Tr) {
    if (l == r) { fillRange(l, r, Tl.wt); return; }
    if (Tl.ids == Tr.ids) { fillRange(l, r, Tl.wt); return; }
    int m = (l + r) >> 1;
    if (m == l) { // r == l+1，两棵不同的最优树
        fillRange(l, l, Tl.wt);
        fillRange(r, r, Tr.wt);
        return;
    }
    Tree Tm = getMST(X[m]);
    solve(l, m, Tl, Tm);
    solve(m, r, Tm, Tr);
}

int main() {
    N = readInt();
    M = readInt();
    std::vector<int> eu(M), ev(M), ew(M), ord(M);
    for (int i = 0; i < M; i++) {
        eu[i] = readInt() - 1;
        ev[i] = readInt() - 1;
        ew[i] = readInt();
        ord[i] = i;
    }
    Q = readInt();
    for (int i = 0; i < Q; i++) X[i] = readInt();
    flushOut();

    std::sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (ew[a] != ew[b]) return ew[a] < ew[b];
        return a < b;
    });
    for (int i = 0; i < M; i++) {
        int id = ord[i];
        sau[i] = eu[id];
        sav[i] = ev[id];
        saw[i] = ew[id];
        sid[i] = id;
    }
    if (N <= 1) { for (int i = 0; i < Q; i++) writeLL(0); flushOut(); return 0; }

    if (Q > 0) {
        Tree T0 = getMST(X[0]);
        if (Q == 1) fillRange(0, 0, T0.wt);
        else {
            Tree T1 = getMST(X[Q - 1]);
            solve(0, Q - 1, T0, T1);
        }
    }
    for (int i = 0; i < Q; i++) writeLL(ans[i]);
    flushOut();
    return 0;
}
