#include <bits/stdc++.h>
// Standard input/output, no GCC builtins, no boost

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        int nim = 0, all_one = 1;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            nim ^= a[i];
            if (a[i] != 1) all_one = 0;
        }
        // Misère Nim: if all heaps are size 1, first player loses iff n is odd
        // Otherwise, normal Nim rule: first player wins iff nim != 0
        if (all_one) {
            if (n % 2 == 0) {
                cout << "John\n";
            } else {
                cout << "Brother\n";
            }
        } else {
            if (nim == 0) {
                cout << "Brother\n";
            } else {
                cout << "John\n";
            }
        }
    }
    return 0;
}
