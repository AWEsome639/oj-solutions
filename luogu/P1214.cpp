// P1214 [USACO1.4] 等差数列：在双平方数集合中找长度为 n 的等差数列
// 做法：bitset 标记双平方数；对每个公差 b，把 S 右移 b、2b、… 后与 S 求交，
//       交集中为 1 的 a 就是「a, a+b, ..., a+(n-1)b 全在集合里」
#include <cstdio>
#include <bitset>
#include <vector>
#include <algorithm>
using namespace std;
static const int MAXV = 125001;
static bitset<MAXV + 64> S;
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int p = 0; p <= m; ++p)
        for (int q = 0; q <= m; ++q) S.set(p * p + q * q);
    int maxV = 2 * m * m;
    vector<pair<int,int>> res;            // (b, a) 便于按 b 再按 a 排序
    for (int b = 1; b * (n - 1) <= maxV; ++b) {
        static bitset<MAXV + 64> t;
        t = S;
        t >>= b;                          // t[a] = S[a+b]
        bitset<MAXV + 64> acc = S & t;
        for (int k = 2; k < n; ++k) {
            t >>= b;                      // t[a] = S[a+k*b]
            acc &= t;
            if (acc.none()) break;
        }
        for (int a = 0; a + (n - 1) * b <= maxV; ++a)
            if (acc.test(a)) res.push_back(make_pair(b, a));
    }
    if (res.empty()) { printf("NONE\n"); return 0; }
    sort(res.begin(), res.end());
    for (size_t i = 0; i < res.size(); ++i) printf("%d %d\n", res[i].second, res[i].first);
    return 0;
}
