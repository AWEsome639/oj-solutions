#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    ll S;
    if (scanf("%lld", &S) != 1) return 0;
    vector<ll> T(n + 1, 0), F(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        ll t, c;
        scanf("%lld %lld", &t, &c);
        T[i] = T[i - 1] + t;
        F[i] = F[i - 1] + c;
    }
    ll Fn = F[n];
    vector<ll> dp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        ll best = LLONG_MAX;
        for (int j = 0; j < i; j++) {
            ll cand = dp[j] + T[i] * (F[i] - F[j]) + S * (Fn - F[j]);
            if (cand < best) best = cand;
        }
        dp[i] = best;
    }
    printf("%lld\n", dp[n]);
    return 0;
}
