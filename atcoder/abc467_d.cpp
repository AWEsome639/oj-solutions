#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long Px, Py, Qx, Qy, Rx, Ry, Sx, Sy;
        cin >> Px >> Py >> Qx >> Qy >> Rx >> Ry >> Sx >> Sy;

        __int128 a1 = (__int128)Qx - Px;
        __int128 b1 = (__int128)Qy - Py;
        __int128 a2 = (__int128)Sx - Rx;
        __int128 b2 = (__int128)Sy - Ry;
        __int128 det = a1 * b2 - a2 * b1;

        if (det != 0) {
            cout << "Yes\n";
            continue;
        }

        __int128 lhs = a2 * ((__int128)Px + Qx) + b2 * ((__int128)Py + Qy);
        __int128 rhs = (__int128)Sx * Sx + (__int128)Sy * Sy
                     - (__int128)Rx * Rx - (__int128)Ry * Ry;
        cout << (lhs == rhs ? "Yes\n" : "No\n");
    }
    return 0;
}
