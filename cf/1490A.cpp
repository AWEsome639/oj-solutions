#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int &x : a) cin >> x;
        int ans = 0;
        for (int i = 1; i < n; ++i) {
            int x = a[i-1], y = a[i];
            int mx = max(x,y), mn = min(x,y);
            while (mn * 2 < mx) {
                mn *= 2;
                ++ans;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}