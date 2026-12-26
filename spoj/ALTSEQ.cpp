#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<ll> a(N);
    for (int i = 0; i < N; i++) scanf("%lld", &a[i]);
    vector<int> dp(N, 1);
    int ans = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < i; j++) {
            ll aj = a[j] < 0 ? -a[j] : a[j];
            ll ai = a[i] < 0 ? -a[i] : a[i];
            if (aj < ai && ((a[j] > 0) != (a[i] > 0))) {
                if (dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
            }
        }
        if (dp[i] > ans) ans = dp[i];
    }
    if (N == 0) ans = 0;
    printf("%d\n", ans);
    return 0;
}
