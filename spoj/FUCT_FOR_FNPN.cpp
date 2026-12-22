#include<bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        if (n <= 0) {
            cout << "invalid\n";
        } else {
            for (int i = 1; i <= n; ++i) {
                if (i > 1) cout << ' ';
                cout << i;
            }
            cout << '\n';
        }
    }
    return 0;
}