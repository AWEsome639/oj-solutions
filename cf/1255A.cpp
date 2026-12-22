#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        int d = abs(a - b);
        int ans = 0;
        ans += d / 5;
        d %= 5;
        ans += d / 2;
        d %= 2;
        ans += d;
        cout << ans << '\n';
    }
    return 0;
}