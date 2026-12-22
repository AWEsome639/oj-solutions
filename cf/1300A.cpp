#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, x, sum = 0, zeros = 0;
        cin >> n;
        for (int i = 0; i < n; ++i) {
            cin >> x;
            if (x == 0) zeros++;
            sum += x;
        }
        sum += zeros;
        int ans = zeros;
        if (sum == 0) ans++;
        cout << ans << '\n';
    }
    return 0;
}