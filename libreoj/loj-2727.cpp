// LibreOJ #2727 「JOI 2015 Final」舞会
// 做法：二分答案 + 0/1 归约 + 多数树最小代价 DP，O(N log N)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 1;

    vector<long long> fix(N + 1, 0);
    vector<char> isFix(N + 1, 0);
    vector<long long> all;
    all.reserve(N);

    for (int i = 1; i <= M; i++) {
        long long d; int p;
        scanf("%lld %d", &d, &p);
        fix[p] = d; isFix[p] = 1;
        all.push_back(d);
    }
    const int F = N - M;                 // 自由贵族个数
    vector<long long> fre(F);
    for (int i = 0; i < F; i++) { scanf("%lld", &fre[i]); all.push_back(fre[i]); }
    sort(fre.begin(), fre.end());        // 自由位里"够大"的元素个数可二分查

    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());

    // 队列每次取队首 3 个、把中位数排到队尾；设阈值 x 后只剩 0/1，
    // 队尾收到的正是三者的多数位。于是过程等价于一棵 3 叉多数树：
    // 第 1..N 个 token 是输入位，第 N+j 个 token = maj(3j-2, 3j-1, 3j)，
    // 共 (N-1)/2 次合并，根为最后剩下的那一位。
    const int steps = (N - 1) / 2;
    const int root  = N + steps;
    const long long INF = (long long)1e15;   // “不可能为 1”的饱和标记
    vector<long long> cost(root + 1);

    auto feasible = [&](long long x) -> bool {
        // 叶子代价 = 让它这一位为 1 需要占用的"自由 1"个数
        for (int p = 1; p <= N; p++)
            cost[p] = isFix[p] ? (fix[p] >= x ? 0 : INF) : 1;
        // 内部结点 = 至少 2 个孩子为 1，取代价最小的两个相加（子树互不相交）
        for (int k = N + 1; k <= root; k++) {
            int b = 3 * (k - N) - 2;
            long long p = cost[b], q = cost[b + 1], r = cost[b + 2];
            if (p > q) swap(p, q);
            if (q > r) swap(q, r);
            if (p > q) swap(p, q);
            long long s = p + q;
            cost[k] = (s > INF ? INF : s);   // 饱和：仅为防累加溢出，语义仍是“不可能”
        }
        long long K = (long long)(fre.end() - lower_bound(fre.begin(), fre.end(), x));
        return cost[root] <= K;
    };

    int lo = 0, hi = (int)all.size() - 1, ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (feasible(all[mid])) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%lld\n", all[ans]);
    return 0;
}
