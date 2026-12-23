#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    cout << fixed << setprecision(2);
    for (int tc = 1; tc <= T; ++tc) {
        long long r;
        cin >> r;

        // The maximum is reached when AC = 1/4,
        // which gives AB^2 + AC = 4*r*r + 1/4.
        long double ans = 4.0L * r * r + 0.25L;
        cout << "Case " << tc << ": " << ans << '\n';
    }

    return 0;
}
