// LOJ 10123 「一本通 4.2 练习 2」Balanced Lineup
// 区间最值：ST 表，O(N log N) 预处理 + O(1) 每次询问
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    int LOG = 1;
    while ((1 << LOG) <= N) ++LOG;
    vector<vector<int>> mx(LOG, vector<int>(N + 1)), mn(LOG, vector<int>(N + 1));
    for (int i = 1; i <= N; ++i) {
        scanf("%d", &mx[0][i]);
        mn[0][i] = mx[0][i];
    }
    for (int k = 1; k < LOG; ++k)
        for (int i = 1; i + (1 << k) - 1 <= N; ++i) {
            mx[k][i] = max(mx[k - 1][i], mx[k - 1][i + (1 << (k - 1))]);
            mn[k][i] = min(mn[k - 1][i], mn[k - 1][i + (1 << (k - 1))]);
        }
    while (Q--) {
        int A, B;
        scanf("%d %d", &A, &B);
        int k = 31 - __builtin_clz((unsigned)(B - A + 1));
        int hi = max(mx[k][A], mx[k][B - (1 << k) + 1]);
        int lo = min(mn[k][A], mn[k][B - (1 << k) + 1]);
        printf("%d\n", hi - lo);
    }
    return 0;
}
