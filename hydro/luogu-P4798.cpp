#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    const int MOD = 1000007;

    // pm[i] = max of a[1..i]
    vector<int> pm(n + 2, 0);
    for (int i = 1; i <= n; ++i) pm[i] = max(pm[i - 1], a[i]);

    // need[k] = number of blocks existing just before position i = n-k
    vector<int> need(n + 1, 0);
    for (int k = 0; k <= n - 1; ++k) need[k] = pm[n - k - 1];

    // prev[m] = f(k,m): ways to fill k remaining positions when m blocks exist
    vector<int> prev(n + 2, 1), cur(n + 2, 0);

    long long ans = 1;
    for (int k = 0; k <= n - 1; ++k) {
        int m = need[k];
        if (m > 0) {
            int i = n - k;
            int smaller = a[i] - 1;
            if (smaller > m) smaller = m;
            ans = (ans + (long long)smaller * prev[m]) % MOD;
        }
        // advance row k -> row k+1
        int lim = n - k - 1;
        for (int t = 1; t <= lim; ++t) {
            cur[t] = (int)(((long long)t * prev[t] + prev[t + 1]) % MOD);
        }
        for (int t = 1; t <= lim; ++t) prev[t] = cur[t];
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
