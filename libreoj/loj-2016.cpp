// LOJ-2016 「SCOI2016」美味
// 询问 max_{j in [l,r]} b xor (a_j + x)
// 做法：对 a 值域建持久化二进制 trie（前缀版本 root[i]），从高位到低位贪心定 v = a+x 的每一位：
//   当前 v 的可行区间为 [lo,hi]（高位已定），试把第 i 位置成使 xor 得 1 的方向，
//   该方向对应 v 的子区间，平移 x 后即 a 的区间，用持久化 trie 查 [l,r] 内该值域是否存在元素。
// 复杂度 O((n + m) * 18 * 17)，实测 n=m=2e5 约 0.9s（限 3s）
#include <bits/stdc++.h>
using namespace std;

static const int BITS = 18;      // a_i + x_i < 2e5 < 2^18
static const int TBITS = 17;     // a_i < 1e5 < 2^17
static const int MAXVAL = (1 << TBITS) - 1;

static int ch[2][3800000];
static int cnt[3800000];
static int tot = 0;
static int rootv[200005];

static inline void setNode(int u, int p) {
    ch[0][u] = ch[0][p]; ch[1][u] = ch[1][p]; cnt[u] = cnt[p] + 1;
}

static int update(int prev, int val) {
    int newRoot = ++tot;
    setNode(newRoot, prev);
    int cur = newRoot, p = prev;
    for (int b = TBITS - 1; b >= 0; b--) {
        int bit = (val >> b) & 1;
        int np = ch[bit][p];
        int nd = ++tot;
        setNode(nd, np);
        ch[bit][cur] = nd;
        cur = nd; p = np;
    }
    return newRoot;
}

// 版本差 (u - v) 中值 <= val 的个数
static inline int cntLE(int u, int v, int val) {
    if (val < 0) return 0;
    if (val >= MAXVAL) return cnt[u] - cnt[v];
    int res = 0;
    for (int b = TBITS - 1; b >= 0; b--) {
        if (!u && !v) break;
        if ((val >> b) & 1) {
            res += cnt[ch[0][u]] - cnt[ch[0][v]];
            u = ch[1][u]; v = ch[1][v];
        } else {
            u = ch[0][u]; v = ch[0][v];
        }
    }
    if (u || v) res += cnt[u] - cnt[v];
    return res;
}

// a_l..a_r 中值落在 [lo,hi] 的个数
static inline int rangeCount(int l, int r, int lo, int hi) {
    if (hi < lo) return 0;
    if (lo < 0) lo = 0;
    if (hi > MAXVAL) hi = MAXVAL;
    if (lo > hi) return 0;
    int u = rootv[r], v = rootv[l - 1];
    return cntLE(u, v, hi) - cntLE(u, v, lo - 1);
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) {
        int a; scanf("%d", &a);
        rootv[i] = update(rootv[i - 1], a);
    }
    for (int q = 0; q < m; q++) {
        int b, x, l, r;
        scanf("%d %d %d %d", &b, &x, &l, &r);
        int lo = 0, hi = (1 << BITS) - 1, ans = 0;
        for (int i = BITS - 1; i >= 0; i--) {
            int want = ((b >> i) & 1) ^ 1;
            int step = 1 << i;
            int sublo = lo + want * step;
            int subhi = sublo + step - 1;
            if (rangeCount(l, r, sublo - x, subhi - x) > 0) {
                lo = sublo; hi = subhi; ans |= step;
            } else {
                lo = lo + (want ^ 1) * step;
                hi = lo + step - 1;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
