// LOJ #514 「LibreOJ β Round #2」模拟只会猜题意
// best[len] = 长度恰为 len 的最大子段和；ans[x] = max_{len>=x} best[len]
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<long long> pre(n + 1, 0);
    for (int i = 1; i <= n; i++) { long long v; scanf("%lld", &v); pre[i] = pre[i - 1] + v; }
    vector<long long> best(n + 2, -(1LL << 60));
    for (int len = 1; len <= n; len++)
        for (int l = 1; l + len - 1 <= n; l++) {
            long long s = pre[l + len - 1] - pre[l - 1];
            if (s > best[len]) best[len] = s;
        }
    for (int len = n - 1; len >= 1; len--)
        if (best[len + 1] > best[len]) best[len] = best[len + 1];
    for (int i = 0; i < m; i++) {
        int x; scanf("%d", &x);
        printf("%lld\n", best[x]);
    }
    return 0;
}
