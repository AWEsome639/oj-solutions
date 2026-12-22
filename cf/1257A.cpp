#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int n, x, a, b;
        cin >> n >> x >> a >> b;
        int d = abs(a - b) + x;
        cout << min(n - 1, d) << endl;
    }
    return 0;
}