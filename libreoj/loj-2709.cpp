#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> v(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &v[i]);
    int K = (n + 1) / 2;
    vector<long long> a(2 * n);
    for (int i = 0; i < 2 * n; ++i) a[i] = v[i % n];
    vector<long long> pref(2 * n + 1, 0);
    for (int i = 0; i < 2 * n; ++i) pref[i + 1] = pref[i] + a[i];
    auto window = [&](int s) { return pref[s + K] - pref[s]; };
    multiset<long long> ms;
    vector<long long> ans(n, LLONG_MAX);
    for (int x = 0; x < 2 * n; ++x) {
        if (x <= 2 * n - K) ms.insert(window(x));
        if (x - K >= 0) ms.erase(ms.find(window(x - K)));
        ans[x % n] = min(ans[x % n], *ms.begin());
    }
    long long out = 0;
    for (int i = 0; i < n; ++i) out = max(out, ans[i]);
    printf("%lld\n", out);
    return 0;
}
// Time: O(n log n), Memory: O(n)
