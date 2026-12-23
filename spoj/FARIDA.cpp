#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int n;
        cin >> n;
        long long prev2 = 0, prev1 = 0;
        for (int i = 0; i < n; ++i) {
            long long x;
            cin >> x;
            long long cur = max(prev1, prev2 + x);
            prev2 = prev1;
            prev1 = cur;
        }
        cout << "Case " << tc << ": " << prev1 << '\n';
    }
    return 0;
}
