#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long x, y, z;
        cin >> x >> y >> z;

        if (z > max(x, y)) {
            cout << "NO\n";
            continue;
        }

        long long a = x, b = y;
        while (b != 0) {
            long long r = a % b;
            a = b;
            b = r;
        }
        long long g = a;

        if (z % g == 0) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}
