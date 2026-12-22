#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        int xr = 0;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            xr ^= a[i];
        }
        if (n % 2 == 1) cout << xr << '\n';
        else cout << (xr == 0 ? 0 : -1) << '\n';
    }
    return 0;
}