#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int x; cin >> x;
        bool ok = false;
        for (int a = 0; a <= x/3; ++a) {
            int rem = x - 3*a;
            if (rem >= 0 && rem % 7 == 0) {
                ok = true;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}