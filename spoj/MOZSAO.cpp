#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        if (n == 1) {
            cout << "one!";
        } else {
            for (int i = 0; i < n; ++i) {
                cout << "one";
                if (i != n - 1) cout << ' ';
            }
            for (int i = 0; i < n; ++i) cout << '!';
        }
        cout << '\n';
    }
    return 0;
}