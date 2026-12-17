#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    freopen("bracket.in", "r", stdin);
    freopen("bracket.out", "w", stdout);

    int n, x, y;
    if (scanf("%d %d %d", &n, &x, &y) != 3) return 0;
    static char s[800005];
    scanf("%s", s + 1);
    vector<ll> w(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &w[i]);

    // Parse bracket sequence: node = each left bracket, depth = its level.
    vector<int> dep(n + 1, 0);
    vector<int> cnt(n + 2, 0);
    int t = 0, d = 0, D = 0;
    for (int i = 1; i <= 2 * n; ++i) {
        if (s[i] == '(') {
            ++d; ++t;
            dep[t] = d;
            ++cnt[d];
            if (d > D) D = d;
        } else {
            --d;
        }
    }
    vector<vector<ll>> byDepth(D + 1);
    for (int i = 1; i <= n; ++i) byDepth[dep[i]].push_back(w[i]);
    vector<ll> minW(D + 1, 0), maxW(D + 1, 0);
    for (int i = 1; i <= D; ++i) {
        ll mn = LLONG_MAX, mx = LLONG_MIN;
        for (ll v : byDepth[i]) { mn = min(mn, v); mx = max(mx, v); }
        minW[i] = mn; maxW[i] = mx;
    }

    if (x == 0 && y == 0) {
        printf("0\n");
        return 0;
    }

    if (x == 1 && y == 1) {
        // At each level: cost = sum + (a-2)*min, carry all but maximum.
        multiset<ll> ms;
        ll sum = 0, ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (i <= D) for (ll v : byDepth[i]) { ms.insert(v); sum += v; }
            if (ms.empty()) continue;
            int a = (int)ms.size();
            if (a >= 2) {
                ll mn = *ms.begin();
                ans += sum + (ll)(a - 2) * mn;
            }
            multiset<ll>::iterator it = prev(ms.end());
            sum -= *it;
            ms.erase(it);
        }
        printf("%lld\n", ans);
        return 0;
    }

    if (x == 0 && y == 1) {
        // At each level: cost = sum - max, carry all but maximum.
        priority_queue<ll> pq;
        ll sum = 0, ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (i <= D) for (ll v : byDepth[i]) { pq.push(v); sum += v; }
            if (pq.empty()) continue;
            ll mx = pq.top(); pq.pop();
            sum -= mx;
            ans += sum;
        }
        printf("%lld\n", ans);
        return 0;
    }

    // x == 1, y == 0
    // Level sizes a[i]: a[1]=cnt[1], a[i]=cnt[i]+a[i-1]-1.
    vector<int> a(n + 1, 0);
    a[1] = cnt[1];
    for (int i = 2; i <= n; ++i) a[i] = cnt[i] + a[i - 1] - 1;

    ll W = 0;
    for (int i = 1; i <= n; ++i) W += w[i];

    // cost = W + sum_{a>=3} (a-2)*min(active) - sum_{a==1} sole weight.
    ll G = 0;
    int i0 = 1;
    while (i0 <= n && a[i0] == 1) {
        G -= minW[i0];
        ++i0;
    }
    if (i0 > n) {
        printf("%lld\n", W + G);
        return 0;
    }

    int p = -1;
    for (int j = i0; j <= n; ++j) if (a[j] >= 3) { p = j; break; }
    if (p == -1) {
        // Only a==2 levels remain (corridor), then the final a==1.
        ll F = 0;
        for (int j = i0; j <= D; ++j) F = max(F, maxW[j]);
        printf("%lld\n", W + G - F);
        return 0;
    }
    int q = p;
    while (q + 1 <= n && a[q + 1] >= 3) ++q;

    bool hasCorr = (p > i0);
    ll minCorr = LLONG_MAX, maxCorr = LLONG_MIN;
    if (hasCorr) {
        for (int j = i0; j < p; ++j) {
            minCorr = min(minCorr, minW[j]);
            maxCorr = max(maxCorr, maxW[j]);
        }
    }
    ll restMax = 0;
    for (int j = p; j <= D; ++j) restMax = max(restMax, maxW[j]);

    const ll INF = (1LL << 60);
    ll ans = LLONG_MAX;
    for (int cas = 0; cas < (hasCorr ? 2 : 1); ++cas) {
        ll v = hasCorr ? (cas == 0 ? minCorr : maxCorr) : 0;
        ll Gv = G;
        ll cur = hasCorr ? v : INF;
        ll rel = INF;
        for (int j = p; j <= q; ++j) {
            if (j <= D) rel = min(rel, minW[j]);
            ll m = min(cur, rel);
            Gv += (ll)(a[j] - 2) * m;
        }
        ll F = hasCorr ? max(restMax, v) : restMax;
        Gv -= F;
        ans = min(ans, W + Gv);
    }
    printf("%lld\n", ans);
    return 0;
}
