// loj-2014 「SCOI2016」萌萌哒
// 题意：n 位数（无前导零），给定 m 条限制：两个等长区间的数字完全相同，
//       求满足所有限制的数有多少个（mod 1e9+7）。
// 做法：每个限制把两个区间对应位置“并起来”：
//   把位置看作并查集元素，逐个字符 union 是 O(nm) 的。用“倍增分块并查集”：
//   第 k 层每个节点代表长度 2^k 的块，节点 i 与 j 并起来表示
//     S[i..i+2^k-1] == S[j..j+2^k-1]。
//   对一条限制把长度二进制拆分，每段在对应层 union（O(log n)）。
//   再从高层向低层下放：块 i 与块 j 相等 => 它们的两半分别相等，
//   在 k-1 层做两次 union。最后数第 0 层（单点）的连通块个数 cnt，
//   答案 = 9 * 10^{cnt-1}（最高位所在块 9 种，其余块各 10 种）。
// 复杂度 O((n + m) log n * α)。
#include <cstdio>
#include <cstring>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000007LL;
static const int MAXK = 17;  // 2^16 >= 1e5，用 0..16 层

static int n, m;
static int cntBlk[MAXK];     // 第 k 层块数
static int off[MAXK + 1];    // 第 k 层在全局 parent 里的起始下标
static int *par;             // 全局并查集
static int totalNodes;

// 第 k 层第 i 个块的全局下标
static inline int nodeId(int k, int i) { return off[k] + i; }

static int findRoot(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) {
        int nx = par[x];
        par[x] = r;
        x = nx;
    }
    return r;
}

static void unite(int a, int b) {
    int ra = findRoot(a), rb = findRoot(b);
    if (ra != rb) par[ra] = rb;
}

int main() {
    scanf("%d %d", &n, &m);
    int K = 0;
    while ((1 << K) <= n) K++;
    // 层 0..K-1 至少有一个块（2^(K-1) <= n）
    int levels = K;  // 使用 0..K-1
    for (int k = 0; k < levels; k++) {
        cntBlk[k] = n - (1 << k) + 1;
    }
    totalNodes = 0;
    for (int k = 0; k < levels; k++) {
        off[k] = totalNodes;
        totalNodes += cntBlk[k];
    }
    par = new int[totalNodes];
    for (int i = 0; i < totalNodes; i++) par[i] = i;

    for (int q = 0; q < m; q++) {
        int l1, r1, l2, r2;
        scanf("%d %d %d %d", &l1, &r1, &l2, &r2);
        --l1;
        --l2;
        int len = r1 - l1;  // 长度
        int a = l1, b = l2;
        for (int k = levels - 1; k >= 0; k--) {
            if ((1 << k) <= len) {
                unite(nodeId(k, a), nodeId(k, b));
                a += (1 << k);
                b += (1 << k);
                len -= (1 << k);
            }
        }
    }
    // 从高层向低层下放
    for (int k = levels - 1; k >= 1; k--) {
        int half = 1 << (k - 1);
        for (int i = 0; i < cntBlk[k]; i++) {
            int r = findRoot(nodeId(k, i));
            if (r == nodeId(k, i)) continue;
            int j = r - off[k];
            // 两半分别并起来
            unite(nodeId(k - 1, i), nodeId(k - 1, j));
            unite(nodeId(k - 1, i + half), nodeId(k - 1, j + half));
        }
    }
    // 数第 0 层连通块
    int comp = 0;
    for (int i = 0; i < n; i++)
        if (findRoot(nodeId(0, i)) == nodeId(0, i)) comp++;
    // 9 * 10^{comp-1}
    ll cur = 1;
    for (int i = 0; i < comp - 1; i++) cur = cur * 10 % MOD;
    ll ans = cur * 9 % MOD;
    printf("%lld\n", ans);
    delete[] par;
    return 0;
}
