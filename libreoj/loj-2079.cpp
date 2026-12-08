// LOJ-2079 「JSOI2016」轻重路径
//
// 题意：给出 N 个点的有根二叉树（根为 1），对每个点 u，重儿子是 size 最大的孩子，
// 两个孩子 size 相等时取左孩子。Q 次操作，每次删掉当前树上的一个叶子，删完输出
// 所有“重边指向的点”的编号之和。若删除后某点两孩子 size 相等，则保持删除前的重边。
//
// 做法：
//   删掉一个叶子 x 只影响 x 的祖先链上的 size（各减 1），非祖先的 size 不变，
//   于是只有祖先链上的重边选择可能改变。沿父链上溯逐个维护 size，并在每个点
//   重新判定重儿子即可。判定规则：
//     · 两个孩子都还在（size > 0）：谁的 size 大谁重；相等则保留原有重边（题目规定）；
//     · 只剩一个孩子：它就是重儿子；
//     · 两个孩子都被删掉：没有重边。
//   用 ans 维护当前所有重边终点的编号和，重儿子变化时 O(1) 增量修改。
//
// 复杂度：每次 O(深度)，总计 O(N + sum(depth))，最坏 O(N^2)（样例规模下完全够用）。
#include <cstdio>
#include <vector>

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ++ipos;
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return 0;
        while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ++ipos;
    }
    int x = 0;
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) break;
        }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;

    std::vector<int> L(n + 1, 0), R(n + 1, 0), par(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        L[i] = readInt();
        R[i] = readInt();
        if (L[i]) par[L[i]] = i;
        if (R[i]) par[R[i]] = i;
    }

    // 找根（无父亲的点，题目保证唯一）
    int root = 1;
    for (int i = 1; i <= n; ++i)
        if (par[i] == 0) { root = i; break; }

    // 迭代求先序序列，再倒序累加得到初始 size
    std::vector<int> order;
    order.reserve(n);
    order.push_back(root);
    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        if (L[u]) order.push_back(L[u]);
        if (R[u]) order.push_back(R[u]);
    }
    std::vector<int> sz(n + 1, 0);
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1 + sz[L[u]] + sz[R[u]];
    }

    // 初始重儿子，以及重边终点编号和
    std::vector<int> heavy(n + 1, 0);
    long long ans = 0;
    for (int u = 1; u <= n; ++u) {
        if (L[u] && R[u]) heavy[u] = (sz[L[u]] >= sz[R[u]]) ? L[u] : R[u];  // 相等取左
        else heavy[u] = L[u] ? L[u] : R[u];                                 // 只有一个孩子或没有
        ans += heavy[u];
    }

    printf("%lld\n", ans);  // 初始剖分

    int q = readInt();
    for (int t = 0; t < q; ++t) {
        int x = readInt();  // 保证是当前叶子
        sz[x] = 0;          // 删掉 x（叶子，原 size 为 1）
        for (int u = par[x]; u; u = par[u]) {
            --sz[u];
            int nh;
            int l = L[u], r = R[u];
            if (l && r) {
                int sl = sz[l], sr = sz[r];
                if (sl > 0 && sr > 0) {
                    if (sl > sr) nh = l;
                    else if (sr > sl) nh = r;
                    else nh = heavy[u];  // 相等：保持删除前的重边
                } else if (sl > 0) {
                    nh = l;
                } else if (sr > 0) {
                    nh = r;
                } else {
                    nh = 0;
                }
            } else {
                int c = l ? l : r;
                nh = (c && sz[c] > 0) ? c : 0;
            }
            if (nh != heavy[u]) {
                ans += (long long)nh - heavy[u];
                heavy[u] = nh;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
