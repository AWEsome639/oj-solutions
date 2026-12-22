#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int &x : a) cin >> x;
        int cnt_even = 0, cnt_odd = 0;
        for (int i = 0; i < n; ++i) {
            if (a[i] % 2 != i % 2) {
                if (i % 2 == 0) cnt_even++;
                else cnt_odd++;
            }
        }
        if (cnt_even == cnt_odd) cout << cnt_even << '\n';
        else cout << -1 << '\n';
    }
    return 0;
}