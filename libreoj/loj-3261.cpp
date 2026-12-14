#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    vector<long long> a(n);
    long long total = 0;
    for (int i = 0; i < n; i++) { cin >> a[i]; total += a[i]; }
    long long pref = 0; __int128 best = -1; int ans = 1;
    for (int i = 0; i < n - 1; i++) {
        pref += a[i];
        __int128 prod = (__int128)pref * (total - pref);
        if (prod > best) { best = prod; ans = i + 1; }
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
