// LOJ 4322 「ROIR 2024 Day1」表格游戏
// 删行删列互不影响：最终表格 = 保留行集 R × 保留列集 C，和 = sum_{i in R, j in C} A[i][j]。
// 枚举所有列集（2^w），对每个列集把每行在 C 上的和当作行权值 g[i]，
// 行集折半枚举求子集和 = s（非负，可剪枝）。O(2^w * (2^(h/2) log 2^(h/2) + 2^(h/2))).
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;

int main() {
    int h, w;
    if (scanf("%d %d", &h, &w) != 2) return 0;
    vector<vector<ll>> A(h, vector<ll>(w));
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++) scanf("%lld", &A[i][j]);
    ll s;
    scanf("%lld", &s);
    int W = 1 << w;
    vector<vector<ll>> f(h, vector<ll>(W));  // f[i][mask] = 第 i 行在列集 mask 上的和
    for (int i = 0; i < h; i++) {
        f[i][0] = 0;
        for (int mask = 1; mask < W; mask++) {
            int b = __builtin_ctz(mask);
            f[i][mask] = f[i][mask ^ (1 << b)] + A[i][b];
        }
    }
    int h1 = h / 2, h2 = h - h1;
    int S1 = 1 << h1, S2 = 1 << h2;
    vector<ll> v1(S1), v2(S2), sorted(S1), g(h);
    vector<int> ord(S1);
    for (int cm = 0; cm < W; cm++) {
        ll tot = 0;
        for (int i = 0; i < h; i++) { g[i] = f[i][cm]; tot += g[i]; }
        if (tot < s) continue;  // 全为正，行集和不超过 tot
        v1[0] = 0;
        for (int mask = 1; mask < S1; mask++) {
            int b = __builtin_ctz(mask);
            v1[mask] = v1[mask ^ (1 << b)] + g[b];
        }
        v2[0] = 0;
        for (int mask = 1; mask < S2; mask++) {
            int b = __builtin_ctz(mask);
            v2[mask] = v2[mask ^ (1 << b)] + g[h1 + b];
        }
        for (int k = 0; k < S1; k++) ord[k] = k;
        sort(ord.begin(), ord.end(), [&](int x, int y) { return v1[x] < v1[y]; });
        for (int k = 0; k < S1; k++) sorted[k] = v1[ord[k]];
        for (int m2 = 0; m2 < S2; m2++) {
            ll need = s - v2[m2];
            if (need < 0) continue;
            int p = (int)(lower_bound(sorted.begin(), sorted.end(), need) - sorted.begin());
            if (p < S1 && sorted[p] == need) {
                int rows = ord[p] | (m2 << h1);
                vector<pair<int, int>> ops;
                for (int i = 0; i < h; i++) if (!((rows >> i) & 1)) ops.push_back({1, i + 1});
                for (int j = 0; j < w; j++) if (!((cm >> j) & 1)) ops.push_back({2, j + 1});
                printf("YES\n%d\n", (int)ops.size());
                for (auto &o : ops) printf("%d %d\n", o.first, o.second);
                return 0;
            }
        }
    }
    printf("NO\n");
    return 0;
}
