#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        string n; cin >> n;
        int d = n[0] - '0';
        int k = n.size();
        int res = (d - 1) * 10 + k * (k + 1) / 2;
        cout << res << '\n';
    }
    return 0;
}