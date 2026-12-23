#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<int> grid(n + 1, 0);
        bool valid = true;

        for (int i = 1; i <= n; ++i) {
            int c;
            long long p;
            cin >> c >> p;

            // Current position is i; start position = current position + P
            long long start = (long long)i + p;

            if (start < 1 || start > n) {
                valid = false;
            } else {
                int s = (int)start;
                if (grid[s] != 0) {
                    valid = false;
                } else {
                    grid[s] = c;
                }
            }
        }

        if (!valid) {
            cout << -1 << '\n';
        } else {
            for (int i = 1; i <= n; ++i) {
                if (i > 1) cout << ' ';
                cout << grid[i];
            }
            cout << '\n';
        }
    }

    return 0;
}
