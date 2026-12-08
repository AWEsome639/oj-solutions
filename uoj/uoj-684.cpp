// UOJ #684 【CSP-S 2021】廊桥分配
// 传统题：读入后输出一个整数。无 grader、无 checker。
//
// 做法：把“先到先得”看成给 n 个编号 1..n 的廊桥，飞机总是占用编号最小的空闲廊桥。
//   f(k) = 使用编号 <= k 的廊桥的飞机数 = 各编号使用次数的前缀和。
//   一只飞机用编号 r，等价于它至少需要 r 个廊桥才能停靠；因此 f(k) 随 k 单调，
//   且 f(k) = 有 k 个廊桥时真正停靠的飞机数（贪心“让出最早空出来的桥”等价性）。
//   于是答案 = max_{k=0..n} f1(k) + f2(n-k)，O((n+m) log(n+m))。
#include <cstdio>
#include <vector>
#include <algorithm>
#include <queue>
#include <functional>
#include <utility>

int main() {
    int n, m1, m2;
    if (scanf("%d %d %d", &n, &m1, &m2) != 3) return 0;

    std::vector<std::pair<int, int> > a1(m1), a2(m2);
    for (int i = 0; i < m1; ++i) scanf("%d %d", &a1[i].first, &a1[i].second);
    for (int i = 0; i < m2; ++i) scanf("%d %d", &a2[i].first, &a2[i].second);
    std::sort(a1.begin(), a1.end());
    std::sort(a2.begin(), a2.end());

    // 返回 cnt[r] = 使用编号 r 的飞机数，r in [1, n]；再取前缀和得 f(k)。
    // 廊桥空闲编号用最小堆；占用记录 (离开时刻, 编号) 用最小堆。
    struct Solver {
        int n;
        std::vector<int> cnt;
        void run(std::vector<std::pair<int, int> > &a) {
            cnt.assign(n + 2, 0);
            std::priority_queue<int, std::vector<int>, std::greater<int> > freeId;
            for (int i = 1; i <= n; ++i) freeId.push(i);
            std::priority_queue<std::pair<int, int>,
                                std::vector<std::pair<int, int> >,
                                std::greater<std::pair<int, int> > > busy;
            for (size_t k = 0; k < a.size(); ++k) {
                int arr = a[k].first, dep = a[k].second;
                while (!busy.empty() && busy.top().first < arr) {
                    freeId.push(busy.top().second);
                    busy.pop();
                }
                if (!freeId.empty()) {
                    int id = freeId.top();
                    freeId.pop();
                    ++cnt[id];
                    busy.push(std::make_pair(dep, id));
                }
                // 否则停远机位，不计数
            }
        }
    };

    Solver s1, s2;
    s1.n = n; s2.n = n;
    s1.run(a1);
    s2.run(a2);

    // f1[k], f2[k]：k 个廊桥时的停靠数
    std::vector<int> f1(n + 1, 0), f2(n + 1, 0);
    for (int k = 1; k <= n; ++k) {
        f1[k] = f1[k - 1] + s1.cnt[k];
        f2[k] = f2[k - 1] + s2.cnt[k];
    }
    long long best = 0;
    for (int k = 0; k <= n; ++k) {
        long long cur = (long long)f1[k] + f2[n - k];
        if (cur > best) best = cur;
    }
    printf("%lld\n", best);
    return 0;
}
