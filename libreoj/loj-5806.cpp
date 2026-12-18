#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    if (fopen("crystal.in", "r")) {
        freopen("crystal.in", "r", stdin);
        freopen("crystal.out", "w", stdout);
    }
    int n; ll m;
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    sort(a.begin(), a.end());
    vector<lll> pre(n + 1, 0);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];
    int ans = 1;
    int l = 0;
    for (int r = 0; r < n; ++r) {
        while (l < r) {
            ll k = r - l + 1;
            lll cost = (lll)k * a[r] - (pre[r + 1] - pre[l]);
            if (cost <= m) break;
            ++l;
        }
        {
            ll k = r - l + 1;
            lll cost = (lll)k * a[r] - (pre[r + 1] - pre[l]);
            if (cost > m) { l = r + 1; continue; }
        }
        ans = max(ans, (int)(r - l + 1));
    }
    printf("%d\n", ans);
    return 0;
}
