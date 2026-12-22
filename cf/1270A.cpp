#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n, k1, k2;
        cin >> n >> k1 >> k2;
        bool has_n_p1 = false;
        for (int i = 0; i < k1; ++i) {
            int x; cin >> x;
            if (x == n) has_n_p1 = true;
        }
        for (int i = 0; i < k2; ++i) {
            int x; cin >> x;
        }
        cout << (has_n_p1 ? "YES" : "NO") << '\n';
    }
    return 0;
}