#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        int s = max({a, b, 2 * min(a, b)});
        cout << s * s << '\n';
    }
    return 0;
}