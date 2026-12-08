#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXV = 100002;
static vector<int> ys[MAXV + 1];
static vector<int> tr[MAXV + 1];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> a(n + 1), L(n + 1), R(n + 1);
    for (int i = 1; i <= n; i++) { scanf("%d", &a[i]); L[i] = R[i] = a[i]; }
    for (int t = 0; t < m; t++) {
        int x, y; scanf("%d %d", &x, &y);
        if (x < 1 || x > n) continue;
        if (y < L[x]) L[x] = y;
        if (y > R[x]) R[x] = y;
    }
    // offline: collect inner coordinates
    for (int i = 1; i <= n; i++) {
        int u = a[i];
        if (u < 1) u = 1;
        if (u > MAXV) u = MAXV;
        for (int k = u; k <= MAXV; k += k & (-k)) ys[k].push_back(R[i]);
    }
    for (int k = 1; k <= MAXV; k++) {
        sort(ys[k].begin(), ys[k].end());
        ys[k].erase(unique(ys[k].begin(), ys[k].end()), ys[k].end());
        tr[k].assign(ys[k].size() + 1, 0);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        int U = min(max(L[i], 0), MAXV);
        int V = a[i];
        int best = 0;
        for (int k = U; k > 0; k -= k & (-k)) {
            int pos = (int)(upper_bound(ys[k].begin(), ys[k].end(), V) - ys[k].begin());
            for (int j = pos; j > 0; j -= j & (-j)) if (tr[k][j] > best) best = tr[k][j];
        }
        int dp = best + 1;
        if (dp > ans) ans = dp;
        int u = a[i];
        if (u < 1) u = 1;
        if (u > MAXV) u = MAXV;
        for (int k = u; k <= MAXV; k += k & (-k)) {
            int pos = (int)(lower_bound(ys[k].begin(), ys[k].end(), R[i]) - ys[k].begin()) + 1;
            for (int j = pos; j < (int)tr[k].size(); j += j & (-j)) if (tr[k][j] < dp) tr[k][j] = dp;
        }
    }
    printf("%d\n", ans);
    return 0;
}
