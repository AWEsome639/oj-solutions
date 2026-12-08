// LOJ 6012 「网络流 24 题」分配问题
// 最小/最大权完美匹配：KM(Hungarian) O(n^3)，负数先整体平移变成非负。
#include <bits/stdc++.h>
using namespace std;

static const long long INF = (long long)4e18;

// 求 n x n 非负矩阵的最小权完美匹配代价
long long hungarian(const vector<vector<long long>> &a, int n) {
    vector<long long> u(n + 1, 0), v(n + 1, 0);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<long long> minv(n + 1, INF);
        vector<char> used(n + 1, 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            long long delta = INF;
            for (int j = 1; j <= n; ++j)
                if (!used[j]) {
                    long long cur = a[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
            for (int j = 0; j <= n; ++j) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    long long res = 0;
    for (int j = 1; j <= n; ++j) res += a[p[j]][j];
    return res;
}

// 对矩阵做整体平移，使其元素全 >= 0，再求最小匹配；offset 就是平移量
long long minAssignment(const vector<vector<long long>> &a, int n) {
    long long mn = INF;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) mn = min(mn, a[i][j]);
    long long shift = mn < 0 ? -mn : 0;
    vector<vector<long long>> b(n + 1, vector<long long>(n + 1));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) b[i][j] = a[i][j] + shift;
    return hungarian(b, n) - shift * (long long)n;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<long long>> a(n + 1, vector<long long>(n + 1));
    long long mn = INF, mx = -INF;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            scanf("%lld", &a[i][j]);
            mn = min(mn, a[i][j]);
            mx = max(mx, a[i][j]);
        }

    long long minCost = minAssignment(a, n);

    // 最大值 = -最小值(-a)
    vector<vector<long long>> neg(n + 1, vector<long long>(n + 1));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) neg[i][j] = -a[i][j];
    long long maxCost = -minAssignment(neg, n);

    printf("%lld\n%lld\n", minCost, maxCost);
    return 0;
}
