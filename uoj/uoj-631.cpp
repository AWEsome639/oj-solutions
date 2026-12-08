// UOJ #631 【UR #21】士兵调度  —— 输出方案（构造题，标准 IO + main）
// 读入 limitn, limitm, minS；输出 n / n 个初始坐标 / m / m 次移动。
// 模型：士兵 = 二部图的边(列 x, 行 y)。type0 = 合并两列(源列并入吸收列)，type1 = 合并两行。
// 士兵分组 = (同列人数 > 同行人数 ? 0 : 1)。一次合并的翻转数 = 两线中“行/列人数落在
// [p, p+q) 窗口内”的边数（p,q 为两条线合并前的人数）。
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

struct Move { int t; long long a, b; };

int main(){
    long long N = 0, M = 0, S = 0;
    if (scanf("%lld %lld %lld", &N, &M, &S) != 3) abort();

    vector<pair<long long,long long> > pts;
    vector<Move> mv;

    if (N <= 2000 || M < 100) {
        // 方案 A：对角线（全员各度 1，全部第 2 组），把单位列两两合并。
        // 每次合并 p=q=1，两边的行度都为 1 ∈ [1,2)，故两条线全部翻转 => 每次 +2，
        // n 名士兵 n/2 次移动 => S = n（上界：一次合并最多翻 p+q=2 个）。
        long long n = 2 * min(N / 2, M);
        if (n > N) n = N - (N % 2);
        if (n < 0) n = 0;
        for (long long i = 0; i < n; ++i) pts.push_back(make_pair(i, i));
        for (long long j = 0; j < n / 2; ++j) mv.push_back(Move{0, 2*j, 2*j + 1});
    } else {
        // 方案 B：k-正则二部循环结构。V 列、V 行，列 i 连行 (i+j) mod V (j<k)。
        // 每列每行度数都恰为 k。列 i 与列 i+V/2 的邻域互不相交（2k<=V），
        // 合并时 p=q=k，两侧行度 k ∈ [k,2k) => 两条线全部翻转 => 每次 +2k。
        // 做 V/2 次 => S = V*k = n。
        long long A = min(M, min(N / 2, (long long)50000));
        if (A < 1) A = 1;
        long long V = 2 * A;
        long long k = N / V;
        if (k > V / 2) k = V / 2;
        if (k < 1) k = 1;
        for (long long i = 0; i < V; ++i)
            for (long long j = 0; j < k; ++j)
                pts.push_back(make_pair(i, (i + j) % V));
        for (long long i = 0; i < V / 2; ++i)
            mv.push_back(Move{0, i, i + V / 2});
    }

    // 硬约束：超限即 abort()，绝不静默截断
    if ((long long)pts.size() > N) abort();
    if ((long long)mv.size() > M) abort();
    for (size_t i = 0; i < pts.size(); ++i) {
        if (pts[i].first < 0 || pts[i].first > 1000000000LL) abort();
        if (pts[i].second < 0 || pts[i].second > 1000000000LL) abort();
    }
    for (size_t i = 0; i < mv.size(); ++i) {
        if (mv[i].a < 0 || mv[i].a > 1000000000LL) abort();
        if (mv[i].b < 0 || mv[i].b > 1000000000LL) abort();
    }

    printf("%lld\n", (long long)pts.size());
    for (size_t i = 0; i < pts.size(); ++i) printf("%lld %lld\n", pts[i].first, pts[i].second);
    printf("%lld\n", (long long)mv.size());
    for (size_t i = 0; i < mv.size(); ++i) printf("%d %lld %lld\n", mv[i].t, mv[i].a, mv[i].b);
    return 0;
}
