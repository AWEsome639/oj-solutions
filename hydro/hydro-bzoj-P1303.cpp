#include <bits/stdc++.h>
using namespace std;

// Median graph: b is median of odd-length subarray containing b iff #greater == #smaller.
// Left suffix balances cnt[v], right running balance; answer += cnt[-bal].
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, b;
    if (!(cin >> n >> b)) return 0;
    vector<int> a(n);
    int pos_b = -1;
    for (int i = 0; i < n; ++i) { cin >> a[i]; if (a[i] == b) pos_b = i; }
    unordered_map<int, int> cnt;
    cnt.reserve(2 * n);
    cnt[0] = 1;
    int bal = 0;
    for (int i = pos_b - 1; i >= 0; --i) {
        if (a[i] < b) bal--; else bal++;
        cnt[bal]++;
    }
    long long ans = cnt[0];
    bal = 0;
    for (int i = pos_b + 1; i < n; ++i) {
        if (a[i] < b) bal--; else bal++;
        auto it = cnt.find(-bal);
        if (it != cnt.end()) ans += it->second;
    }
    cout << ans << '\n';
    return 0;
}
