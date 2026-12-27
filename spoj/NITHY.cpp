#include <bits/stdc++.h>
using namespace std;

// For each n, find minimal k such that:
// 1. k > 0
// 2. k % 10 == (10 - n % 10) % 10
// 3. 9 * k <= n

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int r = (10 - n % 10) % 10;
        int k = (r == 0 ? 10 : r);
        if (9 * k <= n) {
            cout << k << '\n';
        } else {
            cout << "Impossible\n";
        }
    }
    return 0;
}
