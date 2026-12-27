#include <bits/stdc++.h>
using namespace std;

// gcd not needed

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n, m, c;
        cin >> n >> m >> c;
        if (n == 0 && m == 0 && c == 0) break;

        int A = n - 8;
        int B = m - 8;

        if (A < 0 || B < 0) {
            cout << 0 << '\n';
            continue;
        }

        // Count of even x in [0, A]
        long long ex = A / 2 + 1;
        long long ox = (A + 1) - ex;
        // Count of even y in [0, B]
        long long ey = B / 2 + 1;
        long long oy = (B + 1) - ey;

        long long evenSum = ex * ey + ox * oy;
        long long oddSum = ex * oy + ox * ey;

        long long ans = ((1 - c) == 0) ? evenSum : oddSum;
        cout << ans << '\n';
    }
    return 0;
}
