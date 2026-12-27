#include <bits/stdc++.h>
using namespace std;

// NDIGITS - How many n-digit whole numbers

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        if (n == 1) {
            cout << "10\n";
        } else {
            cout << "9";
            for (int i = 1; i < n; ++i) cout << "0";
            cout << "\n";
        }
    }
    return 0;
}
