#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        int x, y;
        cin >> x >> y;

        // Compute Manhattan distances to four corners
        int d1 = abs(x - 1) + abs(y - 1);
        int d2 = abs(x - 1) + abs(y - m);
        int d3 = abs(x - n) + abs(y - 1);
        int d4 = abs(x - n) + abs(y - m);

        int ans = max({d1, d2, d3, d4});
        cout << ans << '\n';
    }
    return 0;
}
