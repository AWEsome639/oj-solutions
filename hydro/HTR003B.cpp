#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (1LL << 62);

int main() {
    int n, a, b;
    if (scanf("%d %d %d", &n, &a, &b) != 3) return 0;
    int W = b + 1;
    vector<ll> dp((size_t)(a + 1) * W, INF);
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        int x, y; ll w;
        scanf("%d %d %lld", &x, &y, &w);
        for (int g = a; g >= 0; g--) {
            int ng = g + x; if (ng > a) ng = a;
            ll* rowG = &dp[(size_t)g * W];
            ll* rowNG = &dp[(size_t)ng * W];
            for (int s = b; s >= 0; s--) {
                ll cur = rowG[s];
                if (cur == INF) continue;
                int ns = s + y; if (ns > b) ns = b;
                ll nv = cur + w;
                if (nv < rowNG[ns]) rowNG[ns] = nv;
            }
        }
    }
    printf("%lld\n", dp[(size_t)a * W + b]);
    return 0;
}
