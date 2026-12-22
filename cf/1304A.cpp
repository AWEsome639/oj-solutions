#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x, y, a, b;
        cin >> x >> y >> a >> b;
        long long d = y - x;
        long long s = a + b;
        if (d % s == 0) {
            cout << d / s << "\n";
        } else {
            cout << -1 << "\n";
        }
    }
    return 0;
}