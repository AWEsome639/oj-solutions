#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    string token;
    while (T--) {
        long long n;
        cin >> n;

        // Degenerate case: no children means no valid equal division.
        if (n <= 0) {
            cout << "NO\n";
            continue;
        }

        // Accumulate the total number of candies modulo n.
        long long rem = 0;
        for (long long i = 0; i < n; ++i) {
            cin >> token;              // read one candy count as a string
            long long v = 0;
            for (char c : token) {
                if (c >= '0' && c <= '9') {
                    v = (v * 10 + (c - '0')) % n;
                }
            }
            rem = (rem + v) % n;
        }

        cout << (rem == 0 ? "YES" : "NO") << "\n";
    }

    return 0;
}
