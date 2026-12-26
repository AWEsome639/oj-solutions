#include <bits/stdc++.h>
using namespace std;

// ABC239 C: distances from both points must be sqrt(5), i.e. squared
// distance 5. Enumerate the 8 knight-like offsets (+-1,+-2)/(+-2,+-1)
// around point 1 and check whether any resulting lattice point is also at
// squared distance 5 from point 2. Use long long: coordinate differences
// can reach about 2e9, whose square overflows 32-bit int.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    const int dx[8] = {1, 1, -1, -1, 2, 2, -2, -2};
    const int dy[8] = {2, -2, 2, -2, 1, -1, 1, -1};
    for (int k = 0; k < 8; ++k) {
        long long nx = x1 + dx[k], ny = y1 + dy[k];
        long long ex = nx - x2, ey = ny - y2;
        if (ex * ex + ey * ey == 5) {
            cout << "Yes\n";
            return 0;
        }
    }
    cout << "No\n";
    return 0;
}
