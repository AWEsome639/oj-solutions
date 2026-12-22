#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int x, y, z;
        cin >> x >> y >> z;
        int a, b, c;
        vector<int> v = {x, y, z};
        sort(v.begin(), v.end());
        if (v[1] != v[2]) {
            cout << "NO\n";
        } else {
            cout << "YES\n";
            int r = v[0], M = v[2], a, b, c;
            if (z == r) { a = M; b = r; c = r; }
            else if (x == r) { a = r; b = r; c = M; }
            else { a = r; b = M; c = r; }
            cout << a << " " << b << " " << c << "\n";
        }
    }
    return 0;
}