// UOJ #495 新年的促销  (standard IO, requires main)
#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n, m, a, b;
    if (scanf("%d %d %d %d", &n, &m, &a, &b) != 4) return 0;
    std::vector<int> w(n), p(n);
    for (int i = 0; i < n; i++) scanf("%d", &w[i]);
    for (int i = 0; i < n; i++) scanf("%d", &p[i]);

    // sort by weight descending: then free items always precede skipped items
    std::vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i;
    std::sort(ord.begin(), ord.end(), [&](int x, int y) {
        if (w[x] != w[y]) return w[x] > w[y];
        return p[x] < p[y];
    });
    std::vector<long long> W(n + 1, 0);
    for (int i = 0; i < n; i++) W[i + 1] = W[i] + w[ord[i]];

    // f[k] = floor(k/a)+floor(k/b); h[g] = min k with f[k] >= g
    std::vector<int> f(n + 1);
    for (int k = 0; k <= n; k++) f[k] = k / a + k / b;
    const int INFK = 1000000;
    std::vector<int> h(n + 1, INFK);
    h[0] = 0;
    {
        int kk = 0;
        for (int g = 1; g <= n; g++) {
            while (kk <= n && f[kk] < g) kk++;
            h[g] = (kk <= n) ? kk : INFK;
        }
    }

    // costPref[r][t] = sum of t smallest prices among the first r items (desc order)
    std::vector<std::vector<int> > costPref(n + 1);
    {
        std::vector<int> cur;
        costPref[0].assign(1, 0);
        for (int r = 1; r <= n; r++) {
            int pr = p[ord[r - 1]];
            cur.insert(std::lower_bound(cur.begin(), cur.end(), pr), pr);
            costPref[r].resize(r + 1);
            costPref[r][0] = 0;
            for (int t = 1; t <= r; t++)
                costPref[r][t] = costPref[r][t - 1] + cur[t - 1];
        }
    }

    const int NEG = -1000000000;
    const int cols = m + 1;
    // dp[c][j] = max weight picking exactly c items from the current suffix
    //            with total price <= j
    std::vector<int> dp((size_t)(n + 1) * cols, NEG);
    for (int j = 0; j <= m; j++) dp[j] = 0;  // row c = 0

    std::vector<int> ans(m + 1, 0);
    std::vector<int> curmax(cols, NEG);

    for (int r = n; r >= 0; r--) {
        // prefix length r (all taken), suffix = items r..n-1
        const int maxc = n - r;
        int curL = maxc + 1;
        for (int j = 0; j <= m; j++) curmax[j] = NEG;
        for (int p1 = 0; p1 <= r; p1++) {
            int g = r - p1;               // free items inside the prefix
            int L;
            if (g == 0) {
                L = 0;
            } else {
                int need = h[g];
                if (need >= INFK) continue;
                L = need - p1;
                if (L < 0) L = 0;
                if (L > maxc) continue;
            }
            while (curL > L) {            // absorb row curL-1
                curL--;
                const int* src = &dp[(size_t)curL * cols];
                for (int j = 0; j <= m; j++)
                    if (src[j] > curmax[j]) curmax[j] = src[j];
            }
            const int c1 = costPref[r][p1];
            if (c1 > m) continue;
            const long long base = W[r];
            for (int j = c1; j <= m; j++) {
                int cv = curmax[j - c1];
                if (cv < 0) continue;
                long long val = base + cv;
                if (val > ans[j]) ans[j] = (int)val;
            }
        }
        if (r > 0) {
            int wi = w[ord[r - 1]], pi = p[ord[r - 1]];
            if (pi <= m) {
                for (int c = maxc + 1; c >= 1; c--) {
                    int* dst = &dp[(size_t)c * cols];
                    const int* src = &dp[(size_t)(c - 1) * cols];
                    for (int j = pi; j <= m; j++) {
                        int cand = src[j - pi] + wi;
                        if (cand > dst[j]) dst[j] = cand;
                    }
                }
            }
        }
    }
    for (int j = 1; j <= m; j++) if (ans[j] < ans[j - 1]) ans[j] = ans[j - 1];
    for (int j = 1; j <= m; j++) printf("%d%c", ans[j], j == m ? '\n' : ' ');
    return 0;
}
