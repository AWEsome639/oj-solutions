#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;
/* Idea:
   exactly m cups are brewed, the k-th cup is shared by (m-k+1) students.
   For a fixed colour pattern only the counts matter: using the r cheapest red
   and g cheapest green teas is optimal, and they are poured in increasing
   price order (rearrangement inequality, weights decrease over time).
   dp[r] over 9 states (colour of last cup, colour of the one before). */
int main(){
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    vector<int> red, green;
    red.reserve(n); green.reserve(n);
    for (int i = 0; i < n; ++i) {
        int c, s;
        scanf("%d %d", &c, &s);
        if (s) red.push_back(c); else green.push_back(c);
    }
    sort(red.begin(), red.end());
    sort(green.begin(), green.end());
    int R = (int)red.size(), G = (int)green.size();
    /* state = last*3 + second; colours: 0 green, 1 red, 2 none */
    vector<ll> cur((m + 1) * 9, INF), nxt((m + 1) * 9, INF);
    cur[2 * 3 + 2] = 0;
    for (int t = 0; t < m; ++t) {
        fill(nxt.begin(), nxt.end(), INF);
        ll w = m - t;
        int rlo = max(0, t - G), rhi = min(t, R);
        for (int r = rlo; r <= rhi; ++r) {
            int g = t - r;
            ll *base = &cur[r * 9];
            for (int st = 0; st < 9; ++st) {
                ll v = base[st];
                if (v == INF) continue;
                int last = st / 3, second = st % 3;
                if (r < R && !(last == 1 && second == 1)) {
                    ll nv = v + (ll)red[r] * w;
                    ll &d = nxt[(r + 1) * 9 + (3 + last)];
                    if (nv < d) d = nv;
                }
                if (g < G && !(last == 0 && second == 0)) {
                    ll nv = v + (ll)green[g] * w;
                    ll &d = nxt[r * 9 + last];
                    if (nv < d) d = nv;
                }
            }
        }
        cur.swap(nxt);
    }
    ll ans = INF;
    int rlo = max(0, m - G), rhi = min(m, R);
    for (int r = rlo; r <= rhi; ++r)
        for (int st = 0; st < 9; ++st)
            if (cur[r * 9 + st] < ans) ans = cur[r * 9 + st];
    printf("%lld\n", ans);
    return 0;
}
