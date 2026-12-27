#include <bits/stdc++.h>
using namespace std;

// Print diamond with plus
int main() {
    int n;
    cin >> n;
    int half = n / 2;
    for (int i = 0; i < n; ++i) {
        int k = abs(i - half);
        // Print k spaces
        for (int s = 0; s < k; ++s) cout << ' ';
        if (k == 0) {
            // Middle row: all stars
            for (int j = 0; j < n; ++j) cout << '*';
        } else {
            // Other rows
            for (int col = k; col <= n - 1 - k; ++col) {
                if (col == k || col == n - 1 - k || col == half)
                    cout << '*';
                else
                    cout << ' ';
            }
        }
        cout << '\n';
    }
    return 0;
}
