#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a.begin(), a.end());
    long long ans = 0;
    for (int j = 0; j < n; ++j) {
        // a[i] >= ceil(9*a[j]/10)
        long long thr = (9LL * a[j] + 9) / 10;
        int pos = lower_bound(a.begin(), a.begin() + j, thr) - a.begin();
        ans += j - pos;
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(N log N), Memory: O(N)
