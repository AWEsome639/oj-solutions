/* PCPC12H - Beggars
   Two beggars on a line, each mosque (x, t, money) pays if someone is
   standing there at time t. Travel time between mosques = |dx|.
   dp[i][j]: last mosque collected by one beggar is i, the other's last is j
   (j = -1 -> the other beggar is still free to start anywhere).
*/
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

struct M { long long x, t, m; };

static bool cmpT(const M &a, const M &b) {
    if (a.t != b.t) return a.t < b.t;
    return a.x < b.x;
}

int main() {
    while (true) {
        int n;
        if (scanf("%d", &n) != 1) break;
        if (n == 0) break;
        vector<M> v(n);
        for (int i = 0; i < n; i++) scanf("%lld %lld %lld", &v[i].x, &v[i].t, &v[i].m);
        sort(v.begin(), v.end(), cmpT);
        /* dp[i][j+1], j = -1 .. i-1 */
        vector<vector<long long> > dp(n, vector<long long>(n + 1, -1));
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            dp[i][0] = v[i].m;              /* other beggar still free */
            if (dp[i][0] > ans) ans = dp[i][0];
        }
        for (int i = 0; i < n; i++) {
            for (int jj = 0; jj <= i; jj++) {
                long long best = dp[i][jj];
                if (best < 0) continue;
                int j = jj - 1;
                for (int k = i + 1; k < n; k++) {
                    long long cand = -1;
                    /* beggar at i goes to k */
                    if (v[k].t - v[i].t >= llabs(v[k].x - v[i].x))
                        cand = best + v[k].m;
                    if (cand > dp[k][jj]) { dp[k][jj] = cand; }
                    /* beggar at j (or free) goes to k */
                    bool ok;
                    if (j < 0) ok = true;
                    else ok = (v[k].t - v[j].t >= llabs(v[k].x - v[j].x));
                    if (ok) {
                        long long cand2 = best + v[k].m;
                        if (cand2 > dp[k][i + 1]) dp[k][i + 1] = cand2;
                    }
                }
                if (best > ans) ans = best;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
