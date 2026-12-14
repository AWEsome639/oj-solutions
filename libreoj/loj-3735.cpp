#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    long long P;
    cin >> P;
    vector<long long> s(n + 1, 0);
    for (int i = 0; i < n; ++i) s[i + 1] = s[i] + a[i] - P;
    vector<long long> vals = s;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> bit(m + 2, 0);
    auto idx = [&](long long x) {
        return (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
    };
    auto add = [&](int i) {
        for (; i <= m; i += i & -i) ++bit[i];
    };
    auto query = [&](int i) {
        int r = 0;
        for (; i > 0; i -= i & -i) r += bit[i];
        return r;
    };
    long long ans = 0;
    add(idx(s[0]));
    for (int j = 1; j <= n; ++j) {
        int pos = idx(s[j]);
        ans += query(pos); // count previous s[i] <= s[j]
        add(pos);
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(N log N), Memory: O(N)
