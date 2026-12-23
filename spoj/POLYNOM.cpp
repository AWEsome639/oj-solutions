#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int n;
        cin >> n;

        vector<long long> x(n);
        for (int i = 0; i < n; ++i) {
            cin >> x[i];
        }

        bool ok = true;

        // A polynomial of degree at most 3 has zero fourth differences.
        if (n >= 5) {
            for (int i = 0; i + 4 < n; ++i) {
                long long d4 = x[i + 4]
                             - 4LL * x[i + 3]
                             + 6LL * x[i + 2]
                             - 4LL * x[i + 1]
                             + x[i];

                if (d4 != 0) {
                    ok = false;
                    break;
                }
            }
        }

        cout << (ok ? "YES" : "NO") << '\n';
    }

    return 0;
}
