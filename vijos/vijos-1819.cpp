// Vijos P1819 航空管制 (NOI2010)
//
// 约束：航班 i 的起飞序号 <= k_i（截止），且给定 a 先于 b 的偏序，跑道只有一条。
// 第一问：任一可行起飞序列。
// 第二问：每个航班在所有可行序列中的最小起飞序号。
//
// 做法：倒序填槽（Lawler 算法）。
//   把序列从第 n 个位置往回填；某航班只有在它的所有"后继"都已排好时才可选。
//   每步在可选集合里取 k 最大的那个填当前槽；若最大 k < 当前槽号则无解。
//   （这正是 1|prec|Lmax 的 Lawler 贪心，Lmax<=0 即可行。）
// 第一问 = 该贪心一次。
// 第二问 = 对每个 i，把 i 扣住不放：每步仍取"除 i 外 k 最大"的航班；
//   当剩下的可选航班里没有 k >= 当前槽号的（即这个槽谁也放不下）时，
//   只能让 i 占这个槽 —— 这个槽号就是 i 的最小起飞序号。
//   复杂度 O(n*(n+m) log n)，n<=2000, m<=10000。
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <cstdlib>

static const int MAXN = 2005;

static int n, m;
static int K[MAXN];
static int outdeg[MAXN];                 // 航班的后继边数
static std::vector<int> pred[MAXN];      // pred[b] = 所有 a，满足 a 必须先于 b
static int cnt[MAXN];

// 大根堆：k 最大优先；k 相同时编号小的优先
struct Cmp {
    bool operator()(const std::pair<int,int>& a, const std::pair<int,int>& b) const {
        if (a.first != b.first) return a.first < b.first;   // k 大的优先
        return a.second > b.second;                          // k 相同 -> 编号小的优先
    }
};
typedef std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int> >, Cmp> Heap;

static int seq[MAXN];
static int minpos[MAXN];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &K[i]);
    for (int i = 0; i < m; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) break;
        if (a < 1 || a > n || b < 1 || b > n) continue;
        pred[b].push_back(a);
        ++outdeg[a];
    }

    // ---------- 第一问：一个可行起飞序列 ----------
    memcpy(cnt, outdeg, sizeof(int) * (n + 2));
    Heap h;
    for (int v = 1; v <= n; ++v)
        if (cnt[v] == 0) h.push(std::make_pair(K[v], v));
    for (int p = n; p >= 1; --p) {
        std::pair<int,int> top = h.top(); h.pop();
        int v = top.second;
        seq[p] = v;
        for (size_t e = 0; e < pred[v].size(); ++e) {
            int y = pred[v][e];
            if (--cnt[y] == 0) h.push(std::make_pair(K[y], y));
        }
    }
    for (int p = 1; p <= n; ++p) {
        if (p > 1) putchar(' ');
        printf("%d", seq[p]);
    }
    putchar('\n');

    // ---------- 第二问：每个航班的最小起飞序号 ----------
    for (int i = 1; i <= n; ++i) {
        memcpy(cnt, outdeg, sizeof(int) * (n + 2));
        Heap g;
        for (int v = 1; v <= n; ++v)
            if (cnt[v] == 0 && v != i) g.push(std::make_pair(K[v], v));
        int ans = 0;
        for (int p = n; p >= 1; --p) {
            if (!g.empty() && g.top().first >= p) {
                int v = g.top().second; g.pop();
                for (size_t e = 0; e < pred[v].size(); ++e) {
                    int y = pred[v][e];
                    if (--cnt[y] == 0 && y != i) g.push(std::make_pair(K[y], y));
                }
            } else {
                ans = p;      // 这个槽只能留给 i
                break;
            }
        }
        minpos[i] = ans;
    }
    for (int i = 1; i <= n; ++i) {
        if (i > 1) putchar(' ');
        printf("%d", minpos[i]);
    }
    putchar('\n');
    return 0;
}
