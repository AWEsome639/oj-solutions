#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        if (a == b) {
            cout << 0 << '\n';
        } else if (a < b) {
            int diff = b - a;
            cout << (diff % 2 == 1 ? 1 : 2) << '\n';
        } else {
            int diff = a - b;
            cout << (diff % 2 == 0 ? 1 : 2) << '\n';
        }
    }
    return 0;
}