// UOJ #176 新年的繁荣
// 最大生成树：完全图，边权 = a_i AND a_j
//
// 做法：Boruvka（每个连通块找最大出边）+ 超集 SOS 位掩码表（O(1) 判定
// "存在 y ⊇ mask 且与查询点不同块"）+ 按位贪心求某点的最大异块 AND。
//
// 细节：
//  * 相同数值先收缩：值 v 出现 c 次 => 贡献 (c-1)*v，图上的重合点合成一个
//    （割边最大权即为 v，可用 cut property 证明可收缩）。
//  * 每轮 Boruvka：hom[mask] = 0(空) / -1(来自 >=2 个连通块) / (块号+1)，
//    用超集 zeta 变换 O(B*2^B) 求出；同时维护 rep1/rep2 作为见证点。
//  * 对值 x（块 c）：从高位到低位贪心，若把该位加进答案掩码后
//    "存在 y ⊇ 该掩码且块 != c" 仍成立就加上 —— 可行性对子掩码单调，
//    故该贪心给出 max_y (x AND y)。
//  * 每块取最大出边，全部并查集合并，块数至少减半，共 O(log D) 轮。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

namespace {

int n = 0, m = 0;

std::vector<int> par;

int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

} // namespace

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<int> a(static_cast<size_t>(n));
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[static_cast<size_t>(i)]) != 1) return 0;
    }

    int64_t ans = 0;

    std::sort(a.begin(), a.end());

    // 去重收缩
    std::vector<int> val;
    val.reserve(static_cast<size_t>(n));
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && a[static_cast<size_t>(j)] == a[static_cast<size_t>(i)]) j++;
        int64_t c = static_cast<int64_t>(j - i);
        ans += (c - 1) * static_cast<int64_t>(a[static_cast<size_t>(i)]);
        val.push_back(a[static_cast<size_t>(i)]);
        i = j;
    }

    const int D = static_cast<int>(val.size());
    if (D <= 1) {
        printf("%lld\n", static_cast<long long>(ans));
        return 0;
    }

    int maxVal = val[static_cast<size_t>(D - 1)];
    int B = 0;
    while ((1LL << B) <= static_cast<long long>(maxVal)) B++;
    if (B > m) B = m;
    if (B > 22) {                       // 题面保证 m <= 18，超出则内存不可控
        fprintf(stderr, "input violates m<=18\n");
        return 1;
    }
    const int SZ = 1 << B;
    if (SZ <= 0) {
        printf("%lld\n", static_cast<long long>(ans));
        return 0;
    }

    par.resize(static_cast<size_t>(D));
    for (int i = 0; i < D; i++) par[static_cast<size_t>(i)] = i;

    std::vector<int> comp(static_cast<size_t>(D), 0);   // 每点当前块根
    std::vector<int> hom(static_cast<size_t>(SZ), 0);   // 0空 / -1混合 / 块根+1
    std::vector<int> rep1(static_cast<size_t>(SZ), -1);
    std::vector<int> rep2(static_cast<size_t>(SZ), -1);

    std::vector<int> myMask(static_cast<size_t>(D), 0);      // 每点的最大出边掩码
    std::vector<int> compMask(static_cast<size_t>(D), 0);    // 每块累加
    std::vector<int> compVal(static_cast<size_t>(D), -1);    // 每块取到最大值的点

    while (true) {
        int K = 0;
        for (int i = 0; i < D; i++) {
            int r = findRoot(i);
            comp[static_cast<size_t>(i)] = r;
            if (r == i) K++;
        }
        if (K == 1) break;

        // hom 重置（上一轮的 SOS 结果必须清空）
        std::fill(hom.begin(), hom.end(), 0);
        std::fill(rep1.begin(), rep1.end(), -1);
        std::fill(rep2.begin(), rep2.end(), -1);
        for (int i = 0; i < D; i++) {
            int v = val[static_cast<size_t>(i)];
            int c = comp[static_cast<size_t>(i)];
            hom[static_cast<size_t>(v)] = c + 1;
            rep1[static_cast<size_t>(v)] = i;
            rep2[static_cast<size_t>(v)] = -1;
            myMask[static_cast<size_t>(i)] = 0;
            compMask[static_cast<size_t>(i)] = -1;
            compVal[static_cast<size_t>(i)] = -1;
        }

        // 超集 zeta：hom[mask] 汇总所有 y ⊇ mask
        for (int b = 0; b < B; b++) {
            const int bit = 1 << b;
            for (int mask = 0; mask < SZ; mask++) {
                if (!(mask & bit)) continue;
                const int to = mask ^ bit;
                const int hb = hom[static_cast<size_t>(mask)];
                if (hb == 0) continue;
                const int ha = hom[static_cast<size_t>(to)];
                if (ha == 0) {
                    hom[static_cast<size_t>(to)] = hb;
                    rep1[static_cast<size_t>(to)] = rep1[static_cast<size_t>(mask)];
                    rep2[static_cast<size_t>(to)] = rep2[static_cast<size_t>(mask)];
                } else if (ha == -1) {
                    // 已经混合：rep1/rep2 已是两个不同块
                    continue;
                } else if (hb == -1) {
                    hom[static_cast<size_t>(to)] = -1;
                    const int c1 = comp[static_cast<size_t>(rep1[static_cast<size_t>(mask)])];
                    if (c1 != ha - 1) {
                        rep2[static_cast<size_t>(to)] = rep1[static_cast<size_t>(mask)];
                    } else {
                        rep2[static_cast<size_t>(to)] = rep2[static_cast<size_t>(mask)];
                    }
                } else if (ha == hb) {
                    // 同块，无事
                } else {
                    hom[static_cast<size_t>(to)] = -1;
                    rep2[static_cast<size_t>(to)] = rep1[static_cast<size_t>(mask)];
                }
            }
        }

        // 每个点：按位贪心求异块最大 AND 掩码
        for (int i = 0; i < D; i++) {
            const int c = comp[static_cast<size_t>(i)];
            const int x = val[static_cast<size_t>(i)];
            int cur = 0;
            for (int b = B - 1; b >= 0; b--) {
                if (!(x & (1 << b))) continue;
                const int t = cur | (1 << b);
                const int h = hom[static_cast<size_t>(t)];
                if (h == -1 || (h != 0 && h - 1 != c)) cur = t;
            }
            myMask[static_cast<size_t>(i)] = cur;
            const int r = findRoot(i);
            if (compVal[static_cast<size_t>(r)] < 0 || cur > compMask[static_cast<size_t>(r)]) {
                compMask[static_cast<size_t>(r)] = cur;
                compVal[static_cast<size_t>(r)] = i;
            }
        }

        // 每块连一条最大出边
        for (int i = 0; i < D; i++) {
            if (findRoot(i) != i) continue;
            const int x = compVal[static_cast<size_t>(i)];
            if (x < 0) continue;
            const int cur = myMask[static_cast<size_t>(x)];
            const int h = hom[static_cast<size_t>(cur)];
            int y = -1;
            if (h == -1) {
                const int r1 = rep1[static_cast<size_t>(cur)];
                const int r2 = rep2[static_cast<size_t>(cur)];
                // comp[] 是本轮开始时的块号：至少有一个与 x 的起始块不同
                if (r1 >= 0 && comp[static_cast<size_t>(r1)] != comp[static_cast<size_t>(x)]) {
                    y = r1;
                } else {
                    y = r2;
                }
            } else if (h > 0) {
                y = rep1[static_cast<size_t>(cur)];
            }
            if (y < 0) continue;
            const int rx = findRoot(x);
            if (findRoot(y) == rx) continue;    // 本轮已被别的边并掉
            par[static_cast<size_t>(rx)] = findRoot(y);
            ans += static_cast<int64_t>(cur);
        }
    }

    printf("%lld\n", static_cast<long long>(ans));
    return 0;
}
