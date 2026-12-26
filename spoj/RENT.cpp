#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<int> st(n), dur(n);
        vector<ll> price(n);
        for (int i = 0; i < n; i++) {
            scanf("%d %d %lld", &st[i], &dur[i], &price[i]);
        }
        vector<int> idx(n);
        for (int i = 0; i < n; i++) idx[i] = i;
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            if (st[a] != st[b]) return st[a] < st[b];
            if (dur[a] != dur[b]) return dur[a] < dur[b];
            return price[a] > price[b];
        });
        vector<int> s2(n), e2(n);
        vector<ll> p2(n);
        for (int i = 0; i < n; i++) {
            int k = idx[i];
            s2[i] = st[k];
            e2[i] = st[k] + dur[k];
            p2[i] = price[k];
        }
        vector<ll> dp(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            int j = (int)(lower_bound(s2.begin(), s2.end(), e2[i]) - s2.begin());
            if (j <= i) j = i + 1;
            ll take = p2[i] + dp[j];
            ll skip = dp[i + 1];
            dp[i] = max(skip, take);
        }
        printf("%lld\n", dp[0]);
    }
    return 0;
}
