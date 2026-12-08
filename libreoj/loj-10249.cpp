// LOJ #10249 「一本通 1.3 例 5」weight   (USACO 原题)
//
// 题意：给出被打乱的 2n 个数，它们是某数列 a[1..n] 的全部「前 k 项和 P[k]」(k=1..n)
//       与「后 j 项和 Q[j]」(j=1..n) 的多重集；且 a[i] 只能取自集合 S。
//       求字典序最小的原数列。
//
// 核心恒等式：P[k] + Q[n-k] = T（T = 总和），P[n] = Q[n] = T。
//   => 所有 < T 的给定值恰好成对 {x, T-x}，一为某项前缀和、一为对应后缀和，共 r=n-1 对；
//      T 恰出现 2 次且为最大值。
//   => 原问题等价于：找严格递增链 0=c[0]<c[1]<...<c[n]=T（相邻差 ∈ S），
//      且每对 {x,T-x} 恰贡献一个链值（x<=T/2 时链值取 x 记「低路」，取 T-x 记「高路」）。
//
// 结构：低路取的是各对的 min（x），按 x 升序；高路取的是各对的 max（T-x），
//       按链值升序即 x 降序。低路全部 <= T/2，高路全部 >= T/2，故链形如
//       「低路(A) ++ 桥 ++ 高路(B)」，A、B 是 r 个 x 的一个划分：
//         (1) A 按 x 升序，从 0 起每段差 ∈ S；
//         (2) B 按 x 升序，从 0 起每段差 ∈ S（高路反过来走，差的集合相同）；
//         (3) 桥 = T - max(x in A) - max(x in B) ∈ S（A 或 B 为空时对应 max 记 0）。
//
// 于是用 O(r^2) 的可行性 DP 判「从状态(最后一个A下标 i, 最后一个B下标 j)能否补完」，
// 再对链从左到右贪心取「最小的可行下一步」，即得字典序最小解（复杂度 O(n^2)）。

#include <cstdio>
#include <cstring>
#include <algorithm>

static const int MAXV = 500005;   // T <= n*500 <= 500000
static const int MAXN = 1005;

static int cnt[MAXV];             // 给定 2n 个数的计数
static bool inS[505];             // S 的成员标记（S ⊆ 1..500）
static int xv[MAXN];              // 配对后的 x 值（1 起，非降序）；xv[0] 视作 0
static bool consumed[MAXN];       // 下标是否已划入 A（低路）
static int ans[MAXN];

static int n = 0, T = 0, r = 0;
static unsigned char *fdp = 0;    // fdp[i*(r+1)+j]

static inline bool gapOK(int g) { return g >= 1 && g <= 500 && inS[g]; }

