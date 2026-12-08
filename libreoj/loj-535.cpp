// LOJ 535 「LibreOJ Round #6」花火
// 只用相邻交换的代价 = 逆序对数 inv。
// 用一次"任意两元素交换"(i<j, j>=i+2, h_i>h_j) 后逆序对变成 inv + Δ，
//   Δ = -1 - 2*#{k: i<k<j, h_j<h_k<h_i}，再加上这次交换本身的 1 次，
//   总代价 = inv - 2*#{k: i<k<j, h_j<h_k<h_i}。
// 所以 ans = inv - 2*M，M = max 矩形内点数（左上角 (i,h_i)、右下角 (j,h_j)）。
// 候选左上角只需前缀最大值（被支配的点不优），右下角只需后缀最小值，同理。
// 对每个点 z，能"看见"它的左上角位置是区间 [x_z+1, z-1]、右下角是 [z+1, y_z-1]，
// 于是变成"矩形加 + 全局最大值"：扫描线 + 线段树。
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 300005;
int n, h[MAXN], p_[MAXN], q_[MAXN];
int bit_[MAXN];

static inline void bitAdd(int x) { for (; x <= n; x += x & -x) bit_[x]++; }
static inline long long bitSum(int x) { long long s = 0; for (; x; x -= x & -x) s += bit_[x]; return s; }

/* ---------- 线段树：区间加，全局最大值 ---------- */
static int t[MAXN << 2], lz[MAXN << 2];
static void update(int node, int l, int r, int ql, int qr, int v) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { t[node] += v; lz[node] += v; return; }
    int m = (l + r) >> 1;
    update(node << 1, l, m, ql, qr, v);
    update(node << 1 | 1, m + 1, r, ql, qr, v);
    t[node] = max(t[node << 1], t[node << 1 | 1]) + lz[node];
}

/* ---------- 快速读入 ---------- */
static char *ibuf; static size_t ipos_ = 0, ilen_ = 0;
static inline int gc() {
    if (ipos_ == ilen_) { ilen_ = fread(ibuf, 1, 1 << 20, stdin); ipos_ = 0; if (!ilen_) return -1; }
    return ibuf[ipos_++];
}
static inline int readInt() {
    int c = gc(); while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

struct Ev { int r1, r2, v; };
static vector<Ev> evs[MAXN];

int main() {
    ibuf = (char *)malloc(1 << 20);
    n = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; i++) h[i] = readInt();

    p_[0] = 0;
    for (int i = 1; i <= n; i++) p_[i] = max(p_[i - 1], h[i]);
    q_[n + 1] = INT_MAX;
    for (int i = n; i >= 1; i--) q_[i] = min(q_[i + 1], h[i]);

    for (int i = 1; i <= n; i++) {
        // x = 最大的 m (<= i-1) 使 p[m] < h[i]
        int x = 0;
        {
            int l = 1, r = i - 1;
            while (l <= r) { int m = (l + r) >> 1; if (p_[m] < h[i]) { x = m; l = m + 1; } else r = m - 1; }
        }
        // y = 最小的 m (>= i+1) 使 q[m] > h[i]
        int y = n + 1;
        {
            int l = i + 1, r = n;
            while (l <= r) { int m = (l + r) >> 1; if (q_[m] > h[i]) { y = m; r = m - 1; } else l = m + 1; }
        }
        int l1 = x + 1, l2 = i - 1, r1 = i + 1, r2 = y - 1;
        if (l1 <= l2 && r1 <= r2) {
            evs[l1].push_back(Ev{r1, r2, 1});
            evs[i].push_back(Ev{r1, r2, -1});   // l = i 时该矩形失效
        }
    }

    int M = 0;
    for (int l = 1; l <= n; l++) {
        for (const Ev &e : evs[l]) update(1, 1, n, e.r1, e.r2, e.v);
        if (t[1] > M) M = t[1];
    }

    long long inv = 0;
    for (int i = n; i >= 1; i--) {   // 后缀统计更小且在其后的
        inv += (long long)bitSum(h[i] - 1);
        bitAdd(h[i]);
    }
    printf("%lld\n", inv - 2LL * M);
    return 0;
}
