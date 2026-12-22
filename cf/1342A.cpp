#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x, y, a, b;
        cin >> x >> y >> a >> b;
        long long s = min(x, y);
        long long res = s * min(b, 2 * a) + (max(x, y) - s) * a;
        cout << res << '\n';
    }
    return 0;
}