// f[i][j] = 已知 1..max(i,j) 的配对都已划分（A 最后为 i，B 最后为 j，0 表示该侧为空），
//           其余配对能否划分完并满足 (1)(2)(3)。
static void buildDP(void) {
    int W = r + 1;
    for (int m = r; m >= 0; --m) {
        for (int i = 0; i <= m; ++i) {
            // 状态 (i, m)
            unsigned char v;
            if (m == r) {
                v = gapOK(T - xv[i] - xv[m]) ? (unsigned char)1 : (unsigned char)0;
            } else {
                bool a = gapOK(xv[m + 1] - xv[i]) && fdp[(m + 1) * W + m] != 0;
                bool b = gapOK(xv[m + 1] - xv[m]) && fdp[i * W + (m + 1)] != 0;
                v = (a || b) ? (unsigned char)1 : (unsigned char)0;
            }
            fdp[i * W + m] = v;
            if (i != m) {
                // 状态 (m, i)
                unsigned char w;
                if (m == r) {
                    w = gapOK(T - xv[m] - xv[i]) ? (unsigned char)1 : (unsigned char)0;
                } else {
                    bool a = gapOK(xv[m + 1] - xv[m]) && fdp[(m + 1) * W + i] != 0;
                    bool b = gapOK(xv[m + 1] - xv[i]) && fdp[m * W + (m + 1)] != 0;
                    w = (a || b) ? (unsigned char)1 : (unsigned char)0;
                }
                fdp[m * W + i] = w;
            }
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    memset(cnt, 0, sizeof(cnt));
    memset(inS, 0, sizeof(inS));
    memset(consumed, 0, sizeof(consumed));
    int mx = 0;
    for (int i = 0; i < 2 * n; ++i) {
        int v;
        if (scanf("%d", &v) != 1) return 0;
        if (v > mx) mx = v;
        if (v >= 0 && v < MAXV) cnt[v]++;
    }
    int m = 0;
    if (scanf("%d", &m) != 1) return 0;
    int sList[505], ns = 0;
    for (int i = 0; i < m && i < 505; ++i) {
        int v;
        if (scanf("%d", &v) != 1) return 0;
        sList[ns++] = v;
    }
    std::sort(sList, sList + ns);
    for (int i = 0; i < ns; ++i) {
        if (i > 0 && sList[i] == sList[i - 1]) continue;
        if (sList[i] >= 1 && sList[i] <= 500) inS[sList[i]] = true;
    }
    T = mx;
    if (n <= 0 || T <= 0) return 0;

    // 必要条件：T 恰 2 次；0<v<T 时 cnt[v]==cnt[T-v]
    if (cnt[T] != 2) return 0;
    for (int v = 1; v < T; ++v) {
        if (cnt[v] != cnt[T - v]) return 0;
    }

    // 构造配对：只取 x = min(v, T-v) <= T/2
    r = 0;
    for (int v = 1; 2 * v <= T; ++v) {
        int c = cnt[v];
        if (v * 2 == T) {
            if (c % 2 != 0) return 0;
            c /= 2;
        }
        for (int t = 0; t < c && r < MAXN - 1; ++t) xv[++r] = v;
    }
    if (r != n - 1) return 0;     // 计数自洽性

    int W = r + 1;
    fdp = new unsigned char[(size_t)W * W];
    memset(fdp, 0, (size_t)W * W);
    buildDP();

    int lastA = 0, lastB = 0, cur = 0, placed = 0;
    bool ok = true;
    while (placed < n) {
        int choice = -1, newLastB = lastB;
        // 低路候选：下标 l 升序 => 链值升序
        int prevSkip = lastB;
        bool okSkip = true;
        for (int l = lastA + 1; l <= r; ++l) {
            if (l > lastA + 1) {          // 下标 l-1 被跳过（划入 B）
                int g = xv[l - 1] - (prevSkip ? xv[prevSkip] : 0);
                if (!gapOK(g)) { okSkip = false; break; }
                prevSkip = l - 1;
            }
            int g = xv[l] - cur;
            if (g > 500) break;           // x 升序，后面差更大
            if (okSkip && g >= 1 && gapOK(g) && fdp[l * W + prevSkip]) {
                choice = l;
                newLastB = prevSkip;
                break;
            }
        }
        if (choice >= 0) {
            ans[placed + 1] = xv[choice] - cur;
            ++placed;
            cur = xv[choice];
            lastA = choice;
            lastB = newLastB;
            consumed[choice] = true;
            continue;
        }
        // 该收低路、走完高路（剩余配对全部划入 B）
        int bList[MAXN], vb = 0, prevB = 0;
        bool okB = true;
        for (int j = 1; j <= r; ++j) {
            if (consumed[j]) continue;
            int g = xv[j] - (prevB ? xv[prevB] : 0);
            if (!gapOK(g)) { okB = false; break; }
            prevB = j;
            bList[vb++] = j;
        }
        if (!okB) { ok = false; break; }
        if (vb > 0) {
            int maxB = bList[vb - 1];
            int bridge = T - xv[maxB] - cur;
            if (!gapOK(bridge)) { ok = false; break; }
            ans[placed + 1] = bridge;
            ++placed;
            for (int t = vb - 1; t >= 1; --t) {   // 高路：x 降序的相邻差
                ans[placed + 1] = xv[bList[t]] - xv[bList[t - 1]];
                ++placed;
            }
            ans[placed + 1] = xv[bList[0]];       // 最后一步到 T
            ++placed;
        } else {
            int g = T - cur;                      // B 为空，直接收到 T
            if (!gapOK(g)) { ok = false; break; }
            ans[placed + 1] = g;
            ++placed;
        }
        break;
    }

    if (!ok || placed != n) return 0;
    for (int i = 1; i <= n; ++i) {
        if (i > 1) putchar(' ');
        printf("%d", ans[i]);
    }
    putchar('\n');
    delete[] fdp;
    return 0;
}
