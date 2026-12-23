#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        unsigned long long h;
        cin >> h;

        unsigned long long q = h / 6;
        unsigned long long r = h % 6;

        unsigned long long ans =
            6ULL * q * q +
            q * (2ULL * r + 1ULL) +
            r * (r + 1ULL) / 6ULL;

        cout << ans << '\n';
    }

    return 0;
}
