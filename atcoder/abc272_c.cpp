#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> even, odd;
    for (int i = 0; i < N; ++i) {
        long long x;
        cin >> x;
        if (x % 2 == 0) even.push_back(x); else odd.push_back(x);
    }
    sort(even.rbegin(), even.rend());
    sort(odd.rbegin(), odd.rend());
    long long ans = -1;
    if (even.size() >= 2) ans = max(ans, even[0] + even[1]);
    if (odd.size() >= 2) ans = max(ans, odd[0] + odd[1]);
    cout << ans << "\n";
    return 0;
}
